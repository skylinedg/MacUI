////////////////////////////////////////////////////////////////////////////////
// Indicador de volume e alertas

static void CloseOsd() {
    g_osd.Close();
    UpdateWidgetVisibility();
}

static void ShowOsd(bool bright = false);
bool g_osdBright;  // o indicador antigo mostra o brilho, não o volume

// O brilho guardado pelo Windows mudou (teclas, ou o controle de algum painel).
static void BrightnessSeen(int level) {
    ULONGLONG t = GetTickCount64();
    SYSTEM_POWER_STATUS ps{};
    GetSystemPowerStatus(&ps);
    bool news = g_rules.Brightness(level, ps.ACLineStatus == 1, t);
    NoticeFlush();
    bool ours = t - g_brightAt < 1500;  // o eco do que acabamos de gravar
    if (!ours && Q.p.Open() && Q.page == PAGE_MAIN && !Q.p.dragging && Y.bright >= 0 && Y.bright != level) {
        Y.bright = level;
        Q.p.Paint();
    }
    if (!S.brightnessIndicator)
        return;
    bool open = I.win ? Indicating(L"brightness") : g_osd.Open() && g_osdBright;
    if (open && !ours)
        g_brightShown = level;
    if (!news) {
        if (open && I.win)
            IslandUpdate(true);
        else if (open)
            g_osd.Paint();
        return;
    }
    // Com um painel à vista, a pessoa já vê o controle; e o nosso ajuste não abre nada.
    if (g_fullscreen || g_locked || g_flyoutOpen || Q.p.Open() || (ours && !open))
        return;
    if (!ours)
        g_brightShown = level;
    if (I.win)
        IslandIndicator(L"brightness");
    else
        ShowOsd(true);
}

// O controle do indicador de brilho: o mesmo caminho do controle da Central.
static void DragIndicator(float x) {
    Y.bright = g_brightShown;
    DragBrightness(std::clamp(x, 0.f, 1.f));
    g_brightShown = Y.bright;
    if (I.win)
        IslandUpdate(true);
    else if (g_osd.Open())
        g_osd.Paint();
}

static void VolumeKey(int what) {
    auto e = Endpoint();
    if (!e)
        return;
    BOOL mute = FALSE;
    e->GetMute(&mute);
    if (what == 0) {
        e->SetMute(!mute, nullptr);
    } else {
        float v = 0;
        e->GetMasterVolumeLevelScalar(&v);
        v = std::clamp(roundf((v + what * .02f) * 50) / 50, 0.f, 1.f);
        e->SetMasterVolumeLevelScalar(v, nullptr);
        if (mute && what > 0)
            e->SetMute(FALSE, nullptr);
    }
    UpdateVolume();
    if (Q.p.Open())  // o controle de som já está à vista
        Q.p.Paint();
    else if (I.win)
        IslandVolume();
    else
        ShowOsd();
}

static void ShowOsd(bool bright) {
    g_osdBright = bright;
    g_osd.radius = 18;
    g_osd.paint = [](Canvas& c) {
        int v = g_osdBright ? g_brightShown : B.muted ? 0 : std::max(0, B.volume);
        c.Icon(g_osdBright ? L"\uE706" : VolumeGlyph(), {14, 0, 46, g_osd.h}, 20, T.text);
        Rect r{56, g_osd.h / 2 - 3.5f, g_osd.w - 58, g_osd.h / 2 + 3.5f};
        c.Plate(r, 3.5f, T.off);
        if (v)
            c.Fill({r.left, r.top, r.left + std::max(7.f, (r.right - r.left) * v / 100), r.bottom}, 3.5f, T.text);
        c.Right(std::to_wstring(v), {0, 0, g_osd.w - 18, g_osd.h - 1}, 13.5f, T.text, 600);
    };
    if (g_osd.Open()) {
        g_osd.Paint();
    } else {
        float w = 272;
        g_osd.primaryOnly = true;  // como o indicador do Windows
        g_osd.Show(w, 50, g_mon.right - (int)((w + 14) * g_scale), g_mon.top + (int)(((B.win.hwnd ? S.barHeight : 0) + 12) * g_scale), false);
        SetWindowLongW(g_osd.win.hwnd, GWL_EXSTYLE, GetWindowLongW(g_osd.win.hwnd, GWL_EXSTYLE) | WS_EX_TRANSPARENT | WS_EX_LAYERED);
    }
    UpdateWidgetVisibility();
    SetTimer(g_ctl, TIMER_OSD, 1500, nullptr);
}

