////////////////////////////////////////////////////////////////////////////////
// Painéis do próprio Windows: Notificações, calendário, Projetar e Transmitir
//
// Eles são XAML dentro do ShellHost e do ShellExperienceHost. O mod usa o
// diagnóstico de XAML do sistema para receber os elementos conforme são criados
// e troca o fundo, os cantos, o destaque e a fonte pelos do MacUI. Continuam
// sendo os painéis do Windows, com tudo o que eles fazem.

#ifdef _WIN64
namespace Flyouts {

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
using winrt::Windows::UI::Color;
using winrt::Windows::UI::Core::CoreDispatcher;

static const CLSID kTapId = {0x3d6f2c8a, 0x51b4, 0x4f0e, {0x8b, 0x27, 0x6a, 0x90, 0x1c, 0xe4, 0x7d, 0x35}};

enum class Kind { None, Card, ControlCard, Toast, ToastOther, Calendar, ListItem, Link, LinkText, Toggle, Progress, Text };

struct Target {
    winrt::weak_ref<wux::FrameworkElement> element;
    CoreDispatcher dispatcher{nullptr};
    Kind kind;
};
struct Saved {
    winrt::weak_ref<wux::DependencyObject> object;
    CoreDispatcher dispatcher{nullptr};
    wux::DependencyProperty property{nullptr};
    wf::IInspectable value{nullptr};
};

std::mutex g_mutex;
std::vector<Target> g_targets;
std::vector<Saved> g_saved;
std::wstring g_font;
std::atomic<bool> g_enabled, g_quit;
com_ptr<IVisualTreeService3> g_service;
com_ptr<IVisualTreeServiceCallback> g_callback;
HMODULE g_module;

static void Set(wux::DependencyObject const& o, wux::DependencyProperty const& p, wf::IInspectable const& v) {
    auto old = o.ReadLocalValue(p);
    o.SetValue(p, v);
    std::lock_guard l(g_mutex);
    g_saved.push_back({winrt::make_weak(o), o.Dispatcher(), p, old});
}

static wuxm::SolidColorBrush Solid(Color c) {
    return wuxm::SolidColorBrush(c);
}
// A cor de destaque; `light` clareia, para um link no vidro escuro.
static Color Accented(bool light = false) {
    const UINT32 c = light ? AccentLink() : AccentColor();
    return {255, (uint8_t)(c >> 16), (uint8_t)(c >> 8), (uint8_t)c};
}
static const Color kWhite{255, 255, 255, 255};

// O mesmo vidro das janelas do MacUI: a cor dos painéis sobre o fundo desfocado.
static wuxm::Brush Glass(bool dark) {
    wuxm::AcrylicBrush b;
    b.BackgroundSource(wuxm::AcrylicBackgroundSource::HostBackdrop);
    Color tint = dark ? Color{255, 30, 32, 39} : Color{255, 236, 240, 247};
    b.TintColor(tint);
    b.TintOpacity(dark ? .72 : .82);
    b.TintLuminosityOpacity(dark ? .82 : .94);
    b.FallbackColor(tint);
    return b;
}

static void Apply(wux::FrameworkElement const& e, Kind kind) {
    if (ContrastOn())  // o painel fica como o Windows o desenha, nas cores do tema
        return;
    LoadAccent();  // a cor do Windows pode ter mudado
    bool dark = e.ActualTheme() == wux::ElementTheme::Dark;
    Color edge = dark ? Color{0x30, 255, 255, 255} : Color{0xB0, 255, 255, 255};
    wux::CornerRadius round{18, 18, 18, 18};
    wux::Thickness one{1, 1, 1, 1};
    switch (kind) {
        case Kind::Card:
        case Kind::ControlCard:
            if (auto g = e.try_as<wuxc::Grid>()) {
                Set(g, wuxc::Panel::BackgroundProperty(), Glass(dark));
                Set(g, wuxc::Grid::CornerRadiusProperty(), winrt::box_value(round));
                Set(g, wuxc::Grid::BorderBrushProperty(), Solid(edge));
                Set(g, wuxc::Grid::BorderThicknessProperty(), winrt::box_value(one));
            }
            break;
        case Kind::Toast:
            if (auto b = e.try_as<wuxc::Border>()) {
                Set(b, wuxc::Border::BackgroundProperty(), Glass(dark));
                Set(b, wuxc::Border::CornerRadiusProperty(), winrt::box_value(round));
                Set(b, wuxc::Border::BorderBrushProperty(), Solid(edge));
            }
            break;
        case Kind::Calendar:
            if (auto c = e.try_as<wuxc::CalendarView>()) {
                Set(c, wuxc::CalendarView::TodayBackgroundProperty(), Solid(Accented()));
                Set(c, wuxc::CalendarView::TodayForegroundProperty(), Solid(kWhite));
            }
            break;
        case Kind::ListItem:
            if (auto p = e.try_as<wuxc::Primitives::ListViewItemPresenter>()) {
                // Como nos menus do macOS: a linha escolhida fica azul com o texto branco.
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectedBackgroundProperty(), Solid(Accented()));
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectedPointerOverBackgroundProperty(), Solid(Accented()));
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectedPressedBackgroundProperty(), Solid(Accented()));
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectedForegroundProperty(), Solid(kWhite));
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectionIndicatorBrushProperty(), Solid({0, 0, 0, 0}));
            }
            break;
        case Kind::Link:
            if (auto c = e.try_as<wuxc::Control>())
                Set(c, wuxc::Control::ForegroundProperty(), Solid(Accented(dark)));
            break;
        case Kind::LinkText:
            if (auto t = e.try_as<wuxc::TextBlock>())
                Set(t, wuxc::TextBlock::ForegroundProperty(), Solid(Accented(dark)));
            break;
        case Kind::Toggle: {
            // As cores de "ligado" vêm de recursos, lidos quando o estado é aplicado.
            auto r = e.Resources();
            for (PCWSTR k : {L"ToggleButtonBackgroundChecked", L"ToggleButtonBackgroundCheckedPointerOver", L"ToggleButtonBackgroundCheckedPressed"})
                r.Insert(winrt::box_value(k), Solid(Accented()));
            for (PCWSTR k : {L"ToggleButtonForegroundChecked", L"ToggleButtonForegroundCheckedPointerOver", L"ToggleButtonForegroundCheckedPressed"})
                r.Insert(winrt::box_value(k), Solid(kWhite));
            // Se já estava ligado, sai e volta ao estado para ler as cores novas.
            auto t = e.try_as<wuxc::Primitives::ToggleButton>();
            if (t && t.IsChecked() && t.IsChecked().Value()) {
                wux::VisualStateManager::GoToState(t, L"Normal", false);
                wux::VisualStateManager::GoToState(t, L"Checked", false);
            }
            break;
        }
        case Kind::Progress:
            if (auto c = e.try_as<wuxc::Control>())
                Set(c, wuxc::Control::ForegroundProperty(), Solid(Accented()));
            break;
        case Kind::Text: {
            auto t = e.try_as<wuxc::TextBlock>();
            std::wstring font;
            {
                std::lock_guard l(g_mutex);
                font = g_font;
            }
            if (!t || font.empty())
                break;
            auto current = t.FontFamily();
            std::wstring source(current ? current.Source() : L"");
            // Os glifos vêm de fontes de ícones, que não podem ser trocadas.
            if (source.find(L"Icon") == std::wstring::npos && source.find(L"MDL2") == std::wstring::npos &&
                source.find(L"Symbol") == std::wstring::npos && source.find(L"Emoji") == std::wstring::npos)
                Set(t, wuxc::TextBlock::FontFamilyProperty(), wuxm::FontFamily(font));
            break;
        }
        default:
            break;
    }
}

