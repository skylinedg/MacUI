////////////////////////////////////////////////////////////////////////////////
// Busca

static const struct {
    PCWSTR name, uri, glyph, words;
} kPages[] = {
    {L"Wi-Fi", L"ms-settings:network-wifi", L"\uE701", L"rede internet sem fio wireless network internet"},
    {L"Bluetooth", L"ms-settings:bluetooth", L"\uE702", L"dispositivos fone emparelhar devices headphones pair"},
    {Tr(L"Rede e Internet", L"Network & Internet"), L"ms-settings:network-status", L"\uE774", L"ethernet proxy ip connection"},
    {L"VPN", L"ms-settings:network-vpn", L"\uE705", L"rede privada private network"},
    {Tr(L"Telas", L"Displays"), L"ms-settings:display", L"\uE7F4", L"monitor resolucao escala brilho hdr resolution scale brightness screen"},
    {Tr(L"Luz Noturna", L"Night Light"), L"ms-settings:nightlight", L"\uE708", L"noite cor azul blue light color"},
    {Tr(L"Som", L"Sound"), L"ms-settings:sound", L"\uE767", L"audio volume microfone saida entrada speaker microphone output input"},
    {Tr(L"Notificações", L"Notifications"), L"ms-settings:notifications", L"\uEA8F", L"avisos nao perturbe foco alerts do not disturb focus"},
    {Tr(L"Energia e Bateria", L"Power & Battery"), L"ms-settings:powersleep", L"\uE83F", L"suspender repouso economia sleep suspend energy"},
    {Tr(L"Armazenamento", L"Storage"), L"ms-settings:storagesense", L"\uEDA2", L"disco espaco limpeza disk space cleanup"},
    {Tr(L"Multitarefa", L"Multitasking"), L"ms-settings:multitasking", L"\uE7C4", L"janelas snap areas windows"},
    {Tr(L"Área de Transferência", L"Clipboard"), L"ms-settings:clipboard", L"\uF0E3", L"copiar colar historico copy paste history"},
    {Tr(L"Informações do Sistema", L"System Information"), L"ms-settings:about", L"\uE946", L"sobre computador versao windows about computer version"},
    {Tr(L"Plano de Fundo", L"Background"), L"ms-settings:personalization-background", L"\uE8B9", L"papel de parede imagem fundo wallpaper picture"},
    {Tr(L"Cores e Tema", L"Colors & Theme"), L"ms-settings:personalization-colors", L"\uE790", L"modo escuro claro destaque aparencia dark mode light accent appearance"},
    {Tr(L"Tela de Bloqueio", L"Lock Screen"), L"ms-settings:lockscreen", L"\uE72E", L"bloquear lock"},
    {Tr(L"Fontes", L"Fonts"), L"ms-settings:fonts", L"\uE8D2", L"letra tipografia typeface typography"},
    {Tr(L"Aplicativos Instalados", L"Installed Apps"), L"ms-settings:appsfeatures", L"\uE74C", L"desinstalar remover programas uninstall remove programs"},
    {Tr(L"Apps Padrão", L"Default Apps"), L"ms-settings:defaultapps", L"\uE7AC", L"navegador abrir com browser open with"},
    {Tr(L"Inicialização de Apps", L"Startup Apps"), L"ms-settings:startupapps", L"\uE768", L"iniciar startup login boot"},
    {Tr(L"Contas", L"Accounts"), L"ms-settings:yourinfo", L"\uE77B", L"usuario perfil foto user profile photo"},
    {Tr(L"Opções de Entrada", L"Sign-in Options"), L"ms-settings:signinoptions", L"\uE8D7", L"senha pin windows hello password"},
    {Tr(L"Data e Hora", L"Date & Time"), L"ms-settings:dateandtime", L"\uE787", L"relogio fuso clock time zone"},
    {Tr(L"Idioma e Região", L"Language & Region"), L"ms-settings:regionlanguage", L"\uE775", L"teclado traduzir keyboard translate"},
    {Tr(L"Mouse", L"Mouse"), L"ms-settings:mousetouchpad", L"\uE962", L"ponteiro cursor rolagem pointer scroll"},
    {Tr(L"Touchpad", L"Touchpad"), L"ms-settings:devices-touchpad", L"\uEFA5", L"gestos trackpad gestures"},
    {Tr(L"Teclado", L"Keyboard"), L"ms-settings:typing", L"\uE765", L"digitacao typing"},
    {Tr(L"Impressoras", L"Printers"), L"ms-settings:printers", L"\uE749", L"imprimir scanner print"},
    {Tr(L"Acessibilidade", L"Accessibility"), L"ms-settings:easeofaccess", L"\uE776", L"lupa narrador contraste magnifier narrator contrast"},
    {Tr(L"Privacidade e Segurança", L"Privacy & Security"), L"ms-settings:privacy", L"\uEA18", L"camera localizacao permissoes camera location permissions"},
    {L"Windows Update", L"ms-settings:windowsupdate", L"\uE895", L"atualizacao atualizar updates"},
    {Tr(L"Segurança do Windows", L"Windows Security"), L"windowsdefender:", L"\uE83D", L"antivirus defender firewall virus protection"},
    {Tr(L"Painel de Controle", L"Control Panel"), L"shell:ControlPanelFolder", L"\uE713", L"configuracoes classico classic settings"},
};