static void Alert(const std::wstring& title, const std::wstring& text, const std::wstring& ok, std::function<void()> act,
                  bool only) {
    ClosePopup();
    CloseControl();
    CloseStart();
    IslandYield(false);
    g_alert.Close();
    auto done = [act](bool yes) {
        g_alert.Close();
        if (yes)
            act();
    };
    Canvas measure{nullptr};
    const float w = 276;
    float th = measure.Wrap(title, {20, 0, w - 20, 200}, 14, T.text, 700), bh = measure.Wrap(text, {20, 0, w - 20, 300}, 12.5f, T.text);
    g_alert.radius = 18;
    g_alert.paint = [=](Canvas& c) {
        Rect logo{w / 2 - 27, 20, w / 2 + 27, 74};
        DrawPanes(c, logo, 2.6f, 10, 1.6f, [&](ID2D1Geometry* g, Rect p, int) {
            auto b = c.Gradient({p.left, p.top}, {p.right, p.bottom}, {{0, Ink(C(0x5AC8FA))}, {1, Ink(C(0x0A7AFF))}});
            c.dc->FillGeometry(g, b.get());
        });
        c.Wrap(title, {20, 86, w - 20, 86 + th + 4}, 14, T.text, 700);
        c.Wrap(text, {20, 92 + th, w - 20, 96 + th + bh}, 12.5f, T.text);
        float y = 108 + th + bh;
        for (int i = only ? 1 : 0; i < 2; i++) {
            Rect r{only ? 16 : i ? w / 2 + 5 : 16, y, i ? w - 16 : w / 2 - 5, y + 32};
            bool down = g_alert.Down(r), hot = g_alert.Hover(r);
            if (!i)
                c.Plate(r, 8, hot ? T.tileHot : T.off, hot);
            else
                c.Fill(r, 8, C(g_hc.on ? AccentColor() : down ? Blend(AccentColor(), 0x000000, .2f) : hot ? Blend(AccentColor(), 0xFFFFFF, .13f) : AccentColor()));
            if (g_hc.on && i && hot)
                c.Plate(r, 8, {});
            c.Center(i ? ok : Tr(L"Cancelar", L"Cancel"), {r.left, r.top, r.right, r.bottom - 1}, 13, i ? OnAccent() : T.text, 600);
            g_alert.Add(r, [done, i] { done(i); });
        }
    };
    g_alert.key = [done](UINT m, WPARAM k) {
        if (m == WM_KEYDOWN && (k == VK_ESCAPE || k == VK_RETURN))
            RunLater([done, k] { done(k == VK_RETURN); });
    };
    float h = 156 + th + bh;
    const Screen at = g_at;
    g_alert.Show(w, h, (at.mon.left + at.mon.right - (int)(w * at.scale)) / 2, at.mon.top + (int)((at.mon.bottom - at.mon.top - h * at.scale) * .36f), true);
}

static void RecycleRefused() {
    Alert(Tr(L"Os arquivos não foram para a Lixeira", L"The files were not moved to the Recycle Bin"),
          Tr(L"O Windows não conseguiria recuperá-los depois, então o MacUI não mexeu neles.",
             L"Windows could not recover them later, so MacUI left them alone."),
          L"OK", [] {}, true);
}

static void RecycleDropped(const std::vector<std::wstring>& files) {
    ShellJob([files] {
        const bool ok = Recycle(files);
        PostMessageW(g_ctl, WM_APP_REFRESH, 0, 0);
        if (!ok)
            NewsLater(RecycleRefused);
    });
}

static bool AppHandles(const std::wstring& aumid, const std::wstring& ext) { return g_calls.handles(aumid, ext); }
static void AppActivate(const std::wstring& aumid, const std::vector<std::wstring>& files) { g_calls.activate(aumid, files); }
static void FilesToBin(const std::vector<std::wstring>& files) { g_calls.recycle(files); }

static void ConfirmPower(bool restart) {
    if (restart)
        Alert(Tr(L"Tem certeza de que deseja reiniciar o computador agora?", L"Are you sure you want to restart your computer now?"), Tr(L"Os apps abertos serão encerrados. Salve seus documentos antes de continuar.", L"Open apps will be closed. Save your documents before continuing."), Tr(L"Reiniciar", L"Restart"), [] { PowerOff(EWX_REBOOT); });
    else
        Alert(Tr(L"Tem certeza de que deseja desligar o computador agora?", L"Are you sure you want to shut down your computer now?"), Tr(L"Os apps abertos serão encerrados. Salve seus documentos antes de continuar.", L"Open apps will be closed. Save your documents before continuing."), Tr(L"Desligar", L"Shut Down"), [] { PowerOff(EWX_POWEROFF); });
}

static void ConfirmSignOut() {
    Alert(Tr(L"Tem certeza de que deseja encerrar a sessão?", L"Are you sure you want to sign out?"), Tr(L"Os apps abertos serão encerrados. Salve seus documentos antes de continuar.", L"Open apps will be closed. Save your documents before continuing."), Tr(L"Encerrar Sessão", L"Sign Out"), [] { PowerOff(EWX_LOGOFF); });
}
