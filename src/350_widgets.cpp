////////////////////////////////////////////////////////////////////////////////
// Widgets

struct Forecast {  // um dia da previsão
    SYSTEMTIME date{};
    int code = 0;
    double max = 0, min = 0;  // °C
};
struct Weather {
    bool ok = false, day = true;
    double temp = 0;  // °C
    int code = 0;
    std::wstring city;
    std::vector<Forecast> days;
};
std::mutex g_weatherLock;
Weather g_weather;
HANDLE g_weatherStop;

GlassWin W1, W2;  // clima e calendário
constexpr float kWidget = 138;

static std::string HttpGet(const std::wstring& url) {
    std::string r;
    if (auto* c = Wh_GetUrlContent(url.c_str(), nullptr)) {
        if (c->statusCode == 200 && c->data)
            r.assign(c->data, c->length);
        Wh_FreeUrlContent(c);
    }
    return r;
}

static std::wstring UrlEncode(const std::wstring& s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string u((size_t)n, 0);
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), u.data(), n, nullptr, nullptr);
    std::wstring r;
    for (unsigned char c : u) {
        if (isalnum(c)) {
            r += (WCHAR)c;
        } else {
            WCHAR b[4];
            swprintf_s(b, L"%%%02X", c);
            r += b;
        }
    }
    return r;
}

namespace wdj = winrt::Windows::Data::Json;

static wdj::JsonObject GetJson(const std::wstring& url) {
    std::string body = HttpGet(url);
    wdj::JsonObject o{nullptr};
    if (!body.empty() && !wdj::JsonObject::TryParse(winrt::to_hstring(body), o))
        return nullptr;
    return o;
}

struct Place {
    bool ok = false;
    double lat = 0, lon = 0;
    std::wstring name;
};

static std::wstring Coordinate(double v) {
    WCHAR b[32];
    swprintf_s(b, L"%.3f", v);
    return b;
}

// Só usa a localização do Windows se ela já estiver liberada, para um widget
// não provocar um pedido de permissão.
static bool LocationAllowed() {
    constexpr PCWSTR key = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\location";
    auto allows = [](HKEY root, const std::wstring& path) {
        WCHAR v[16]{};
        DWORD cb = sizeof v;
        return !RegGetValueW(root, path.c_str(), L"Value", RRF_RT_REG_SZ, nullptr, v, &cb) && !wcscmp(v, L"Allow");
    };
    return allows(HKEY_LOCAL_MACHINE, key) && allows(HKEY_CURRENT_USER, key) && allows(HKEY_CURRENT_USER, key + std::wstring(L"\\NonPackaged"));
}

static bool WindowsLocation(double& lat, double& lon) {
    if (!LocationAllowed())
        return false;
    try {
        winrt::Windows::Devices::Geolocation::Geolocator locator;
        auto op = locator.GetGeopositionAsync();
        if (op.wait_for(std::chrono::seconds(15)) != winrt::Windows::Foundation::AsyncStatus::Completed) {
            op.Cancel();
            return false;
        }
        auto p = op.GetResults().Coordinate().Point().Position();
        lat = p.Latitude;
        lon = p.Longitude;
        return true;
    } catch (...) {
        return false;
    }
}

// Onde o computador está: pelas coordenadas do Windows ou, sem elas, pelo
// endereço de internet. O mesmo serviço dá o nome do lugar.
static Place Locate() {
    Place r;
    std::wstring url = L"https://api.bigdatacloud.net/data/reverse-geocode-client?localityLanguage=";
    url += Tr(L"pt", L"en");
    bool gps = WindowsLocation(r.lat, r.lon);
    if (gps)
        url += L"&latitude=" + Coordinate(r.lat) + L"&longitude=" + Coordinate(r.lon);
    if (auto o = GetJson(url)) {
        r.name = o.GetNamedString(L"locality", L"");
        if (r.name.empty())
            r.name = o.GetNamedString(L"city", L"");
        if (!gps) {
            r.lat = o.GetNamedNumber(L"latitude", 1000);
            r.lon = o.GetNamedNumber(L"longitude", 1000);
        }
    }
    r.ok = gps || (!r.name.empty() && fabs(r.lat) <= 90 && fabs(r.lon) <= 180);
    return r;
}