static int Score(const std::wstring& name, const std::wstring& q) {
    size_t p = name.find(q);
    if (p == 0)
        return name.size() == q.size() ? 4 : 3;
    if (p == name.npos)
        return 0;
    return name.find(L" " + q) != name.npos ? 2 : 1;
}

static std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\u00a0"), b = s.find_last_not_of(L" \t\u00a0");
    return a == s.npos ? L"" : s.substr(a, b - a + 1);
}

// As iniciais das palavras do nome. "PowerPoint" são duas: "pp".
static std::wstring Initials(const std::wstring& name, bool skipSmall) {
    std::wstring r, word;
    auto end = [&] {
        if (word.empty())
            return;
        std::wstring w = Fold(word);
        bool small = false;
        for (PCWSTR s : {L"de", L"da", L"do", L"das", L"dos", L"e", L"para", L"of", L"the", L"and", L"for"})
            small |= w == s;
        if (!w.empty() && !(skipSmall && small))
            r += w[0];
        word.clear();
    };
    for (WCHAR c : name.substr(0, 128)) {
        if (!IsCharAlphaNumericW(c)) {
            end();
            continue;
        }
        if (!word.empty() && IsCharUpperW(c) && IsCharLowerW(word.back()))
            end();
        word += c;
    }
    end();
    return r;
}

static bool Acronym(const std::wstring& name, const std::wstring& q) {
    return q.size() >= 2 && q.find(L' ') == q.npos && (Initials(name, false).starts_with(q) || Initials(name, true).starts_with(q));
}

// `q` é o começo de alguma palavra de `name`, com uma ou duas letras erradas? Conta como um
// erro a letra a mais, a menos, trocada ou em ordem invertida. A primeira precisa estar certa
// (ou invertida com a segunda), para palavras curtas não casarem com qualquer coisa.
static bool Typo(const std::wstring& name, const std::wstring& q) {
    size_t n = q.size();
    size_t allowed = n < 4 ? 0 : n < 8 ? 1 : 2;
    if (!allowed || n > 32)
        return false;
    for (size_t at = 0; at < name.size(); at = name.find(L' ', at), at = at == name.npos ? at : at + 1) {
        std::wstring w = name.substr(at, n + allowed);
        if (w.empty() || (w[0] != q[0] && !(w.size() > 1 && w[0] == q[1] && w[1] == q[0])))
            continue;
        std::vector<size_t> two(w.size() + 1), one(w.size() + 1), row(w.size() + 1);
        for (size_t j = 0; j <= w.size(); j++)
            one[j] = j;
        for (size_t i = 1; i <= n; i++) {
            row[0] = i;
            for (size_t j = 1; j <= w.size(); j++) {
                row[j] = std::min({one[j] + 1, row[j - 1] + 1, one[j - 1] + (q[i - 1] != w[j - 1])});
                if (i > 1 && j > 1 && q[i - 1] == w[j - 2] && q[i - 2] == w[j - 1])
                    row[j] = std::min(row[j], two[j - 2] + 1);
            }
            two.swap(one);
            one.swap(row);
        }
        // O resto da palavra, que ainda não foi digitado, não conta como erro.
        if (*std::min_element(one.begin(), one.end()) <= allowed)
            return true;
    }
    return false;
}

