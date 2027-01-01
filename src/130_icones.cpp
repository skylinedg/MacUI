////////////////////////////////////////////////////////////////////////////////
// Desenho dos ícones do Dock. Todos recebem uma área de 100 x 100 unidades.

static void DrawBitmap(Canvas& c, IconImage& im, Rect dst, bool cover = false) {
    com_ptr<ID2D1Bitmap> b = im.serial == G->serial ? im.bmp : nullptr;
    if (!b)
        c.dc->CreateBitmap({(UINT32)im.w, (UINT32)im.h}, im.px.data(), (UINT32)im.w * 4,
                           D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)), b.put());
    if (!b)
        return;
    im.bmp = b;
    im.serial = G->serial;
    Rect src{(float)im.box.left, (float)im.box.top, (float)im.box.right, (float)im.box.bottom};
    float sw = src.right - src.left, sh = src.bottom - src.top, dw = dst.right - dst.left, dh = dst.bottom - dst.top;
    float k = cover ? std::max(dw / sw, dh / sh) : std::min(dw / sw, dh / sh), cx = (dst.left + dst.right) / 2, cy = (dst.top + dst.bottom) / 2;
    Rect d{cx - sw * k / 2, cy - sh * k / 2, cx + sw * k / 2, cy + sh * k / 2};
    c.dc->DrawBitmap(b.get(), &d, 1, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC, &src);
}

constexpr Rect kTile = {2, 2, 98, 98};
constexpr float kTileR = 22;

static void TileBase(Canvas& c, D2D1_COLOR_F top, D2D1_COLOR_F bottom) {
    for (int i = 3; i > 0; i--)  // sombra suave
        c.Fill({2.f - i * .4f, 2.f + i * .7f, 98.f + i * .4f, 98.f + i * .6f}, kTileR + i, C(0x0A1E3C, .05f));
    auto g = c.Gradient({0, 2}, {0, 98}, {{0, top}, {1, bottom}});
    c.dc->FillRoundedRectangle({kTile, kTileR, kTileR}, g.get());
}

static void GlassTile(Canvas& c) {
    if (g_hc.on)  // sem vidro: o contorno, e o desenho na cor do texto
        return c.Stroke({3.5f, 3.5f, 96.5f, 96.5f}, kTileR - 1.5f, C(g_hc.text), 3);
    auto g = c.Gradient({0, 0}, {100, 100}, {{0, C(0xFFFFFF, .42f)}, {.5f, C(0xFFFFFF, .16f)}, {1, C(0xFFFFFF, .30f)}});
    c.dc->FillRoundedRectangle({kTile, kTileR, kTileR}, g.get());
    c.Stroke({2.7f, 2.7f, 97.3f, 97.3f}, kTileR - .7f, C(0xFFFFFF, .55f), 1.4f);
}

// Logo de quatro painéis. Somente o canto externo de cada painel é bem arredondado.
static void DrawPanes(Canvas& c, Rect r, float gap, float outer, float inner,
                      const std::function<void(ID2D1Geometry*, Rect, int)>& paint) {
    float mx = (r.left + r.right) / 2, my = (r.top + r.bottom) / 2, g = gap / 2;
    for (int i = 0; i < 4; i++) {
        bool rt = i & 1, bt = i & 2;
        Rect p{rt ? mx + g : r.left, bt ? my + g : r.top, rt ? r.right : mx - g, bt ? r.bottom : my - g};
        float rad[4] = {inner, inner, inner, inner};  // sup-esq, sup-dir, inf-dir, inf-esq
        rad[bt ? (rt ? 2 : 3) : (rt ? 1 : 0)] = outer;
        auto geo = c.Path([&](ID2D1GeometrySink* s) {
            auto arc = [&](float x, float y, float q) { s->AddArc({{x, y}, {q, q}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL}); };
            s->BeginFigure({p.left + rad[0], p.top}, D2D1_FIGURE_BEGIN_FILLED);
            s->AddLine({p.right - rad[1], p.top});
            arc(p.right, p.top + rad[1], rad[1]);
            s->AddLine({p.right, p.bottom - rad[2]});
            arc(p.right - rad[2], p.bottom, rad[2]);
            s->AddLine({p.left + rad[3], p.bottom});
            arc(p.left, p.bottom - rad[3], rad[3]);
            s->AddLine({p.left, p.top + rad[0]});
            arc(p.left + rad[0], p.top, rad[0]);
            s->EndFigure(D2D1_FIGURE_END_CLOSED);
        });
        paint(geo.get(), p, i);
    }
}

static void DrawStart(Canvas& c) {
    GlassTile(c);
    DrawPanes(c, {17, 17, 83, 83}, 4, 13, 2.5f, [&](ID2D1Geometry* g, Rect p, int) {
        auto b = c.Gradient({p.left, p.top}, {p.right, p.bottom}, {{0, C(0xFFFFFF, .98f)}, {1, C(0xDCE8FA, .86f)}});
        if (g_hc.on)
            return c.dc->FillGeometry(g, c.Brush(C(g_hc.text)).get());
        c.dc->FillGeometry(g, b.get());
    });
}