static Kind KindOf(std::wstring_view type, std::wstring_view name) {
    if (name == L"NotificationCenterGrid" || name == L"CalendarCenterGrid")
        return Kind::Card;
    if (name == L"ControlCenterRegion" || name == L"MediaTransportControlsRegion")
        return Kind::ControlCard;
    if (name == L"ToastBackgroundBorder")
        return Kind::Toast;
    if (name == L"ToastBackgroundBorder2")  // só para reconhecer o aviso flutuante
        return Kind::ToastOther;
    if (name == L"NotificationSettingsButtonText")
        return Kind::LinkText;
    if (name == L"DoNotDisturbButton")
        return Kind::Toggle;
    if (name == L"CalendarControl")
        return Kind::Calendar;
    if (type == L"Windows.UI.Xaml.Controls.Primitives.ListViewItemPresenter")
        return Kind::ListItem;
    if (type.ends_with(L"HyperlinkButton"))
        return Kind::Link;
    if (type.ends_with(L".ProgressBar"))
        return Kind::Progress;
    if (type == L"Windows.UI.Xaml.Controls.TextBlock")
        return Kind::Text;
    return Kind::None;
}

// Ocultar o aviso flutuante que a ilha já está mostrando (opção experimental; só no
// ShellExperienceHost). O fundo do aviso flutuante é o que o distingue: dele se sobe até o
// aviso inteiro. Um relógio curto, na thread do próprio aviso, faz a pergunta à interface.