// Quanto um nome combina com o digitado: 8 igual, 6 no começo, 4 no começo de uma palavra,
// 3 pela sigla, 2 no meio, 0 nada. Os erros de digitação (1) só entram quando nada combina.
static int Match(const std::wstring& find, const std::wstring& name, const std::wstring& q) {
    int level = Score(find, q) * 2;
    return level < 3 && Acronym(name, q) ? 3 : level;
}

////////////////////////////////////////////////////////////////////////////////
// Busca: contas e conversões
//
// Feitas aqui mesmo, sem avaliar código e sem internet. O que passa dos limites (texto longo,
// parênteses demais, número que não cabe, divisão por zero) simplesmente não tem resultado.

constexpr size_t kMathLength = 120;
constexpr int kMathDepth = 32;

struct NumberFormat {
    WCHAR decimal = L'.', group = L',';
};

static NumberFormat RegionNumbers() {
    NumberFormat f;
    WCHAR b[8]{};
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, b, 8) > 1)
        f.decimal = b[0];
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STHOUSAND, b, 8) > 1)
        f.group = b[0];
    return f;
}

// Um número como a região escreve. Onde o decimal é a vírgula, um ponto que não separa grupos
// de três também vale como decimal: é o do teclado numérico.
static bool ParseNumber(const std::wstring& text, const NumberFormat& f, double& out) {
    const WCHAR decimal = f.decimal == L',' ? L',' : L'.', other = decimal == L',' ? L'.' : L',';
    size_t d = text.find(decimal);
    std::wstring whole = text.substr(0, d), part = d == text.npos ? L"" : text.substr(d + 1);
    if (part.find(decimal) != part.npos || part.find(other) != part.npos)
        return false;
    if (size_t at = whole.find(other); at != whole.npos) {
        bool grouped = at >= 1 && at <= 3 && whole[0] != L'0';
        for (size_t i = at; grouped && i < whole.size(); i += 4)
            grouped = whole[i] == other && i + 4 <= whole.size() && whole.find(other, i + 1) >= std::min(i + 4, whole.size());
        if (grouped) {
            std::erase(whole, other);
        } else if (decimal == L',' && d == text.npos && whole.find(other, at + 1) == whole.npos) {
            part = whole.substr(at + 1);
            whole.resize(at);
        } else {
            return false;
        }
    }
    if (whole.empty() && part.empty())
        return false;
    double v = 0, scale = 1, rest = 0;
    for (WCHAR c : whole)
        v = v * 10 + (c - L'0');
    for (WCHAR c : part.substr(0, 17))
        rest = rest * 10 + (c - L'0'), scale *= 10;
    out = v + rest / scale;
    return std::isfinite(out);
}

// + - * / ^ % e parênteses, na ordem de sempre. Em "200 + 10%", a porcentagem é do que veio
// antes; "50% de 80" é 40.
struct MathParser {
    const std::wstring& s;
    NumberFormat f;
    size_t i = 0;
    int depth = 0, ops = 0;
    bool ok = true;

    struct Value {
        double v;
        bool percent;  // um número só, seguido de %
    };

    void Space() {
        while (i < s.size() && (s[i] == L' ' || s[i] == L'\t' || s[i] == 0x00A0 || s[i] == 0x202F))
            i++;
    }
    WCHAR Peek() {
        Space();
        return i < s.size() ? s[i] : 0;
    }
    bool Eat(WCHAR c) {
        if (Peek() != c)
            return false;
        i++;
        return true;
    }
    Value Fail() {
        ok = false;
        return {0, false};
    }
    Value Checked(double v) { return std::isfinite(v) ? Value{v, false} : Fail(); }

