// Monta a imagem a partir da árvore de composição das janelas do mod.
//
// Na área de trabalho isolada o Windows não compõe nada na tela, então o teste lê cada
// elemento (posição, escala, recorte, cor, superfície e desfoque) e compõe por conta
// própria, sempre do mesmo jeito. Animações em andamento não são lidas: as cenas são
// geradas com "reduzir animações".
#pragma once

// Copia o conteúdo de uma superfície de composição (ICompositionDrawingSurfaceInterop2).
struct ISuperficieCopiavel : ICompSurfaceInterop {
    virtual HRESULT __stdcall CopySurface(IUnknown*, int, int, const RECT*) = 0;
};
__CRT_UUID_DECL(ISuperficieCopiavel, 0x41E64AAE, 0x98C0, 0x4239, 0x8E, 0x95, 0xA3, 0x30, 0xDD, 0x6A, 0xA1, 0x8B)

namespace compositor {

using imagem::Imagem;

inline Imagem Copiar(wuc::CompositionDrawingSurface const& s) {
    auto tam = s.SizeInt32();
    Imagem im(tam.Width, tam.Height);
    D3D11_TEXTURE2D_DESC d{};
    d.Width = (UINT)tam.Width;
    d.Height = (UINT)tam.Height;
    d.MipLevels = d.ArraySize = 1;
    d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    d.SampleDesc.Count = 1;
    d.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
    winrt::com_ptr<ID3D11Texture2D> t, leitura;
    winrt::check_hresult(G->d3d->CreateTexture2D(&d, nullptr, t.put()));
    winrt::check_hresult(s.as<ISuperficieCopiavel>()->CopySurface(t.get(), 0, 0, nullptr));
    d.Usage = D3D11_USAGE_STAGING;
    d.BindFlags = 0;
    d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    winrt::check_hresult(G->d3d->CreateTexture2D(&d, nullptr, leitura.put()));
    winrt::com_ptr<ID3D11DeviceContext> c;
    G->d3d->GetImmediateContext(c.put());
    c->CopyResource(leitura.get(), t.get());
    D3D11_MAPPED_SUBRESOURCE m;
    winrt::check_hresult(c->Map(leitura.get(), 0, D3D11_MAP_READ, 0, &m));
    for (int y = 0; y < im.h; y++)
        memcpy(im.em(0, y), (BYTE*)m.pData + y * m.RowPitch, (size_t)im.w * 4);
    c->Unmap(leitura.get(), 0);
    return im;
}

struct Recorte {
    float x, y, w, h, raio;
};

// Quanto de um ponto está dentro de um retângulo arredondado, de 0 a 1.
inline float Cobertura(const Recorte& r, float px, float py) {
    float raio = std::clamp(r.raio, 0.f, std::min(r.w, r.h) / 2);
    float dx = fabsf(px - (r.x + r.w / 2)) - (r.w / 2 - raio), dy = fabsf(py - (r.y + r.h / 2)) - (r.h / 2 - raio);
    float d = hypotf(std::max(dx, 0.f), std::max(dy, 0.f)) + std::min(std::max(dx, dy), 0.f) - raio;
    return std::clamp(.5f - d, 0.f, 1.f);
}

struct Quadro {
    Imagem tela;
    POINT origem{};  // canto do monitor falso
    float desfoque = 27;
    std::vector<Recorte> recortes;

    // Chama `f` para cada ponto da área, já com a cobertura dos recortes.
    template <class F>
    void Cada(const Recorte& area, F f) {
        int x0 = std::max(0, (int)floorf(area.x - 1)), y0 = std::max(0, (int)floorf(area.y - 1));
        int x1 = std::min(tela.w, (int)ceilf(area.x + area.w + 1)), y1 = std::min(tela.h, (int)ceilf(area.y + area.h + 1));
        for (int y = y0; y < y1; y++)
            for (int x = x0; x < x1; x++) {
                float c = Cobertura(area, x + .5f, y + .5f);
                for (auto& r : recortes)
                    if (c > 0)
                        c *= Cobertura(r, x + .5f, y + .5f);
                if (c > 0)
                    f(x, y, c, tela.em(x, y));
            }
    }