static Place FindCity(const std::wstring& city, bool& unknown) {
    Place r;
    if (auto o = GetJson(L"https://geocoding-api.open-meteo.com/v1/search?count=1&format=json&language=" + std::wstring(Tr(L"pt", L"en")) + L"&name=" + UrlEncode(city))) {
        auto list = o.GetNamedArray(L"results", nullptr);
        if (list && list.Size()) {
            auto first = list.GetObjectAt(0);
            r = {true, first.GetNamedNumber(L"latitude", 0), first.GetNamedNumber(L"longitude", 0), std::wstring(first.GetNamedString(L"name", winrt::hstring(city)))};
        } else {
            unknown = true;  // o serviço respondeu, mas não conhece a cidade
        }
    }
    return r;
}

// Mantém o COM vivo depois que uma thread sai: o C++/WinRT guarda as fábricas que usou, e
// elas não podem ser descarregadas por baixo dele.
static void KeepMta() {
    static void* mta;
    if (!mta)  // pelo endereço: a biblioteca de 32 bits do compilador não a declara
        if (auto keep = (HRESULT(WINAPI*)(void**))GetProcAddress(GetModuleHandleW(L"combase.dll"), "CoIncrementMTAUsage"))
            keep(&mta);
}

// Fahrenheit nos países que o usam, pelo país escolhido nas opções de região do Windows.
static bool Fahrenheit() {
    WCHAR country[8]{};
    if (!GetUserDefaultGeoName(country, 8))
        return false;
    for (PCWSTR c : {L"US", L"PR", L"GU", L"VI", L"AS", L"MP", L"UM", L"BS", L"BZ", L"KY", L"LR", L"PW", L"FM", L"MH"})
        if (!wcscmp(country, c))
            return true;
    return false;
}

static std::wstring Degrees(double celsius) {
    return std::to_wstring(lround(Fahrenheit() ? celsius * 9 / 5 + 32 : celsius)) + L"°";
}

// O relógio do lugar é o mesmo do computador? Os horários do sol só servem nesse caso: com
// uma cidade de outro fuso nas opções, o modo escuro continua às 6h e 18h.
static bool SameClock(double offsetSeconds) {
    TIME_ZONE_INFORMATION z{};
    DWORD kind = GetTimeZoneInformation(&z);
    LONG bias = z.Bias + (kind == TIME_ZONE_ID_DAYLIGHT ? z.DaylightBias : kind == TIME_ZONE_ID_STANDARD ? z.StandardBias : 0);
    return kind != TIME_ZONE_ID_INVALID && offsetSeconds == -60.0 * bias;
}

// "2026-12-24" ou "2026-12-24T05:10"; `minutes` fica com a hora, se houver.
static bool ParseWhen(std::wstring_view text, SYSTEMTIME& date, int* minutes) {
    int y = 0, m = 0, d = 0, h = 0, min = 0;
    int n = swscanf(std::wstring(text).c_str(), L"%4d-%2d-%2dT%2d:%2d", &y, &m, &d, &h, &min);
    if (n < (minutes ? 5 : 3) || h < 0 || h > 23 || min < 0 || min > 59)
        return false;
    SYSTEMTIME t{(WORD)y, (WORD)m, 0, (WORD)d, 12};
    FILETIME f;
    if (!SystemTimeToFileTime(&t, &f) || !FileTimeToSystemTime(&f, &date))  // calcula o dia da semana
        return false;
    if (minutes)
        *minutes = h * 60 + min;
    return true;
}