    Value Sum() {
        Value a = Product();
        while (ok) {
            bool plus = Eat(L'+');
            if (!plus && !Eat(L'-') && !Eat(0x2212))
                break;
            Value b = Product();
            ops++;
            double d = b.percent ? a.v * b.v : b.v, r = plus ? a.v + d : a.v - d;
            // O que sobra do arredondamento quando a conta dá zero: 0,1 + 0,2 - 0,3.
            a = Checked(fabs(r) < (fabs(a.v) + fabs(d)) * 4e-16 ? 0 : r);
        }
        return a;
    }
    // O "x" só vale como vezes entre dois números.
    bool Times() {
        if (Eat(L'*') || Eat(0x00D7) || Eat(0x00B7))
            return true;
        WCHAR c = Peek();
        if (c != L'x' && c != L'X')
            return false;
        size_t at = i++;
        WCHAR next = Peek();
        if ((next >= L'0' && next <= L'9') || next == L'(' || next == L'-')
            return true;
        i = at;
        return false;
    }
    Value Product() {
        Value a = Factor();
        while (ok) {
            bool times = Times();
            if (!times && a.percent && Peek() && (!s.compare(i, 3, L"de ") || !s.compare(i, 3, L"of "))) {
                i += 3;
                times = true;
            }
            bool over = !times && (Eat(L'/') || Eat(0x00F7));
            if (!times && !over)
                break;
            Value b = Factor();
            ops++;
            if (over && b.v == 0)
                return Fail();
            a = Checked(times ? a.v * b.v : a.v / b.v);
        }
        return a;
    }
    Value Factor() {
        if (!ok || depth >= kMathDepth)
            return Fail();
        depth++;
        Value r;
        if (Eat(L'-') || Eat(0x2212)) {
            r = Factor();
            r.v = -r.v;
        } else if (Eat(L'+')) {
            r = Factor();
        } else {
            r = Primary();
            while (ok && Eat(L'%'))
                r = {r.v / 100, true}, ops++;
            if (ok && Eat(L'^')) {
                Value e = Factor();
                ops++;
                r = Checked(pow(r.v, e.v));
            }
        }
        depth--;
        return r;
    }
    Value Primary() {
        if (Eat(L'(')) {
            Value a = Sum();
            if (!Eat(L')'))
                return Fail();
            return {a.v, false};
        }
        Space();
        size_t start = i;
        while (i < s.size() && ((s[i] >= L'0' && s[i] <= L'9') || s[i] == L'.' || s[i] == L','))
            i++;
        double v = 0;
        if (i == start || !ParseNumber(s.substr(start, i - start), f, v))
            return Fail();
        return {v, false};
    }
};

// `ops` diz quantas contas havia: um número sozinho tem zero.
static bool Evaluate(const std::wstring& text, const NumberFormat& f, double& out, int& ops) {
    if (text.empty() || text.size() > kMathLength)
        return false;
    MathParser p{text, f};
    auto r = p.Sum();
    p.Space();
    out = r.v;
    ops = p.ops;
    return p.ok && p.i == text.size();
}

// `v` com até `digits` algarismos significativos, na escrita da região.
static std::wstring NumberText(double v, int digits, const NumberFormat& f, bool grouped) {
    if (v == 0)
        return L"0";
    WCHAR b[64];
    double size = fabs(v);
    bool huge = size >= 1e15 || size < 1e-9;  // em potência de dez
    if (huge)
        swprintf_s(b, L"%.*g", digits, v);
    else
        swprintf_s(b, L"%.*f", std::clamp(digits - 1 - (int)floor(log10(size)), 0, 15), v);
    std::wstring s = b;
    size_t dot = s.find_first_not_of(L"-0123456789");
    if (huge) {
        if (size_t e = s.find(L'e'); e != s.npos)  // "1e+020" vira "1e+20"
            while (s.size() > e + 4 && s[e + 2] == L'0')
                s.erase(e + 2, 1);
        if (dot != s.npos && s[dot] != L'e')
            s[dot] = f.decimal;
        return s;
    }
    std::wstring part = dot == s.npos ? L"" : s.substr(dot + 1), whole = s.substr(0, dot);
    part.resize(part.find_last_not_of(L'0') + 1);
    if (grouped)
        for (int i = (int)whole.size() - 3; i > (whole[0] == L'-'); i -= 3)
            whole.insert((size_t)i, 1, f.group);
    return part.empty() ? whole : whole + f.decimal + part;
}