struct Veiled {
    winrt::weak_ref<wux::FrameworkElement> anchor;
    winrt::weak_ref<wux::FrameworkElement> view;
    CoreDispatcher dispatcher{nullptr};
    Veil::Lease lease;
    wf::IInspectable opacity{nullptr}, hit{nullptr};  // o que havia antes de esconder
};

std::vector<std::shared_ptr<Veiled>> g_veils;
std::atomic<bool> g_veilOn;
bool g_shellExperience;
struct VeilClock {
    wux::DispatcherTimer timer;
};
thread_local VeilClock* t_clock;  // fica até o fim do processo

static void Unveil(Veiled& v) {
    auto view = v.view.get();
    if (!view || !v.opacity)
        return;
    auto put = [&](wux::DependencyProperty const& p, wf::IInspectable const& old) {
        if (old == wux::DependencyProperty::UnsetValue())
            view.ClearValue(p);
        else
            view.SetValue(p, old);
    };
    put(wux::UIElement::OpacityProperty(), v.opacity);
    put(wux::UIElement::IsHitTestVisibleProperty(), v.hit);
    v.opacity = v.hit = nullptr;
}

static void Cover(Veiled& v, wux::FrameworkElement const& view) {
    auto opacity = view.ReadLocalValue(wux::UIElement::OpacityProperty());
    // Já zerada por aqui: guardar de novo trocaria o valor original pelo escondido.
    if (auto d = opacity.try_as<wf::IReference<double>>(); v.opacity || (d && d.Value() == 0))
        return;
    v.view = winrt::make_weak(view);
    v.opacity = opacity;
    v.hit = view.ReadLocalValue(wux::UIElement::IsHitTestVisibleProperty());
    view.Opacity(0);
    view.IsHitTestVisible(false);
}

// Sobe do fundo até o aviso. Um item da central de notificações (numa lista) fica de fora.
static wux::FrameworkElement ToastViewOf(wux::FrameworkElement const& anchor) {
    wux::FrameworkElement found{nullptr};
    wux::DependencyObject o = anchor;
    for (int i = 0; o && i < 64; i++, o = wuxm::VisualTreeHelper::GetParent(o)) {
        std::wstring type(winrt::get_class_name(o));
        if (type.ends_with(L"ListViewItem"))
            return nullptr;
        if (!found && type.ends_with(L"FlexibleToastView"))
            found = o.try_as<wux::FrameworkElement>();
    }
    return found;
}

static Veil::Part Look(wux::DependencyObject const& o) {
    Veil::Part p;
    if (auto e = o.try_as<wux::UIElement>(); e && e.Visibility() == wux::Visibility::Collapsed)
        p.role = Veil::Role::Collapsed;
    else if (auto t = o.try_as<wuxc::TextBlock>())
        p = {Veil::Role::Text, std::wstring(t.Text())};
    else if (auto b = o.try_as<wuxc::Primitives::ButtonBase>()) {
        p.role = Veil::Role::Button;
        if (auto s = b.Content().try_as<wf::IPropertyValue>(); s && s.Type() == wf::PropertyType::String)
            p.text = s.GetString();
    } else if (o.try_as<wuxc::TextBox>() || o.try_as<wuxc::ComboBox>() || o.try_as<wuxc::PasswordBox>() || o.try_as<wuxc::RichEditBox>() ||
               o.try_as<wuxc::ProgressBar>())
        p.role = Veil::Role::Input;
    return p;
}