// Os próximos dias e, em `sun`, o nascer e o pôr do sol de cada um, como em SunToday. Um dia
// incompleto é pulado.
static void ReadDays(const wdj::JsonObject& answer, std::vector<Forecast>& days, std::wstring& sun) {
    auto daily = answer.GetNamedObject(L"daily", nullptr);
    if (!daily)
        return;
    auto list = [&](PCWSTR name) { return daily.GetNamedArray(name, nullptr); };
    auto time = list(L"time"), code = list(L"weather_code"), max = list(L"temperature_2m_max"), min = list(L"temperature_2m_min"),
         rise = list(L"sunrise"), set = list(L"sunset");
    const bool here = SameClock(answer.GetNamedNumber(L"utc_offset_seconds", 1e9));
    for (uint32_t i = 0; time && i < time.Size() && i < 10; i++) {
        Forecast d;
        try {
            if (!ParseWhen(time.GetStringAt(i), d.date, nullptr))
                continue;
            d.code = (int)code.GetNumberAt(i);
            d.max = max.GetNumberAt(i);
            d.min = min.GetNumberAt(i);
        } catch (...) {
            continue;
        }
        days.push_back(d);
        try {
            SYSTEMTIME from{}, to{};
            int a = 0, b = 0;
            if (here && ParseWhen(rise.GetStringAt(i), from, &a) && ParseWhen(set.GetStringAt(i), to, &b) && DayKey(from) == DayKey(d.date)) {
                if (DayKey(to) > DayKey(d.date))  // o sol se põe depois da meia-noite
                    b += 1440;
                sun += std::to_wstring(DayKey(d.date)) + L" " + std::to_wstring(a) + L" " + std::to_wstring(b) + L";";
            }
        } catch (...) {
        }
    }
}

// O tempo agora e nos próximos dias, em um só pedido.
static bool ReadForecast(const Place& place, Weather& w, std::wstring& sun) {
    auto o = GetJson(L"https://api.open-meteo.com/v1/forecast?latitude=" + Coordinate(place.lat) + L"&longitude=" + Coordinate(place.lon) +
                     L"&current=temperature_2m,weather_code,is_day&daily=weather_code,temperature_2m_max,temperature_2m_min,sunrise,sunset"
                     L"&timezone=auto&forecast_days=7");
    auto cur = o ? o.GetNamedObject(L"current", nullptr) : nullptr;
    if (!cur || !cur.HasKey(L"temperature_2m"))
        return false;
    w = {true, cur.GetNamedNumber(L"is_day", 1) != 0, cur.GetNamedNumber(L"temperature_2m"), (int)cur.GetNamedNumber(L"weather_code", 0),
         place.name};
    try {
        ReadDays(o, w.days, sun);
    } catch (...) {  // o tempo de agora continua valendo
        Wh_Log(L"Clima: previsão inesperada");
    }
    return true;
}

// `city` vazia acompanha a localização do computador.
static void WeatherThread(std::wstring city, HWND notify, HANDLE stop) {
    KeepMta();
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Place place;
    for (;;) {
        bool ok = false, unknown = false;
        try {
            if (city.empty()) {
                Place now = Locate();  // a cada atualização, pois o computador muda de lugar
                if (now.ok)
                    place = now;
            } else if (!place.ok) {
                place = FindCity(city, unknown);
            }
            if (place.ok) {
                Weather now;
                std::wstring sun;
                // Um pedido já cancelado não pode sobrescrever o da cidade nova.
                if (ReadForecast(place, now, sun) && WaitForSingleObject(stop, 0) == WAIT_TIMEOUT) {
                    // Para o modo por horário já começar certo na próxima vez.
                    Wh_SetStringValue(L"sunTimes", (sun + L"=" + city).c_str());
                    std::lock_guard l(g_weatherLock);
                    g_weather = std::move(now);
                    ok = true;
                }
            }
        } catch (...) {
            Wh_Log(L"Clima: resposta inesperada");
        }
        if (ok)
            PostMessageW(notify, WM_APP_WEATHER, 0, 0);
        // Pelo relógio, para atualizar logo depois de o computador acordar.
        ULONGLONG next = GetTickCount64() + (ok || unknown ? 30 * 60000 : 60000);
        DWORD wait = WAIT_TIMEOUT;
        while (wait == WAIT_TIMEOUT && GetTickCount64() < next)
            wait = WaitForSingleObject(stop, 60000);
        if (wait != WAIT_TIMEOUT)
            break;
    }
    CloseHandle(stop);
    CoUninitialize();
}

