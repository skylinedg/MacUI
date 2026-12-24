// Imagem em memória, PNG e comparação com a referência.
#pragma once

namespace imagem {

// BGRA com alfa pré-multiplicado, como as superfícies do mod.
struct Imagem {
    int w = 0, h = 0;
    std::vector<BYTE> px;
    Imagem() = default;
    Imagem(int largura, int altura) : w(largura), h(altura), px((size_t)largura * altura * 4) {}
    BYTE* em(int x, int y) { return &px[((size_t)y * w + x) * 4]; }
    const BYTE* em(int x, int y) const { return &px[((size_t)y * w + x) * 4]; }
};

inline winrt::com_ptr<IWICImagingFactory> Wic() {
    winrt::com_ptr<IWICImagingFactory> f;
    winrt::check_hresult(::CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(f.put())));
    return f;
}

// Grava sem transparência, pois a imagem final já está sobre o fundo.
inline void Gravar(const Imagem& im, const std::wstring& caminho) {
    auto f = Wic();
    winrt::com_ptr<IWICStream> s;
    winrt::com_ptr<IWICBitmapEncoder> e;
    winrt::com_ptr<IWICBitmapFrameEncode> q;
    winrt::com_ptr<IPropertyBag2> op;
    winrt::check_hresult(f->CreateStream(s.put()));
    winrt::check_hresult(s->InitializeFromFilename(caminho.c_str(), GENERIC_WRITE));
    winrt::check_hresult(f->CreateEncoder(GUID_ContainerFormatPng, nullptr, e.put()));
    winrt::check_hresult(e->Initialize(s.get(), WICBitmapEncoderNoCache));
    winrt::check_hresult(e->CreateNewFrame(q.put(), op.put()));
    PROPBAG2 nome{};
    nome.pstrName = (LPOLESTR)L"FilterOption";
    VARIANT v{};
    v.vt = VT_UI1;
    v.bVal = WICPngFilterAdaptive;
    op->Write(1, &nome, &v);
    winrt::check_hresult(q->Initialize(op.get()));
    winrt::check_hresult(q->SetSize((UINT)im.w, (UINT)im.h));
    WICPixelFormatGUID formato = GUID_WICPixelFormat24bppBGR;
    winrt::check_hresult(q->SetPixelFormat(&formato));
    std::vector<BYTE> linha((size_t)im.w * 3);
    for (int y = 0; y < im.h; y++) {
        for (int x = 0; x < im.w; x++)
            memcpy(&linha[(size_t)x * 3], im.em(x, y), 3);
        winrt::check_hresult(q->WritePixels(1, (UINT)linha.size(), (UINT)linha.size(), linha.data()));
    }
    winrt::check_hresult(q->Commit());
    winrt::check_hresult(e->Commit());
}

inline bool Ler(const std::wstring& caminho, Imagem& im) {
    auto f = Wic();
    winrt::com_ptr<IWICBitmapDecoder> d;
    winrt::com_ptr<IWICBitmapFrameDecode> q;
    winrt::com_ptr<IWICFormatConverter> c;
    UINT w = 0, h = 0;
    if (FAILED(f->CreateDecoderFromFilename(caminho.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, d.put())) || FAILED(d->GetFrame(0, q.put())) ||
        FAILED(q->GetSize(&w, &h)) || FAILED(f->CreateFormatConverter(c.put())) ||
        FAILED(c->Initialize(q.get(), GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)))
        return false;
    im = Imagem((int)w, (int)h);
    return SUCCEEDED(c->CopyPixels(nullptr, w * 4, (UINT)im.px.size(), im.px.data()));
}

////////////////////////////////////////////////////////////////////////////////
// Comparação
//
// A tolerância cobre pequenas diferenças de suavização das letras. Três limites, pelo
// maior desvio entre os canais de cada ponto, para pegar os três tipos de mudança:
//   forte  algo saiu do lugar (poucos pontos, muito diferentes)
//   médio  uma cor ou transparência mudou em uma área
//   leve   o tom de uma área grande mudou

struct Diferenca {
    bool mudou = false;
    size_t fortes = 0, medios = 0, leves = 0;
    int maior = 0;
    RECT onde{INT_MAX, INT_MAX, 0, 0};  // área dos pontos acima do limite médio
};

inline Diferenca Comparar(const Imagem& a, const Imagem& b, Imagem* mapa = nullptr) {
    Diferenca d;
    if (a.w != b.w || a.h != b.h) {
        d.mudou = true;
        d.maior = 255;
        d.onde = {0, 0, a.w, a.h};
        return d;
    }
    if (mapa)
        *mapa = Imagem(a.w, a.h);
    for (int y = 0; y < a.h; y++)
        for (int x = 0; x < a.w; x++) {
            const BYTE *p = a.em(x, y), *q = b.em(x, y);
            int m = std::max({abs(p[0] - q[0]), abs(p[1] - q[1]), abs(p[2] - q[2])});
            d.maior = std::max(d.maior, m);
            d.fortes += m > 40;
            d.medios += m > 7;
            d.leves += m > 1;
            if (m > 7) {
                d.onde.left = std::min<LONG>(d.onde.left, x);
                d.onde.top = std::min<LONG>(d.onde.top, y);
                d.onde.right = std::max<LONG>(d.onde.right, x + 1);
                d.onde.bottom = std::max<LONG>(d.onde.bottom, y + 1);
            }
            if (mapa) {
                // A imagem nova esmaecida, com o que mudou em magenta.
                BYTE* r = mapa->em(x, y);
                if (m > 1) {
                    r[0] = 255, r[1] = 0, r[2] = 255;
                } else {
                    for (int i = 0; i < 3; i++)
                        r[i] = (BYTE)(q[i] / 3 + 170);
                }
                r[3] = 255;
            }
        }
    size_t area = (size_t)a.w * a.h;
    d.mudou = d.fortes > 24 || d.medios > std::max<size_t>(150, area / 2000) || d.leves > std::max<size_t>(2000, area / 20);
    return d;
}

}  // namespace imagem