// As unidades que a busca converte. `names`: como podem ser escritas, sem acentos.
struct Unit {
    int kind;  // só se converte dentro do mesmo tipo
    double factor, offset;  // na unidade base: (valor + offset) * factor
    PCWSTR pt, en, names;
};

static const Unit* FindUnit(const std::wstring& word) {
    constexpr double kF = 5.0 / 9;
    static const Unit units[] = {
        // comprimento, em metros
        {1, .001, 0, L"mm", L"mm", L"mm|milimetro|milimetros|millimeter|millimeters|millimetre|millimetres"},
        {1, .01, 0, L"cm", L"cm", L"cm|centimetro|centimetros|centimeter|centimeters|centimetre|centimetres"},
        {1, 1, 0, L"m", L"m", L"m|metro|metros|meter|meters|metre|metres"},
        {1, 1000, 0, L"km", L"km", L"km|quilometro|quilometros|kilometro|kilometros|kilometer|kilometers|kilometre|kilometres"},
        {1, .0254, 0, L"pol", L"in", L"in|pol|polegada|polegadas|inch|inches|\"|pulg|pulgada|pulgadas"},
        {1, .3048, 0, L"pés", L"ft", L"ft|pe|pes|foot|feet|pie|pies"},
        {1, .9144, 0, L"jardas", L"yd", L"yd|jarda|jardas|yard|yards|yarda|yardas"},
        {1, 1609.344, 0, L"mi", L"mi", L"mi|milha|milhas|mile|miles|milla|millas"},
        // massa, em gramas
        {2, .001, 0, L"mg", L"mg", L"mg|miligrama|miligramas|milligram|milligrams"},
        {2, 1, 0, L"g", L"g", L"g|grama|gramas|gram|grams|gramo|gramos"},
        {2, 1000, 0, L"kg", L"kg", L"kg|quilo|quilos|kilo|kilos|quilograma|quilogramas|kilogram|kilograms|kilogramo|kilogramos"},
        {2, 1e6, 0, L"t", L"t", L"t|tonelada|toneladas|ton|tons|tonne|tonnes"},
        {2, 28.349523125, 0, L"oz", L"oz", L"oz|onca|oncas|ounce|ounces|onza|onzas"},
        {2, 453.59237, 0, L"lb", L"lb", L"lb|lbs|libra|libras|pound|pounds"},
        // temperatura, em kelvin
        {3, 1, 273.15, L"°C", L"°C", L"c|°c|ºc|celsius|graus celsius|graus c|grados celsius|grados c|grados centigrados|centigrados"},
        {3, kF, 459.67, L"°F", L"°F", L"f|°f|ºf|fahrenheit|graus fahrenheit|graus f|grados fahrenheit|grados f"},
        {3, 1, 0, L"K", L"K", L"k|kelvin"},
        // volume, em litros
        {4, .001, 0, L"ml", L"ml", L"ml|mililitro|mililitros|milliliter|milliliters|millilitre|millilitres"},
        {4, 1, 0, L"L", L"L", L"l|litro|litros|liter|liters|litre|litres"},
        {4, 1000, 0, L"m³", L"m³", L"m3|m³|metro cubico|metros cubicos|cubic meter|cubic meters"},
        {4, 3.785411784, 0, L"gal", L"gal", L"gal|galao|galoes|gallon|gallons|galon|galones"},
        {4, .0295735295625, 0, L"fl oz", L"fl oz", L"fl oz|floz"},
        // área, em metros quadrados
        {5, 1, 0, L"m²", L"m²", L"m2|m²|metro quadrado|metros quadrados|square meter|square meters|metro cuadrado|metros cuadrados"},
        {5, 1e6, 0, L"km²", L"km²", L"km2|km²|quilometro quadrado|quilometros quadrados|square kilometer|square kilometers|kilometro cuadrado|kilometros cuadrados"},
        {5, 1e4, 0, L"ha", L"ha", L"ha|hectare|hectares|hectarea|hectareas"},
        {5, .09290304, 0, L"pés²", L"ft²", L"ft2|ft²|pe quadrado|pes quadrados|square foot|square feet|pie cuadrado|pies cuadrados"},
        {5, 4046.8564224, 0, L"acres", L"acres", L"acre|acres"},
        // velocidade, em metros por segundo
        {6, 1 / 3.6, 0, L"km/h", L"km/h", L"km/h|kmh|kph|quilometros por hora|kilometers per hour|kilometros por hora"},
        {6, .44704, 0, L"mph", L"mph", L"mph|mi/h|milhas por hora|miles per hour|millas por hora"},
        {6, 1, 0, L"m/s", L"m/s", L"m/s|metros por segundo|meters per second"},
        {6, 1852 / 3600.0, 0, L"nós", L"kn", L"kn|kt|nos|knot|knots|nudo|nudos"},
        // tempo, em segundos
        {7, 1, 0, L"s", L"s", L"s|seg|segundo|segundos|sec|secs|second|seconds"},
        {7, 60, 0, L"min", L"min", L"min|mins|minuto|minutos|minute|minutes"},
        {7, 3600, 0, L"h", L"h", L"h|hr|hrs|hora|horas|hour|hours"},
        {7, 86400, 0, L"dias", L"days", L"d|dia|dias|day|days"},
        {7, 604800, 0, L"semanas", L"weeks", L"semana|semanas|week|weeks"},
        // dados, em bytes, de 1024 em 1024 como no Windows
        {8, 1, 0, L"B", L"B", L"b|byte|bytes"},
        {8, 1024., 0, L"KB", L"KB", L"kb"},
        {8, 1048576., 0, L"MB", L"MB", L"mb"},
        {8, 1073741824., 0, L"GB", L"GB", L"gb"},
        {8, 1099511627776., 0, L"TB", L"TB", L"tb"},
    };
    if (word.empty() || word.size() > 24 || word.find(L'|') != word.npos)
        return nullptr;
    const std::wstring key = L"|" + word + L"|";
    for (auto& u : units)
        if ((L"|" + std::wstring(u.names) + L"|").find(key) != std::wstring::npos)
            return &u;
    return nullptr;
}