static PCWSTR WeatherText(int c, bool day) {
    if (c == 0)
        return day ? Tr(L"Ensolarado", L"Sunny") : Tr(L"Céu Limpo", L"Clear Sky");
    if (c == 1)
        return Tr(L"Poucas Nuvens", L"Mostly Clear");
    if (c == 2)
        return Tr(L"Parcialmente Nublado", L"Partly Cloudy");
    if (c == 3)
        return Tr(L"Nublado", L"Cloudy");
    if (c <= 48)
        return Tr(L"Neblina", L"Fog");
    if (c <= 57)
        return Tr(L"Garoa", L"Drizzle");
    if (c <= 67)
        return Tr(L"Chuva", L"Rain");
    if (c <= 77)
        return Tr(L"Neve", L"Snow");
    if (c <= 82)
        return Tr(L"Pancadas de Chuva", L"Rain Showers");
    if (c <= 86)
        return Tr(L"Neve", L"Snow");
    return Tr(L"Tempestade", L"Thunderstorm");
}

// `light`: sobre um fundo claro, onde nuvem branca sumiria.
static void DrawWeatherIcon(Canvas& c, float x, float y, int code, bool day, bool light = false) {
    const auto cloud = Ink(C(light ? 0xA9B6C8 : 0xFFFFFF));
    if (code <= 2) {
        float sx = code == 0 ? x + 10 : x + 15, sy = code == 0 ? y + 9 : y + 6;
        if (day) {
            for (int i = 0; i < 8; i++) {
                float a = i * 3.14159265f / 4;
                c.Line(sx + 6.6f * cosf(a), sy + 6.6f * sinf(a), sx + 8.4f * cosf(a), sy + 8.4f * sinf(a), Ink(C(0xFFC93C)), 1.5f);
            }
            c.Dot(sx, sy, 4.6f, Ink(C(0xFFC93C)));
        } else {
            c.Icon(L"\uE708", {sx - 9, sy - 9, sx + 9, sy + 9}, 14, Ink(C(light ? 0x8E7CD8 : 0xFFE08A)));
        }
    }
    if (code >= 1) {
        c.Dot(x + 5, y + 12, 4, cloud);
        c.Dot(x + 10.5f, y + 9.5f, 5.4f, cloud);
        c.Dot(x + 16, y + 12.2f, 3.8f, cloud);
        c.Fill({x + 4, y + 10, x + 17, y + 16}, 3, cloud);
    }
    if (code >= 51)
        for (int i = 0; i < 3; i++)
            c.Line(x + 6 + i * 4.f, y + 18, x + 5 + i * 4.f, y + 21, Ink(code >= 95 ? C(light ? 0xF2A900 : 0xFFD23C) : C(light ? 0x2F86E0 : 0x9BD8FF)), 1.5f);
}

// Os dias da previsão, de hoje em diante.
static std::vector<Forecast> NextDays(const Weather& v) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    std::vector<Forecast> r;
    for (auto& d : v.days)
        if (DayKey(d.date) >= DayKey(now) && r.size() < 6)
            r.push_back(d);
    return r;
}

static void WidgetFrame(Canvas& c) {
    c.Stroke({.5f, .5f, kWidget - .5f, kWidget - .5f}, 18.5f, Ink(C(0xFFFFFF, .28f)));
}