    // Cor com alfa pré-multiplicado (0 a 255) sobre o ponto.
    static void Sobre(BYTE* d, const float s[4], float k) {
        float resto = 1 - s[3] * k / 255;
        for (int i = 0; i < 4; i++)
            d[i] = (BYTE)std::clamp(s[i] * k + d[i] * resto + .5f, 0.f, 255.f);
    }

    void Cor(const Recorte& area, winrt::Windows::UI::Color c, float opacidade) {
        float a = c.A / 255.f;
        float s[4] = {c.B * a, c.G * a, c.R * a, (float)c.A};
        Cada(area, [&](int, int, float cob, BYTE* d) { Sobre(d, s, cob * opacidade); });
    }

    // Desfoque do que já está atrás: três passadas de média, perto de um desfoque gaussiano.
    void Desfocar(const Recorte& area) {
        int x0 = std::max(0, (int)floorf(area.x)), y0 = std::max(0, (int)floorf(area.y));
        int x1 = std::min(tela.w, (int)ceilf(area.x + area.w)), y1 = std::min(tela.h, (int)ceilf(area.y + area.h));
        int w = x1 - x0, h = y1 - y0, r = std::max(1, (int)(desfoque + .5f));
        if (w < 1 || h < 1)
            return;
        std::vector<BYTE> a((size_t)w * h * 4), linha((size_t)std::max(w, h) * 4);
        for (int y = 0; y < h; y++)
            memcpy(&a[(size_t)y * w * 4], tela.em(x0, y0 + y), (size_t)w * 4);
        auto passada = [&](int n, int quantas, size_t passo, size_t salto) {
            for (int i = 0; i < quantas; i++) {
                BYTE* base = &a[i * salto];
                for (int j = 0; j < n; j++)
                    memcpy(&linha[(size_t)j * 4], base + j * passo, 4);
                int soma[4] = {}, largura = 2 * r + 1;
                auto em = [&](int j) { return &linha[(size_t)std::clamp(j, 0, n - 1) * 4]; };
                for (int j = -r; j <= r; j++)
                    for (int k = 0; k < 4; k++)
                        soma[k] += em(j)[k];
                for (int j = 0; j < n; j++) {
                    for (int k = 0; k < 4; k++) {
                        base[j * passo + k] = (BYTE)((soma[k] + largura / 2) / largura);
                        soma[k] += em(j + r + 1)[k] - em(j - r)[k];
                    }
                }
            }
        };
        for (int i = 0; i < 3; i++) {
            passada(w, h, 4, (size_t)w * 4);
            passada(h, w, (size_t)w * 4, 4);
        }
        Cada(area, [&](int x, int y, float cob, BYTE* d) {
            if (x < x0 || y < y0 || x >= x1 || y >= y1)
                return;
            const BYTE* s = &a[((size_t)(y - y0) * w + (x - x0)) * 4];
            for (int k = 0; k < 4; k++)
                d[k] = (BYTE)(s[k] * cob + d[k] * (1 - cob) + .5f);
        });
    }

    // Desenha o trecho `fonte` da imagem no retângulo de destino, com interpolação linear.
    void Desenhar(const Imagem& im, RECT fonte, const Recorte& destino, float opacidade) {
        float fw = (float)(fonte.right - fonte.left), fh = (float)(fonte.bottom - fonte.top);
        if (fw <= 0 || fh <= 0 || destino.w <= 0 || destino.h <= 0)
            return;
        Cada(destino, [&](int x, int y, float cob, BYTE* d) {
            float u = std::clamp(fonte.left + (x + .5f - destino.x) * fw / destino.w - .5f, (float)fonte.left, fonte.right - 1.f);
            float v = std::clamp(fonte.top + (y + .5f - destino.y) * fh / destino.h - .5f, (float)fonte.top, fonte.bottom - 1.f);
            int u0 = (int)u, v0 = (int)v, u1 = std::min(u0 + 1, (int)fonte.right - 1), v1 = std::min(v0 + 1, (int)fonte.bottom - 1);
            float du = u - u0, dv = v - v0, s[4];
            for (int k = 0; k < 4; k++)
                s[k] = (im.em(u0, v0)[k] * (1 - du) + im.em(u1, v0)[k] * du) * (1 - dv) + (im.em(u0, v1)[k] * (1 - du) + im.em(u1, v1)[k] * du) * dv;
            Sobre(d, s, cob * opacidade);
        });
    }