// O resultado de uma conta ou conversão.
struct Answer {
    std::wstring title, copy;  // o que se vê e o que vai para a área de transferência
    bool conversion = false;
};

// "10 km em milhas", "5 kg in lb", "100 f -> c". `q` sem acentos e em minúsculas.
static bool Convert(const std::wstring& q, const NumberFormat& f, Answer& a) {
    for (std::wstring_view sep : {L" em ", L" in ", L" to ", L" para ", L" pra ", L" en ", L" a ", L"->", L"=", L"→"})
        for (size_t at = q.find(sep); at != q.npos; at = q.find(sep, at + 1)) {
            const Unit* to = FindUnit(Trim(q.substr(at + sep.size())));
            if (!to)
                continue;
            std::wstring left = Trim(q.substr(0, at));
            // Da esquerda para a direita: a primeira unidade achada é a mais comprida.
            for (size_t i = 1; i < left.size(); i++) {
                const Unit* from = FindUnit(Trim(left.substr(i)));
                double v = 0;
                int ops = 0;
                if (!from || from->kind != to->kind || !Evaluate(Trim(left.substr(0, i)), f, v, ops))
                    continue;
                double r = (v + from->offset) * from->factor / to->factor - to->offset;
                if (!std::isfinite(r))
                    return false;
                if (fabs(r) < 1e-9 && to->offset)
                    r = 0;  // sobra do arredondamento nas temperaturas
                a.title = NumberText(v, 12, f, true) + L" " + Tr(from->pt, from->en) + L" = " + NumberText(r, 7, f, true) + L" " + Tr(to->pt, to->en);
                a.copy = NumberText(r, 7, f, false);
                a.conversion = true;
                return true;
            }
        }
    return false;
}

// A conta ou conversão que o texto pede, se for uma.
static bool Solve(const std::wstring& raw, Answer& a) {
    std::wstring text = Trim(raw);
    if (text.empty() || text.size() > kMathLength)
        return false;
    const NumberFormat f = RegionNumbers();
    std::wstring q = Fold(text);
    if (Convert(q, f, a))
        return true;
    if (q.back() == L'=') {  // "2+2="
        q.pop_back();
        text.pop_back();
        q = Trim(q);
        text = Trim(text);
    }
    double v = 0;
    int ops = 0;
    if (!Evaluate(q, f, v, ops) || !ops)
        return false;
    std::wstring result = NumberText(v, 12, f, true);
    a.copy = NumberText(v, 12, f, false);
    // Uma conta comprida não cabe na linha: fica só o resultado.
    a.title = text.size() + result.size() > 40 ? L"= " + result : text + L" = " + result;
    a.conversion = false;
    return true;
}