static void DrawFolder(Canvas& c) {
    TileBase(c, C(0xFFFFFF), C(0xF1F5FA));
    auto back = c.Path([](ID2D1GeometrySink* s) {
        s->BeginFigure({12, 30}, D2D1_FIGURE_BEGIN_FILLED);
        s->AddBezier({{12, 25}, {14, 23}, {19, 23}});
        s->AddLine({36, 23});
        s->AddBezier({{41, 23}, {42, 28}, {47, 28}});
        s->AddLine({81, 28});
        s->AddBezier({{86, 28}, {88, 30}, {88, 35}});
        s->AddLine({88, 60});
        s->AddLine({12, 60});
        s->EndFigure(D2D1_FIGURE_END_CLOSED);
    });
    auto g1 = c.Gradient({0, 23}, {0, 45}, {{0, C(0x1B8FD6)}, {1, C(0x2FA5E8)}});
    c.dc->FillGeometry(back.get(), g1.get());
    auto g2 = c.Gradient({0, 35}, {0, 78}, {{0, C(0x7ACBFF)}, {1, C(0x4FB4F5)}});
    c.dc->FillRoundedRectangle({{12, 35, 88, 78}, 6, 6}, g2.get());
    c.Line(17, 36, 83, 36, C(0xFFFFFF, .55f), 1.2f);
}

static void DrawStore(Canvas& c) {
    GlassTile(c);
    auto handle = c.Path([](ID2D1GeometrySink* s) {
        s->BeginFigure({37, 38}, D2D1_FIGURE_BEGIN_HOLLOW);
        s->AddLine({37, 28});
        s->AddArc({{63, 28}, {13, 13}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL});
        s->AddLine({63, 38});
        s->EndFigure(D2D1_FIGURE_END_OPEN);
    });
    c.dc->DrawGeometry(handle.get(), c.Brush(Ink(C(0xF4F8FF))).get(), 4.5f);
    auto g = c.Gradient({0, 34}, {0, 82}, {{0, C(0xFFFFFF)}, {1, C(0xE3EAF5)}});
    if (g_hc.on)
        c.dc->FillRoundedRectangle({{19, 34, 81, 82}, 9, 9}, c.Brush(C(g_hc.text)).get());
    else
        c.dc->FillRoundedRectangle({{19, 34, 81, 82}, 9, 9}, g.get());
    const UINT32 col[] = {0xF25022, 0x7FBA00, 0x00A4EF, 0xFFB900};
    for (int i = 0; i < 4; i++) {
        int column = i & 1, row = i / 2;
        float x = 36.f + column * 15, y = 44.f + row * 15;
        c.Fill({x, y, x + 13, y + 13}, 1, C(col[i]));
    }
}

static void DrawSettings(Canvas& c) {
    TileBase(c, C(0xB9BDC4), C(0x7E838C));
    const D2D1_POINT_2F o{50, 50};
    auto gear = c.Path([&](ID2D1GeometrySink* s) {
        const int n = 30;
        for (int i = 0; i < n * 4; i++) {
            float a = (i + .5f) * 2 * 3.14159265f / (n * 4), r = (i % 4 < 2) ? 38.f : 33.5f;
            D2D1_POINT_2F p{o.x + r * cosf(a), o.y + r * sinf(a)};
            if (i == 0)
                s->BeginFigure(p, D2D1_FIGURE_BEGIN_FILLED);
            else
                s->AddLine(p);
        }
        s->EndFigure(D2D1_FIGURE_END_CLOSED);
    });
    c.dc->FillGeometry(gear.get(), c.Brush(C(0x2D3036)).get());
    c.dc->DrawEllipse({o, 28, 28}, c.Brush(C(0xAEB3BB)).get(), 4.5f);
    c.Dot(o.x, o.y, 24.5f, C(0x44484F));
    for (int i = 0; i < 6; i++) {
        float a = i * 3.14159265f / 3 + .26f;
        c.Line(o.x + 8 * cosf(a), o.y + 8 * sinf(a), o.x + 26 * cosf(a), o.y + 26 * sinf(a), C(0xAEB3BB), 4);
    }
    c.Dot(o.x, o.y, 9, C(0xAEB3BB));
    c.Dot(o.x, o.y, 4.5f, C(0x2D3036));
}

static void DrawTerminal(Canvas& c) {
    TileBase(c, C(0xB9BCC2), C(0x5E6168));
    c.Fill({6, 6, 94, 94}, 18.5f, C(0x0D0E10));
    c.Line(19, 22, 28, 29, C(0xFFFFFF), 3.6f);
    c.Line(28, 29, 19, 36, C(0xFFFFFF), 3.6f);
    c.Line(33, 38, 46, 38, C(0xFFFFFF), 3.6f);
}