    // Retângulo arredondado de um ShapeVisual (a cápsula da ilha): preenchimento e borda.
    void Forma(wuc::CompositionSpriteShape const& f, float x, float y, float sx, float sy, float opacidade) {
        auto g = f.Geometry().as<wuc::CompositionRoundedRectangleGeometry>();
        auto o = g.Offset();
        auto t = g.Size();
        Recorte r{x + o.x * sx, y + o.y * sy, t.x * sx, t.y * sy, g.CornerRadius().x * sx};
        auto pintar = [&](winrt::Windows::UI::Color c, float traco) {
            float a = c.A / 255.f;
            float s[4] = {c.B * a, c.G * a, c.R * a, (float)c.A};
            float m = traco / 2 + 1;
            Cada({r.x - m, r.y - m, r.w + 2 * m, r.h + 2 * m, 0}, [&](int px, int py, float, BYTE* d) {
                float raio = std::clamp(r.raio, 0.f, std::min(r.w, r.h) / 2);
                float dx = fabsf(px + .5f - (r.x + r.w / 2)) - (r.w / 2 - raio), dy = fabsf(py + .5f - (r.y + r.h / 2)) - (r.h / 2 - raio);
                float dist = hypotf(std::max(dx, 0.f), std::max(dy, 0.f)) + std::min(std::max(dx, dy), 0.f) - raio;
                float cob = std::clamp(traco > 0 ? .5f + traco / 2 - fabsf(dist) : .5f - dist, 0.f, 1.f);
                if (cob > 0)
                    Sobre(d, s, cob * opacidade);
            });
        };
        if (auto b = f.FillBrush().try_as<wuc::CompositionColorBrush>())
            pintar(b.Color(), 0);
        if (auto b = f.StrokeBrush().try_as<wuc::CompositionColorBrush>())
            pintar(b.Color(), f.StrokeThickness() * sx);
    }