// Prepara uma busca no índice do Windows. Os endereços "search-ms:" fariam o mesmo, mas
// fora do Explorador a leitura deles falha.
static HRESULT SearchFolder(const std::wstring& query, const std::wstring& where, com_ptr<ISearchFolderItemFactory>& folder) {
    com_ptr<IQueryParserManager_> manager;
    com_ptr<IQueryParser_> parser;
    com_ptr<IQuerySolution_> solution;
    com_ptr<ICondition> parsed, condition;
    com_ptr<IShellItem> scope;
    com_ptr<IShellItemArray> scopes;
    SYSTEMTIME now;
    GetLocalTime(&now);
    HRESULT hr = CoCreateInstance(kQueryParserManager, nullptr, CLSCTX_INPROC_SERVER, __uuidof(IQueryParserManager_), manager.put_void());
    if (SUCCEEDED(hr))
        hr = manager->CreateLoadedParser(L"SystemIndex", GetUserDefaultUILanguage(), __uuidof(IQueryParser_), parser.put_void());
    if (SUCCEEDED(hr))
        hr = manager->InitializeOptions(FALSE, TRUE, parser.get());
    if (SUCCEEDED(hr))
        hr = parser->Parse(query.c_str(), nullptr, solution.put());
    if (SUCCEEDED(hr))
        hr = solution->GetQuery(parsed.put(), nullptr);
    if (SUCCEEDED(hr))
        hr = solution->Resolve(parsed.get(), 0x10 /*SQRO_DONT_SPLIT_WORDS*/, &now, condition.put());
    if (SUCCEEDED(hr))
        hr = SHCreateItemFromParsingName(where.c_str(), nullptr, IID_PPV_ARGS(scope.put()));
    if (SUCCEEDED(hr))
        hr = SHCreateShellItemArrayFromShellItem(scope.get(), IID_PPV_ARGS(scopes.put()));
    if (SUCCEEDED(hr))
        hr = CoCreateInstance(CLSID_SearchFolderItemFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(folder.put()));
    if (SUCCEEDED(hr))
        hr = folder->SetScope(scopes.get());
    if (SUCCEEDED(hr))
        hr = folder->SetCondition(condition.get());
    return hr;
}