// Um texto dentro de um botão conta como o nome dele.
static std::vector<wux::DependencyObject> Kids(wux::DependencyObject const& o) {
    std::vector<wux::DependencyObject> v;
    for (int i = 0, n = wuxm::VisualTreeHelper::GetChildrenCount(o); i < n; i++)
        v.push_back(wuxm::VisualTreeHelper::GetChild(o, i));
    return v;
}

// Uma volta do relógio desta thread.
static void VeilTick() {
    std::vector<std::shared_ptr<Veiled>> mine;
    {
        std::lock_guard l(g_mutex);
        for (auto& v : g_veils)
            if (v->dispatcher.HasThreadAccess())
                mine.push_back(v);
    }
    bool busy = false;
    ULONGLONG t = GetTickCount64();
    std::vector<wux::FrameworkElement> seen;
    for (auto& v : mine) {
        auto anchor = v->anchor.get();
        bool gone = !anchor;
        try {
            // Um aviso com dois fundos é cuidado uma vez só: o segundo guardaria o valor já
            // escondido como original, e o aviso não voltaria.
            auto view = anchor ? ToastViewOf(anchor) : wux::FrameworkElement{nullptr};
            if (view && std::find(seen.begin(), seen.end(), view) != seen.end()) {
                gone = true;
            } else if (anchor) {
                if (view)
                    seen.push_back(view);
                std::vector<uint64_t> texts;
                bool actions = false;
                if (view && g_veilOn && !g_quit)
                    Veil::Read(wux::DependencyObject(view), Look, Kids, texts, actions);
                auto act = v->lease.Step(texts, actions, t, Veil::Confirm);
                if (act == Veil::Lease::Hide)
                    Cover(*v, view);
                else if (act == Veil::Lease::Show || (!view && v->opacity))
                    Unveil(*v);
                busy |= v->lease.hidden || (!texts.empty() && !v->lease.done);
                gone = !wuxm::VisualTreeHelper::GetParent(anchor);
            }
        } catch (...) {
            gone = true;
        }
        if (gone) {
            try {
                Unveil(*v);
            } catch (...) {
            }
            std::lock_guard l(g_mutex);
            std::erase(g_veils, v);
        }
    }
    bool none;
    {
        std::lock_guard l(g_mutex);
        none = std::none_of(g_veils.begin(), g_veils.end(), [](auto& v) { return v->dispatcher.HasThreadAccess(); });
    }
    if (t_clock) {
        if (none)
            t_clock->timer.Stop();
        else  // rápido só enquanto há o que decidir ou manter escondido
            t_clock->timer.Interval(std::chrono::milliseconds(busy ? 100 : 400));
    }
}

static void Watch(wux::FrameworkElement const& anchor) {
    {
        std::lock_guard l(g_mutex);
        auto v = std::make_shared<Veiled>();
        v->anchor = winrt::make_weak(anchor);
        v->dispatcher = anchor.Dispatcher();
        g_veils.push_back(std::move(v));
    }
    if (!t_clock) {
        t_clock = new VeilClock;
        t_clock->timer.Tick([](auto&&, auto&&) { VeilTick(); });
    }
    t_clock->timer.Interval(std::chrono::milliseconds(100));
    t_clock->timer.Start();
}

// Devolve os avisos desta thread ao que eram e para o relógio dela.
static void UnveilAll(CoreDispatcher const& d) {
    std::vector<std::shared_ptr<Veiled>> mine;
    {
        std::lock_guard l(g_mutex);
        for (auto& v : g_veils)
            if (v->dispatcher == d)
                mine.push_back(v);
        std::erase_if(g_veils, [&](auto& v) { return v->dispatcher == d; });
    }
    for (auto& v : mine)
        try {
            Unveil(*v);
        } catch (...) {
        }
    if (t_clock)
        t_clock->timer.Stop();
}

struct Tap : winrt::implements<Tap, IObjectWithSite, IVisualTreeServiceCallback2, winrt::non_agile> {
    com_ptr<IXamlDiagnostics> diag;