    void Visitar(wuc::Visual const& v, float x, float y, float sx, float sy, float opacidade) {
        if (!v.IsVisible())
            return;
        auto pos = v.Offset();
        auto esc = v.Scale();
        auto centro = v.CenterPoint();
        auto tam = v.Size();
        auto ancora = v.AnchorPoint();
        x += (pos.x - ancora.x * tam.x + centro.x * (1 - esc.x)) * sx;
        y += (pos.y - ancora.y * tam.y + centro.y * (1 - esc.y)) * sy;
        sx *= esc.x;
        sy *= esc.y;
        opacidade *= v.Opacity();
        if (opacidade <= 0)
            return;
        size_t antes = recortes.size();
        if (auto c = v.Clip().try_as<wuc::CompositionGeometricClip>())
            if (auto g = c.Geometry().try_as<wuc::CompositionRoundedRectangleGeometry>()) {
                auto o = g.Offset();
                auto t = g.Size();
                recortes.push_back({x + o.x * sx, y + o.y * sy, t.x * sx, t.y * sy, g.CornerRadius().x * sx});
            }
        if (auto s = v.try_as<wuc::SpriteVisual>()) {
            Recorte area{x, y, tam.x * sx, tam.y * sy, 0};
            auto b = s.Brush();
            if (auto cor = b.try_as<wuc::CompositionColorBrush>()) {
                Cor(area, cor.Color(), opacidade);
            } else if (auto sup = b.try_as<wuc::CompositionSurfaceBrush>()) {
                Imagem im = Copiar(sup.Surface().as<wuc::CompositionDrawingSurface>());
                Desenhar(im, {0, 0, im.w, im.h}, area, opacidade);
            } else if (auto n = b.try_as<wuc::CompositionNineGridBrush>()) {
                Imagem im = Copiar(n.Source().as<wuc::CompositionSurfaceBrush>().Surface().as<wuc::CompositionDrawingSurface>());
                int fx[] = {0, (int)n.LeftInset(), im.w - (int)n.RightInset(), im.w}, fy[] = {0, (int)n.TopInset(), im.h - (int)n.BottomInset(), im.h};
                float dx[] = {area.x, area.x + n.LeftInset(), area.x + area.w - n.RightInset(), area.x + area.w};
                float dy[] = {area.y, area.y + n.TopInset(), area.y + area.h - n.BottomInset(), area.y + area.h};
                for (int i = 0; i < 3; i++)
                    for (int j = 0; j < 3; j++)
                        Desenhar(im, {fx[i], fy[j], fx[i + 1], fy[j + 1]}, {dx[i], dy[j], dx[i + 1] - dx[i], dy[j + 1] - dy[j], 0}, opacidade);
            } else if (b) {
                Desfocar(area);
            }
        }
        if (auto s = v.try_as<wuc::ShapeVisual>())
            for (auto forma : s.Shapes())
                Forma(forma.as<wuc::CompositionSpriteShape>(), x, y, sx, sy, opacidade);
        if (auto c = v.try_as<wuc::ContainerVisual>())
            for (auto filho : c.Children())
                Visitar(filho, x, y, sx, sy, opacidade);
        recortes.resize(antes);
    }

    // `canto`: raio que o próprio Windows arredonda na janela (menus e a janela Sobre).
    // Uma janela sem vidro, com a própria árvore de visuais (a ilha).
    void Arvore(HWND h, wuc::Visual const& raiz) {
        if (!h || !raiz || !IsWindowVisible(h))
            return;
        RECT r;
        GetWindowRect(h, &r);
        Visitar(raiz, (float)(r.left - origem.x), (float)(r.top - origem.y), 1, 1, 1);
    }

    void Janela(Ui::GlassWin& g, float canto = 0) {
        if (!g.hwnd || !g.root)
            return;
        RECT r;
        GetWindowRect(g.hwnd, &r);
        float x = (float)(r.left - origem.x), y = (float)(r.top - origem.y);
        if (canto > 0)
            recortes.push_back({x, y, (float)(r.right - r.left), (float)(r.bottom - r.top), canto});
        Visitar(g.root, x, y, 1, 1, 1);
        recortes.clear();
    }
};

// Papel de parede próprio dos testes: formas planas com cores distintas, para o vidro ter o
// que desfocar sem usar imagens de terceiros.
inline Imagem Fundo(int w, int h, bool escuro) {
    Imagem im(w, h);
    auto cor = [&](UINT32 claro, UINT32 noite) { return escuro ? noite : claro; };
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float u = (float)x / w, v = (float)y / h;
            UINT32 c = v < .5f ? cor(0x9CC3F0, 0x16233F) : cor(0xB9D7F5, 0x111B33);
            if (hypotf(u - .22f, (v - .68f) * h / w) < .26f)
                c = cor(0x3D7BE0, 0x27489A);
            if (hypotf(u - .78f, (v - .22f) * h / w) < .19f)
                c = cor(0xF2A65A, 0x8A4A2B);
            if (fabsf(v - .92f + .45f * u) < .07f)
                c = cor(0x57C2A8, 0x1F6B60);
            if (hypotf(u - .57f, (v - .83f) * h / w) < .11f)
                c = cor(0xD96A9A, 0x7B2F55);
            BYTE* p = im.em(x, y);
            p[0] = (BYTE)c, p[1] = (BYTE)(c >> 8), p[2] = (BYTE)(c >> 16), p[3] = 255;
        }
    return im;
}

}  // namespace compositor