static void Search() {
    int gen = ++g_searchGen;
    N.hits.clear();
    N.files.clear();
    N.scroll = N.target = 0;
    std::wstring raw = N.q.s, q = Fold(raw);
    while (!q.empty() && q.back() == L' ')
        q.pop_back();
    while (!q.empty() && q.front() == L' ')
        q.erase(0, 1);
    if (q.empty()) {
        N.sel = -1;
        return;
    }
    // Por ordem: quanto o nome combina; apps antes de ajustes; os apps mais usados primeiro.
    const auto uses = AppUses();
    std::vector<std::pair<int, Hit>> found;
    bool strong = false;  // algo já combina bem: não há por que adivinhar erros
    auto app = [&](const AppPtr& a, int level) {
        if (!level)
            return;
        strong |= level >= 3;
        auto n = uses.find(a->key);
        bool uninstall = a->find.starts_with(L"uninstall") || a->find.starts_with(L"desinstalar");
        found.push_back({level * 1000 + 500 + (n == uses.end() ? 0 : std::min(n->second, 499)) - (uninstall ? 4000 : 0),
                         Hit{a, a->name, L"App", a->parse}});
    };
    auto page = [&](const auto& p, int level) {
        if (!level)
            return;
        strong |= level >= 3;
        found.push_back({level * 1000, Hit{nullptr, p.name, Tr(L"Ajustes", L"Settings"), p.uri, p.glyph}});
    };
    std::vector<int> levels;
    for (auto& a : N.apps) {
        levels.push_back(Match(a->find, a->name, q));
        app(a, levels.back());
    }
    for (auto& p : kPages) {
        int level = Match(Fold(p.name), p.name, q);
        if (!level && q.size() > 2 && (L" " + std::wstring(p.words) + L" " + SearchWords(p.uri)).find(L" " + q) != std::wstring::npos)
            level = 2;
        levels.push_back(level);
        page(p, level);
    }
    Answer answer;
    const bool solved = Solve(raw, answer);
    if (!strong && !solved) {
        size_t i = 0;
        for (auto& a : N.apps)
            if (!levels[i++])
                app(a, Typo(a->find, q));
        for (auto& p : kPages)
            if (!levels[i++])
                page(p, Typo(Fold(p.name), q));
    }
    std::stable_sort(found.begin(), found.end(), [](auto& a, auto& b) { return a.first > b.first; });
    if (solved)
        N.hits.push_back({nullptr, answer.title, Tr(L"Copiar", L"Copy"), L"", answer.conversion ? L"\uE8AB" : L"\uE8EF", nullptr, answer.copy,
                          answer.conversion ? Tr(L"Conversão", L"Conversion") : Tr(L"Conta", L"Calculation")});
    for (size_t i = 0; i < found.size() && N.hits.size() < 7; i++)
        N.hits.push_back(found[i].second);
    N.sel = 0;
    if (q.size() < 2)
        return;
    std::thread([gen, raw] {
        Sleep(180);  // espera uma pausa na digitação
        if (gen != g_searchGen)
            return;
        ComThread com;
        WCHAR home[MAX_PATH]{};
        SHGetFolderPathW(nullptr, CSIDL_PROFILE, nullptr, 0, home);
        com_ptr<ISearchFolderItemFactory> folder;
        com_ptr<IShellItem> f;
        com_ptr<IEnumShellItems> en;
        auto* out = new FileMsg{gen, {}};
        // Pelo nome do arquivo, a menos que a busca já use um filtro, como "tipo:imagem".
        std::wstring query = raw.find(L':') == raw.npos ? L"System.ItemNameDisplay:(" + raw + L")" : raw;
        if (SUCCEEDED(SearchFolder(query, home, folder)) && SUCCEEDED(folder->GetShellItem(IID_PPV_ARGS(f.put()))) && SUCCEEDED(f->BindToHandler(nullptr, BHID_EnumItems, IID_PPV_ARGS(en.put())))) {
            com_ptr<IShellItem> it;
            while (gen == g_searchGen && out->hits.size() < 5 && en->Next(1, it.put(), nullptr) == S_OK) {
                PWSTR a = nullptr, b = nullptr;
                if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &a)) && SUCCEEDED(it->GetDisplayName(SIGDN_FILESYSPATH, &b)) && _wcsicmp(PathFindExtensionW(b), L".lnk"))
                    out->hits.push_back({nullptr, a, PathIsDirectoryW(b) ? Tr(L"Pasta", L"Folder") : Tr(L"Arquivo", L"File"), b, nullptr, LoadIconImage(b, 64, true)});
                CoTaskMemFree(a);
                CoTaskMemFree(b);
                it = nullptr;
            }
        }
        if (gen != g_searchGen || !PostMessageW(g_ctl, WM_APP_ICONS, DATA_FILES, (LPARAM)out))
            delete out;
    }).detach();
}

static std::vector<Hit> Results() {
    auto v = N.hits;
    v.insert(v.end(), N.files.begin(), N.files.end());
    if (!N.q.s.empty())
        v.push_back({nullptr, Tr(L"Buscar “", L"Search the web for “") + N.q.s + Tr(L"” na Web", L"”"), L"Web", L"", L"\uE774"});
    return v;
}

static void CopyTextToClipboard(const std::wstring& text);

static void LaunchApp(const AppPtr& a, PCWSTR verb) {
    CountUse(a->key);
    Launch(a->parse, verb);
}

static void OpenHit(const Hit& h) {
    if (!h.copy.empty()) {
        CopyTextToClipboard(h.copy);
        CloseStart();
        return;
    }
    if (h.kind == L"Web") {
        Launch(L"https://www.google.com/search?q=" + UrlEncode(N.q.s));
        return;
    }
    if (h.app)
        CountUse(h.app->key);
    Launch(h.target);
}