    HRESULT __stdcall SetSite(IUnknown* site) noexcept override {
        if (!site)
            return S_OK;
        site->QueryInterface(__uuidof(IXamlDiagnostics), diag.put_void());
        if (!diag)
            return E_NOINTERFACE;
        diag->QueryInterface(__uuidof(IVisualTreeService3), g_service.put_void());
        if (!g_service)
            return E_NOINTERFACE;
        g_callback.copy_from(static_cast<IVisualTreeServiceCallback2*>(this));
        // Em outra thread: o aviso percorre a árvore e voltaria a esta, travando.
        std::thread([] {
            auto s = g_service;
            auto c = g_callback;
            if (s && c && !g_quit)
                s->AdviseVisualTreeChange(c.get());
        }).detach();
        return S_OK;
    }
    HRESULT __stdcall GetSite(REFIID, void** s) noexcept override {
        *s = nullptr;
        return E_NOTIMPL;
    }
    HRESULT __stdcall OnVisualTreeChange(ParentChildRelation, VisualElement element, VisualMutationType mutation) noexcept override {
        if (mutation != Add || g_quit)
            return S_OK;
        Kind kind = KindOf(element.Type ? element.Type : L"", element.Name ? element.Name : L"");
        if (kind == Kind::None)
            return S_OK;
        try {
            wf::IInspectable o{nullptr};
            diag->GetIInspectableFromHandle(element.Handle, (::IInspectable**)winrt::put_abi(o));
            auto e = o.try_as<wux::FrameworkElement>();
            if (!e)
                return S_OK;
            {
                std::lock_guard l(g_mutex);
                // Os painéis são recriados a cada abertura: descarta os que sumiram.
                std::erase_if(g_targets, [](const Target& t) { return !t.element.get(); });
                std::erase_if(g_saved, [](const Saved& s) { return !s.object.get(); });
                g_targets.push_back({winrt::make_weak(e), e.Dispatcher(), kind});
            }
            // Ao alternar entre claro e escuro, refaz o vidro com a outra cor.
            if (kind != Kind::Text)
                e.ActualThemeChanged([kind](wux::FrameworkElement const& s, auto&&) {
                    if (g_enabled && !g_quit)
                        try {
                            Apply(s, kind);
                        } catch (...) {
                        }
                });
            if (g_enabled)
                Apply(e, kind);
            if (g_veilOn && (kind == Kind::Toast || kind == Kind::ToastOther))
                Watch(e);
        } catch (...) {
        }
        return S_OK;
    }
    HRESULT __stdcall OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept override { return S_OK; }
};

struct Factory : winrt::implements<Factory, IClassFactory, winrt::non_agile> {
    HRESULT __stdcall CreateInstance(IUnknown* outer, REFIID iid, void** out) noexcept override {
        *out = nullptr;
        if (outer)
            return CLASS_E_NOAGGREGATION;
        try {
            return winrt::make<Tap>().as(winrt::guid(iid), out), S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }
    HRESULT __stdcall LockServer(BOOL) noexcept override { return S_OK; }
};

static HRESULT GetClass(REFCLSID clsid, REFIID iid, void** out) {
    if (clsid != kTapId)
        return CLASS_E_CLASSNOTAVAILABLE;
    try {
        return winrt::make<Factory>().as(winrt::guid(iid), out), S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }
}

// Executa na thread de cada painel e espera, sem ficar preso se ela não responder.
static void OnPanelThreads(std::function<void(CoreDispatcher const&)> work) {
    std::vector<CoreDispatcher> all;
    {
        std::lock_guard l(g_mutex);
        for (auto& t : g_targets)
            if (std::find(all.begin(), all.end(), t.dispatcher) == all.end())
                all.push_back(t.dispatcher);
    }
    for (auto& d : all) {
        try {
            std::shared_ptr<void> done(CreateEventW(nullptr, TRUE, FALSE, nullptr), CloseHandle);
            d.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [work, d, done] {
                try {
                    work(d);
                } catch (...) {
                }
                SetEvent(done.get());
            });
            WaitForSingleObject(done.get(), 2000);
        } catch (...) {
        }
    }
}

static void Restore(CoreDispatcher const& d) {
    UnveilAll(d);
    std::vector<Saved> mine;
    {
        std::lock_guard l(g_mutex);
        for (auto& s : g_saved)
            if (s.dispatcher == d)
                mine.push_back(s);
        std::erase_if(g_saved, [&](const Saved& s) { return s.dispatcher == d; });
    }
    for (auto it = mine.rbegin(); it != mine.rend(); ++it) {
        auto o = it->object.get();
        if (!o)
            continue;
        try {
            if (it->value == wux::DependencyProperty::UnsetValue())
                o.ClearValue(it->property);
            else
                o.SetValue(it->property, it->value);
        } catch (...) {
        }
    }
}