static void PaintWidgets() {
    int px = (int)(kWidget * g_scale);
    const auto w = Ink(C(0xFFFFFF)), dim = Ink(C(0xFFFFFF, .6f));
    if (W1.hwnd) {
        Weather v;
        {
            std::lock_guard l(g_weatherLock);
            v = g_weather;
        }
        W1.Paint(px, px, [&](Canvas& c) {
            WidgetFrame(c);
            // O nome é o do lugar que respondeu, não o texto digitado.
            std::wstring name = !v.city.empty() ? v.city : !S.city.empty() ? S.city : Tr(L"Localizando…", L"Locating…");
            c.Text(name + L" •", {14, 11, kWidget - 6, 31}, 14, w, 600);
            c.Text(v.ok ? Degrees(v.temp) : L"--°", {13, 28, kWidget - 6, 74}, 36, w, 400);
            if (v.ok) {
                DrawWeatherIcon(c, 14, 75, v.code, v.day);
                std::wstring t = WeatherText(v.code, v.day);
                size_t sp = t.find(L' ');
                std::wstring a = t.substr(0, sp), b = sp == t.npos ? L"" : t.substr(sp + 1);
                c.Text(a, {14, 94, kWidget - 6, 111}, 13, w);
                c.Text(b, {14, 109, kWidget - 6, 126}, 13, w);
            }
        });
    }
    if (W2.hwnd) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        W2.Paint(px, px, [&](Canvas& c) {
            WidgetFrame(c);
            c.Text(DateText(t, L"MMMM", L"MMMM", L"MMMM"), {14, 11, kWidget - 6, 31}, 14, w, 600);
            SYSTEMTIME first = t;
            first.wDay = 1;
            FILETIME ft;
            SystemTimeToFileTime(&first, &ft);
            FileTimeToSystemTime(&ft, &first);  // calcula o dia da semana
            static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
            bool leap = (t.wYear % 4 == 0 && t.wYear % 100) || t.wYear % 400 == 0;
            const int week = FirstWeekday();
            int n = days[t.wMonth - 1] + (t.wMonth == 2 && leap), off = (first.wDayOfWeek - week + 7) % 7;
            int rows = (off + n + 6) / 7;
            const float x0 = 10, cw = (kWidget - 20) / 7, y0 = 48, rh = rows > 5 ? 13.8f : 16.2f;
            auto cell = [&](int col, float y) { return Rect{x0 + col * cw, y, x0 + (col + 1) * cw, y + rh}; };
            for (int i = 0; i < 7; i++)
                c.Center(WeekdayLetter((i + week) % 7), cell(i, 32), 9.5f, w, 600);
            for (int d = 1; d <= n; d++) {
                int i = off + d - 1;
                int row = i / 7;
                Rect r = cell(i % 7, y0 + row * rh);
                bool today = d == t.wDay;
                if (today) {
                    float cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2 + .5f;
                    c.Fill({cx - 7.5f, cy - 7.5f, cx + 7.5f, cy + 7.5f}, 4, g_hc.on ? C(AccentColor()) : w);
                }
                int weekday = (i + week) % 7;
                c.Center(std::to_wstring(d), r, 10.5f, today ? (g_hc.on ? OnAccent() : C(0x24425E)) : weekday == 0 || weekday == 6 ? dim : w, today ? 700 : 500);
            }
        });
    }
}

static LRESULT WidgetProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        case WM_LBUTTONUP:
            g_at = g_screens[0];  // os widgets ficam na tela principal
            if (h == W1.hwnd)
                ToggleControl(PAGE_WEATHER, FROM_WEATHER);
            else
                ToggleControl(PAGE_CALENDAR, B_CLOCK);
            return 0;
        case WM_WINDOWPOSCHANGING:
            // Os widgets ficam sempre atrás das janelas.
            ((WINDOWPOS*)l)->hwndInsertAfter = HWND_BOTTOM;
            ((WINDOWPOS*)l)->flags &= ~SWP_NOZORDER;
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void CreateWidget(GlassWin& g, int slot) {
    int px = (int)(kWidget * g_scale), x = g_mon.right - px - (int)(18 * g_scale);
    int y = g_mon.top + (int)((S.barHeight + 20 + slot * (kWidget + 19)) * g_scale);
    // Ter o Progman como dono mantém o widget visível em "Mostrar área de trabalho".
    HWND wnd = MakeWindow(L"MacUI.Widget", SafeProc<WidgetProc>, WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, WS_POPUP, {x, y, x + px, y + px},
                          FindWindowW(L"Progman", nullptr));
    g.Attach(wnd);
    g.SetTint(T.widget);
    g.SetGlass(0, 0, (float)px, (float)px, 19 * g_scale);
    ShowWindow(wnd, SW_SHOWNOACTIVATE);
}