static void DrawPhotos(Canvas& c) {
    TileBase(c, C(0xFFFFFF), C(0xF6F7FA));
    const UINT32 col[] = {0xFF9A1F, 0xF5C400, 0x9CCB3B, 0x4DBE7A, 0x3FA6E8, 0x7C7BE0, 0xC46BD6, 0xF4574D};
    D2D1_MATRIX_3X2_F old;
    c.dc->GetTransform(&old);
    for (int i = 0; i < 8; i++) {
        c.dc->SetTransform(D2D1::Matrix3x2F::Rotation(i * 45.f, {50, 50}) * *D2D1::Matrix3x2F::ReinterpretBaseType(&old));
        c.Fill({39.5f, 13, 60.5f, 46}, 10.5f, C(col[i], .82f));
    }
    c.dc->SetTransform(old);
}

static void DrawTrash(Canvas& c, bool full) {
    auto body = c.Path([](ID2D1GeometrySink* s) {
        s->BeginFigure({10, 19}, D2D1_FIGURE_BEGIN_FILLED);
        s->AddLine({90, 19});
        s->AddLine({79, 88});
        s->AddBezier({{78, 95}, {74, 97}, {68, 97}});
        s->AddLine({32, 97});
        s->AddBezier({{26, 97}, {22, 95}, {21, 88}});
        s->EndFigure(D2D1_FIGURE_END_CLOSED);
    });
    if (full) {
        const float p[][4] = {{32, 15, 13, -12}, {52, 12, 15, 9}, {68, 17, 12, 20}};
        D2D1_MATRIX_3X2_F old;
        c.dc->GetTransform(&old);
        for (auto& q : p) {
            c.dc->SetTransform(D2D1::Matrix3x2F::Rotation(q[3], {q[0], q[1] + q[2]}) * *D2D1::Matrix3x2F::ReinterpretBaseType(&old));
            c.Fill({q[0] - q[2], q[1] - 6, q[0] + q[2], q[1] + 34}, 3, Ground(C(0xFAFBFD)));
            c.Stroke({q[0] - q[2], q[1] - 6, q[0] + q[2], q[1] + 34}, 3, Ink(C(0xB4BECB)), g_hc.on ? 3.f : .8f);
        }
        c.dc->SetTransform(old);
    }
    if (g_hc.on) {  // a lixeira em contorno; o que há nela aparece por cima da borda
        c.dc->FillGeometry(body.get(), c.Brush(C(g_hc.window)).get());
        c.dc->DrawGeometry(body.get(), c.Brush(C(g_hc.text)).get(), 4);
        c.dc->DrawEllipse({{50, 19}, 40, 6}, c.Brush(C(g_hc.text)).get(), 4);
        return;
    }
    auto g = c.Gradient({10, 0}, {90, 0}, {{0, C(0xE4EBF4, .92f)}, {.3f, C(0xFFFFFF, .80f)}, {.7f, C(0xD5DEEA, .78f)}, {1, C(0xB9C5D4, .92f)}});
    c.dc->FillGeometry(body.get(), g.get());
    c.dc->DrawGeometry(body.get(), c.Brush(C(0xFFFFFF, .75f)).get(), 1.4f);
    if (!full)
        c.dc->FillEllipse({{50, 19}, 40, 6}, c.Brush(C(0x8FA0B5, .75f)).get());
    c.dc->DrawEllipse({{50, 19}, 40, 6}, c.Brush(C(0xFFFFFF, .95f)).get(), 2.4f);
}

static void DrawAppTile(Canvas& c, IconImage* im) {
    if (im && im->fullBleed) {
        com_ptr<ID2D1RoundedRectangleGeometry> geo;
        TileBase(c, C(0xFFFFFF), C(0xFFFFFF));
        G->d2d->CreateRoundedRectangleGeometry({kTile, kTileR, kTileR}, geo.put());
        c.dc->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), geo.get()), nullptr);
        DrawBitmap(c, *im, {0, 0, 100, 100});
        c.dc->PopLayer();
        return;
    }
    TileBase(c, C(0xFFFFFF), C(0xF1F4F9));
    if (im)
        DrawBitmap(c, *im, {15, 15, 85, 85});
    else
        c.Icon(L"\uECAA", {0, 0, 100, 100}, 50, C(0x5A6472));
}

// Apps do Windows com arte própria.
// Apps com desenho próprio: não precisam do ícone do Windows.
static auto KnownApp(const std::wstring& k) -> void (*)(Canvas&) {
    return k == L"microsoft.windows.explorer"                   ? DrawFolder
           : k.starts_with(L"microsoft.windowsstore_")          ? DrawStore
           : k.starts_with(L"windows.immersivecontrolpanel_")   ? DrawSettings
           : k.starts_with(L"microsoft.windowsterminal")        ? DrawTerminal
           : k.starts_with(L"microsoft.windows.photos_")        ? DrawPhotos
                                                                : nullptr;
}

static bool DrawKnownApp(Canvas& c, const std::wstring& k) {
    auto draw = KnownApp(k);
    if (draw)
        draw(c);
    return draw != nullptr;
}