static void Refresh() {
    OnPanelThreads([](CoreDispatcher const& d) {
        Restore(d);
        std::vector<Target> mine;
        {
            std::lock_guard l(g_mutex);
            for (auto& t : g_targets)
                if (t.dispatcher == d)
                    mine.push_back(t);
        }
        for (auto& t : mine)
            if (auto e = t.element.get())
                try {
                    if (g_enabled)
                        Apply(e, t.kind);
                    if (g_veilOn && (t.kind == Kind::Toast || t.kind == Kind::ToastOther))
                        Watch(e);
                } catch (...) {
                }
    });
}

static void LoadSettings() {
    g_enabled = Wh_GetIntSetting(L"windowsPanels");
    ReadAccentOption();
    g_veilOn = g_shellExperience && Wh_GetIntSetting(L"island") && Wh_GetIntSetting(L"islandHideWindowsToast");
    std::wstring found;
    com_ptr<IDWriteFactory> dw;
    com_ptr<IDWriteFontCollection> fonts;
    if (SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)dw.put())) &&
        SUCCEEDED(dw->GetSystemFontCollection(fonts.put(), FALSE))) {
        for (const std::wstring& f : {StrSetting(L"font"), std::wstring(L"SF Pro Text"), std::wstring(L"SF Pro Display"), std::wstring(L"SF Pro"), std::wstring(L"Inter")}) {
            UINT32 i;
            BOOL ok = FALSE;
            if (!f.empty() && SUCCEEDED(fonts->FindFamilyName(f.c_str(), &i, &ok)) && ok) {
                found = f;
                break;
            }
        }
    }
    std::lock_guard l(g_mutex);
    g_font = found;
}

// O XAML pode ainda não existir quando o mod é carregado: tenta até conseguir.
static void Connect() {
    typedef HRESULT(WINAPI * Init_t)(LPCWSTR, DWORD, LPCWSTR, LPCWSTR, CLSID, LPCWSTR);
    WCHAR path[MAX_PATH]{};
    if (!GetModuleFileNameW(g_module, path, MAX_PATH))
        return;
    while (!g_quit) {
        HMODULE xaml = GetModuleHandleW(L"Windows.UI.Xaml.dll");
        auto init = xaml ? (Init_t)GetProcAddress(xaml, "InitializeXamlDiagnosticsEx") : nullptr;
        if (init) {
            HRESULT hr = E_FAIL;
            for (int i = 1; i <= 64 && !g_quit; i++) {
                WCHAR name[64];
                swprintf_s(name, L"VisualDiagConnection%d", i);
                hr = init(name, GetCurrentProcessId(), L"", path, kTapId, nullptr);
                if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
                    break;
            }
            if (SUCCEEDED(hr))
                return;
        }
        for (int i = 0; i < 10 && !g_quit; i++)
            Sleep(100);
    }
}

static void Start() {
    WCHAR exe[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    PCWSTR name = wcsrchr(exe, L'\\');
    name = name ? name + 1 : exe;
    g_shellExperience = !_wcsicmp(name, L"ShellExperienceHost.exe");
    if (_wcsicmp(name, L"ShellHost.exe") && !g_shellExperience)
        return;
    LoadSettings();
    // O diagnóstico de XAML guarda ponteiros para este código: ele não pode ser
    // descarregado enquanto o processo existir.
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (PCWSTR)&kTapId, &g_module);
    if (g_module)
        std::thread(Connect).detach();
}

static void SettingsChanged() {
    if (!g_module)
        return;
    LoadSettings();
    Refresh();
}

static void Stop() {
    if (!g_module)
        return;
    g_quit = true;
    g_enabled = g_veilOn = false;
    if (g_service && g_callback)
        g_service->UnadviseVisualTreeChange(g_callback.get());
    OnPanelThreads(Restore);
}

}  // namespace Flyouts

// O sistema já declara a função sem exportá-la; aqui o XAML precisa achá-la.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"
extern "C" __declspec(dllexport) HRESULT WINAPI DllGetClassObject(REFCLSID clsid, REFIID iid, LPVOID* out) {
    return Flyouts::GetClass(clsid, iid, out);
}
#pragma clang diagnostic pop
#endif  // _WIN64
