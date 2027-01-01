////////////////////////////////////////////////////////////////////////////////
// Prévia com a barra de espaço
//
// Com um arquivo selecionado na pasta, Espaço abre a prévia; Espaço ou Esc fecha. Nada do
// arquivo é executado: a imagem passa pelo decodificador do Windows, o PDF pelo leitor do
// Windows, e o texto é só texto. Ler o arquivo fica em outra thread e a janela em mais uma:
// um arquivo enorme, corrompido ou num disco de rede lento não trava o Explorador.

constexpr WCHAR kLookClass[] = L"MacUI.QuickLook";
enum { WM_LOOK_OPEN = WM_APP + 1, WM_LOOK_DONE, WM_LOOK_CLOSE };
constexpr float kLookHead = 48, kLookLine = 18, kLookEdge = 14;
constexpr UINT kLookWait = 250;        // ms até mostrar "Carregando…"
constexpr DWORD kLookTyping = 1200;    // ms em que o Espaço ainda faz parte do nome digitado
constexpr UINT kLookFollow = 200;      // ms entre as conferências da seleção

enum class LookKind { None, Image, Pdf, Text };

// Pelo nome apenas: quem decide isto é a thread do Explorador, que não pode esperar o disco.
static LookKind LookKindOf(const std::wstring& path) {
    const std::wstring e = Lower(PathFindExtensionW(path.c_str()));
    auto in = [&](PCWSTR list) { return e.size() > 1 && wcsstr(list, (e + L" ").c_str()) != nullptr; };
    if (in(L".png .jpg .jpeg .jpe .jfif .gif .bmp .dib .tif .tiff .webp .heic .heif .avif .ico "))
        return LookKind::Image;
    if (e == L".pdf")
        return LookKind::Pdf;
    if (in(L".txt .text .md .log .csv .tsv .json .xml .ini .cfg .conf .yaml .yml .toml .srt .c .h .cpp .hpp .cc .cs .java .kt "
           L".js .mjs .ts .tsx .jsx .py .rb .rs .go .php .swift .lua .sql .ps1 .psm1 .psd1 .bat .cmd .sh .vbs .reg .inf "
           L".htm .html .css .scss .gitignore .gitattributes .editorconfig "))
        return LookKind::Text;
    return LookKind::None;
}

// O que fazer com uma tecla apertada na janela do Explorador.
enum class LookAct { Pass, Open, Close, Swallow };

// `list`: o foco está na lista de arquivos, e não num campo de texto, na árvore ou na barra.
static LookAct LookKeyAct(WPARAM key, bool list, bool modified, bool repeat, bool typing, bool shown) {
    if (!list || modified)
        return LookAct::Pass;
    if (key == VK_ESCAPE)
        return shown ? LookAct::Close : LookAct::Pass;
    if (key != VK_SPACE || typing)
        return LookAct::Pass;
    if (shown)
        return repeat ? LookAct::Swallow : LookAct::Close;
    return repeat ? LookAct::Pass : LookAct::Open;
}

static bool IsFileList(HWND h) {
    const std::wstring c = ClassOf(h);
    return (c == L"DirectUIHWND" || c == L"SysListView32") && ClassOf(GetParent(h)) == L"SHELLDLL_DefView";
}

// A janela que guarda o navegador da aba onde a lista está.
static HWND LookHost(HWND list) {
    for (HWND h = GetParent(list); h; h = GetParent(h))
        if (ClassOf(h) == L"ShellTabWindowClass")
            return h;
    return GetAncestor(list, GA_ROOT);
}

// O item selecionado na pasta: o que tem o foco, se estiver entre os selecionados. Vazio se não
// há seleção ou se o item não é um arquivo ou pasta do disco.
static std::wstring LookSelected(HWND host) {
    com_ptr<IShellBrowser> b;
    b.copy_from((IShellBrowser*)SendMessageW(host, WM_USER + 7, 0, 0));  // CWM_GETISHELLBROWSER
    com_ptr<IShellView> v;
    if (!b || FAILED(b->QueryActiveShellView(v.put())) || !v)
        return {};
    auto fv = v.try_as<IFolderView2>();
    int n = 0;
    if (!fv || FAILED(fv->ItemCount(SVGIO_SELECTION, &n)) || !n)
        return {};
    com_ptr<IShellItem> item;
    int at = -1;
    PITEMID_CHILD id = nullptr;
    DWORD state = 0;
    if (SUCCEEDED(fv->GetFocusedItem(&at)) && at >= 0 && SUCCEEDED(fv->Item(at, &id))) {
        if (SUCCEEDED(fv->GetSelectionState(id, &state)) && (state & SVSI_SELECT))
            fv->GetItem(at, IID_PPV_ARGS(item.put()));
        CoTaskMemFree(id);
    }
    if (!item) {
        com_ptr<IShellItemArray> all;
        if (SUCCEEDED(fv->GetSelection(FALSE, all.put())) && all)
            all->GetItemAt(0, item.put());
    }
    PWSTR s = nullptr;
    std::wstring path;
    if (item && SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &s)))
        path = s;
    CoTaskMemFree(s);
    return path;
}

////////////////////////////////////////////////////////////////////////////////
// Leitura, numa thread à parte

constexpr ULONGLONG kLookMaxBytes = 256ull << 20;  // imagem e PDF maiores ficam sem prévia
constexpr ULONGLONG kLookMaxPixels = 120'000'000;
constexpr DWORD kLookTextBytes = 128 << 10;        // do texto, só o começo
constexpr size_t kLookColumns = 500, kLookLines = 3000;

struct LookContent {
    LookKind kind = LookKind::None;  // None: só o cartão com o nome
    std::wstring path, name, detail, problem;
    std::vector<UINT32> px;  // imagem ou página, BGRA pré-multiplicado
    int w = 0, h = 0;
    UINT pages = 0, page = 0;
    std::vector<std::wstring> lines;
    bool folder = false;
};

// Linhas de um texto em UTF-8, UTF-16 ou na página de código do Windows. Falso se for binário.
// `cut`: só o começo do arquivo foi lido.
static bool LookLines(std::string bytes, bool cut, std::vector<std::wstring>& out) {
    std::wstring text;
    if (bytes.size() >= 2 && (BYTE)bytes[0] == 0xFF && (BYTE)bytes[1] == 0xFE) {
        text.assign((const wchar_t*)(bytes.data() + 2), (bytes.size() - 2) / 2);
    } else {
        const bool bom = bytes.starts_with("\xEF\xBB\xBF");
        if (bom)
            bytes.erase(0, 3);
        if (bytes.find('\0') != std::string::npos)
            return false;
        auto convert = [&](UINT page, DWORD flags) {
            int n = MultiByteToWideChar(page, flags, bytes.data(), (int)bytes.size(), nullptr, 0);
            text.resize(std::max(0, n));
            if (n > 0)
                MultiByteToWideChar(page, flags, bytes.data(), (int)bytes.size(), text.data(), n);
            return n > 0 || bytes.empty();
        };
        if (cut && !bytes.empty()) {  // o corte pode ter caído no meio de um caractere
            size_t i = bytes.size();
            while (i && bytes.size() - i < 3 && ((BYTE)bytes[i - 1] & 0xC0) == 0x80)
                i--;
            if (i && (BYTE)bytes[i - 1] >= 0xC0)
                bytes.resize(i - 1);
        }
        if (!convert(CP_UTF8, MB_ERR_INVALID_CHARS))
            convert(CP_ACP, 0);
    }
    std::wstring line;
    for (size_t i = 0; i < text.size() && out.size() < kLookLines; i++) {
        const wchar_t c = text[i];
        if (c == L'\n') {
            out.push_back(std::move(line));
            line.clear();
        } else if (line.size() < kLookColumns) {
            if (c == L'\t')
                line.append(4 - line.size() % 4, L' ');
            else if (c >= L' ')
                line += c;
        }
    }
    if (!line.empty() && out.size() < kLookLines)
        out.push_back(std::move(line));
    if (cut || out.size() >= kLookLines)
        out.push_back(L"…");
    return true;
}

static std::wstring LookBytes(ULONGLONG n) {
    WCHAR s[32]{};
    StrFormatByteSizeW((LONGLONG)n, s, 32);
    return s;
}

static com_ptr<IWICImagingFactory> LookWic() {
    return winrt::create_instance<IWICImagingFactory>(CLSID_WICImagingFactory);
}

// Reduz para caber em `max` (nunca amplia), gira como a foto pede e copia os pixels.
static void LookPixels(IWICImagingFactory* wic, IWICBitmapSource* source, UINT turn, SIZE max, LookContent& c) {
    UINT w = 0, h = 0;
    winrt::check_hresult(source->GetSize(&w, &h));
    const bool sideways = turn & 1;
    const double fit = std::min({1.0, (double)max.cx / (sideways ? h : w), (double)max.cy / (sideways ? w : h)});
    com_ptr<IWICBitmapSource> from;
    from.copy_from(source);
    if (fit < 1) {
        com_ptr<IWICBitmapScaler> scaler;
        winrt::check_hresult(wic->CreateBitmapScaler(scaler.put()));
        winrt::check_hresult(scaler->Initialize(from.get(), std::max(1u, (UINT)(w * fit + .5)), std::max(1u, (UINT)(h * fit + .5)), WICBitmapInterpolationModeFant));
        from = scaler;
    }
    com_ptr<IWICFormatConverter> bgra;
    winrt::check_hresult(wic->CreateFormatConverter(bgra.put()));
    winrt::check_hresult(bgra->Initialize(from.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom));
    from = bgra;
    if (turn) {
        // O giro lê a imagem fora de ordem: a cópia na memória evita decodificar várias vezes.
        com_ptr<IWICBitmap> whole;
        winrt::check_hresult(wic->CreateBitmapFromSource(from.get(), WICBitmapCacheOnLoad, whole.put()));
        com_ptr<IWICBitmapFlipRotator> rotator;
        winrt::check_hresult(wic->CreateBitmapFlipRotator(rotator.put()));
        const WICBitmapTransformOptions t[] = {WICBitmapTransformRotate0, WICBitmapTransformRotate90, WICBitmapTransformRotate180, WICBitmapTransformRotate270};
        winrt::check_hresult(rotator->Initialize(whole.get(), t[turn & 3]));
        from = rotator;
    }
    winrt::check_hresult(from->GetSize(&w, &h));
    c.px.resize((size_t)w * h);
    winrt::check_hresult(from->CopyPixels(nullptr, w * 4, w * h * 4, (BYTE*)c.px.data()));
    c.w = (int)w;
    c.h = (int)h;
}

static void LookImage(SIZE max, LookContent& c) {
    auto wic = LookWic();
    com_ptr<IWICBitmapDecoder> decoder;
    com_ptr<IWICBitmapFrameDecode> frame;
    winrt::check_hresult(wic->CreateDecoderFromFilename(c.path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, decoder.put()));
    winrt::check_hresult(decoder->GetFrame(0, frame.put()));
    UINT w = 0, h = 0;
    winrt::check_hresult(frame->GetSize(&w, &h));
    if ((ULONGLONG)w * h > kLookMaxPixels) {
        c.problem = Tr(L"Imagem grande demais para a prévia", L"Image too large to preview");
        return;
    }
    // Fotos deitadas dizem para que lado girar (EXIF).
    UINT turn = 0;
    com_ptr<IWICMetadataQueryReader> meta;
    if (SUCCEEDED(frame->GetMetadataQueryReader(meta.put())))
        for (PCWSTR q : {L"/app1/ifd/{ushort=274}", L"/ifd/{ushort=274}"}) {
            PROPVARIANT v{};
            if (SUCCEEDED(meta->GetMetadataByName(q, &v))) {
                if (v.vt == VT_UI2)
                    turn = v.uiVal == 6 || v.uiVal == 5 ? 1 : v.uiVal == 3 || v.uiVal == 4 ? 2 : v.uiVal == 8 || v.uiVal == 7 ? 3 : 0;
                PropVariantClear(&v);
                break;
            }
        }
    LookPixels(wic.get(), frame.get(), turn, max, c);
    c.detail = std::to_wstring(turn & 1 ? h : w) + L" × " + std::to_wstring(turn & 1 ? w : h) + L" · " + c.detail;
}

// Só o começo da interface nativa do leitor de PDF do Windows (windows.data.pdf.interop.h,
// que o compilador do Windhawk não traz), para ele desenhar com um dispositivo nosso.
struct LookPdfParams {
    D2D1_RECT_F source;
    UINT32 width, height;
    D2D1_COLOR_F background;
    BOOLEAN ignoreHighContrast;
};
struct ILookPdfRenderer : IUnknown {
    virtual HRESULT __stdcall RenderPageToSurface(IUnknown* page, IDXGISurface* surface, POINT offset, const LookPdfParams* params) = 0;
};

// A página em pixels, desenhada pelo processador (WARP): o driver de vídeo não é carregado
// para isso dentro do Explorador. Pelo caminho comum, ele prendia o processo ao fechar.
static void LookPdfPixels(IUnknown* page, SIZE size, LookContent& c) {
    using Create = HRESULT(WINAPI*)(IDXGIDevice*, ILookPdfRenderer**);
    static const HMODULE module = LoadLibraryExW(L"Windows.Data.Pdf.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    const auto create = module ? (Create)(void*)GetProcAddress(module, "PdfCreateRenderer") : nullptr;
    if (!create)
        winrt::throw_hresult(E_NOTIMPL);
    com_ptr<ID3D11Device> d3d;
    com_ptr<ID3D11DeviceContext> context;
    winrt::check_hresult(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION,
                                           d3d.put(), nullptr, context.put()));
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = size.cx;
    desc.Height = size.cy;
    desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    com_ptr<ID3D11Texture2D> drawn, copy;
    winrt::check_hresult(d3d->CreateTexture2D(&desc, nullptr, drawn.put()));
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    winrt::check_hresult(d3d->CreateTexture2D(&desc, nullptr, copy.put()));
    com_ptr<ILookPdfRenderer> renderer;
    winrt::check_hresult(create(d3d.as<IDXGIDevice>().get(), renderer.put()));
    const LookPdfParams params{{}, (UINT32)size.cx, (UINT32)size.cy, {1, 1, 1, 1}, TRUE};
    winrt::check_hresult(renderer->RenderPageToSurface(page, drawn.as<IDXGISurface>().get(), {0, 0}, &params));
    context->CopyResource(copy.get(), drawn.get());
    D3D11_MAPPED_SUBRESOURCE map{};
    winrt::check_hresult(context->Map(copy.get(), 0, D3D11_MAP_READ, 0, &map));
    c.px.resize((size_t)size.cx * size.cy);
    for (LONG y = 0; y < size.cy; y++)
        memcpy(&c.px[(size_t)y * size.cx], (const BYTE*)map.pData + y * map.RowPitch, (size_t)size.cx * 4);
    context->Unmap(copy.get(), 0);
    for (auto& p : c.px)
        p |= 0xFF000000;
    c.w = size.cx;
    c.h = size.cy;
}

// `max.cy` é a altura da página na tela.
static void LookPdf(SIZE max, LookContent& c) {
    using namespace winrt::Windows::Storage;
    namespace pdf = winrt::Windows::Data::Pdf;
    auto file = StorageFile::GetFileFromPathAsync(c.path).get();
    auto doc = pdf::PdfDocument::LoadFromFileAsync(file).get();
    c.pages = doc.PageCount();
    if (!c.pages) {
        c.problem = Tr(L"PDF sem páginas", L"PDF with no pages");
        return;
    }
    c.page = std::min(c.page, c.pages - 1);
    auto page = doc.GetPage(c.page);
    const auto size = page.Size();
    const double fit = std::min(max.cx / std::max(1.f, size.Width), max.cy / std::max(1.f, size.Height));
    const SIZE want{std::max(1L, std::lround(size.Width * fit)), std::max(1L, std::lround(size.Height * fit))};
    LookPdfPixels(winrt::get_unknown(page), want, c);
}

static void LookReadText(ULONGLONG size, LookContent& c) {
    HANDLE f = CreateFileW(c.path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        winrt::throw_last_error();
    std::string bytes(kLookTextBytes, '\0');
    DWORD read = 0;
    const BOOL ok = ReadFile(f, bytes.data(), kLookTextBytes, &read, nullptr);
    CloseHandle(f);
    winrt::check_bool(ok);
    bytes.resize(read);
    if (!LookLines(std::move(bytes), size > read, c.lines))
        c.problem = Tr(L"Este arquivo não é de texto", L"This is not a text file");
}

// Tudo o que a janela vai mostrar. `max`: o espaço para a imagem ou a página, em pixels.
static LookContent LookLoad(const std::wstring& path, UINT page, SIZE max) {
    LookContent c;
    c.path = path;
    c.name = PathFindFileNameW(path.c_str());
    c.page = page;
    WIN32_FILE_ATTRIBUTE_DATA a{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a)) {
        c.problem = Tr(L"Não foi possível ler o arquivo", L"The file could not be read");
        return c;
    }
    if (a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
        c.folder = true;
        c.detail = Tr(L"Pasta", L"Folder");
        return c;
    }
    const ULONGLONG size = (ULONGLONG)a.nFileSizeHigh << 32 | a.nFileSizeLow;
    c.detail = LookBytes(size);
    c.kind = LookKindOf(path);
    // Abrir um arquivo que só está na nuvem faria o Windows baixá-lo.
    if (a.dwFileAttributes & (FILE_ATTRIBUTE_OFFLINE | FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS | FILE_ATTRIBUTE_RECALL_ON_OPEN)) {
        c.problem = Tr(L"Está só na nuvem: abra para baixar", L"Only in the cloud: open it to download");
        return c;
    }
    if (c.kind == LookKind::None)
        return c;
    if (c.kind != LookKind::Text && size > kLookMaxBytes) {
        c.problem = Tr(L"Arquivo grande demais para a prévia", L"File too large to preview");
        return c;
    }
    try {
        if (c.kind == LookKind::Image)
            LookImage(max, c);
        else if (c.kind == LookKind::Pdf)
            LookPdf(max, c);
        else
            LookReadText(size, c);
    } catch (...) {  // corrompido, protegido por senha, sem permissão ou sem o decodificador
        c.px.clear();
        c.problem = Tr(L"Não foi possível mostrar a prévia", L"The preview could not be shown");
    }
    return c;
}

////////////////////////////////////////////////////////////////////////////////
// A janela, em uma thread só dela

std::atomic<HWND> g_look;
std::atomic<bool> g_lookShown;
std::atomic<int> g_lookLoads;  // leituras em andamento
std::atomic<unsigned> g_lookGen;
std::mutex g_lookLock;  // criação e fim da thread
HANDLE g_lookThread;

struct LookRequest {
    std::wstring path;
    HWND owner;
};

// O estado da janela; só a thread dela mexe.
struct LookWindow {
    LookContent c;
    HWND owner{};
    std::wstring path;  // o pedido mais recente
    float scale = 1;
    RECT work{};
    int top = 0;  // primeira linha de texto à mostra
    bool hot = false, waiting = false;
};

// O espaço para a imagem ou a página: 70% da tela para fotos, 80% de altura para PDF.
static SIZE LookRoom(const RECT& work, float scale, LookKind kind) {
    const LONG w = work.right - work.left, h = work.bottom - work.top;
    const float part = kind == LookKind::Pdf ? .82f : .7f;
    return {(LONG)(w * .7f), std::max(100L, (LONG)(h * part - kLookHead * scale))};
}

// Tamanho da janela, em pixels.
static SIZE LookSize(const LookContent& c, const RECT& work, float scale) {
    const float w = (work.right - work.left) / scale, h = (work.bottom - work.top) / scale;
    float cw = 440, ch = 210;
    if (c.problem.empty() && !c.px.empty()) {
        cw = std::max(320.f, c.w / scale);
        ch = std::max(160.f, c.h / scale) + kLookHead;
    } else if (c.problem.empty() && c.kind == LookKind::Text) {
        cw = std::min(700.f, w * .8f);
        ch = std::min(kLookHead + 2 * kLookEdge + std::max<size_t>(c.lines.size(), 6) * kLookLine, h * .8f);
    }
    return {(LONG)ceilf(cw * scale), (LONG)ceilf(ch * scale)};
}

static void LookPaint(Canvas& c, const LookWindow& v, float W, float H) {
    LoadContrast();
    const bool dark = AppsDark();
    const auto ink = Ink(dark ? C(0xFFFFFF, .92f) : C(0x16181D, .94f)), dim = Ink(dark ? C(0xFFFFFF, .55f) : C(0x16181D, .56f));
    const auto back = Ground(dark ? C(0x232428) : C(0xF6F7FA)), paper = Ground(dark ? C(0x1B1C1F) : C(0xFFFFFF));
    const auto line = Ink(dark ? C(0xFFFFFF, .10f) : C(0x000000, .10f));
    c.dc->Clear(back);
    const LookContent& k = v.c;
    // Cabeçalho: fechar, nome e detalhes.
    c.Disc(20, kLookHead / 2, 6.5f, C(0xFF5F57), v.hot);
    if (v.hot || g_hc.on) {
        const auto cross = !g_hc.on ? C(0x000000, .6f) : v.hot ? OnAccent() : ink;
        c.Line(17.4f, kLookHead / 2 - 2.6f, 22.6f, kLookHead / 2 + 2.6f, cross, 1.3f);
        c.Line(17.4f, kLookHead / 2 + 2.6f, 22.6f, kLookHead / 2 - 2.6f, cross, 1.3f);
    }
    std::wstring detail = k.detail;
    if (k.pages > 1)
        detail = Tr(L"Página ", L"Page ") + std::to_wstring(k.page + 1) + Tr(L" de ", L" of ") + std::to_wstring(k.pages) + L" · " + detail;
    c.Center(k.name, {40, 6, W - 40, 27}, 13.5f, ink, 600);
    c.Center(detail, {40, 25, W - 40, 42}, 11.5f, dim);
    c.HLine(0, W, kLookHead - 1, line);

    const Rect body{0, kLookHead, W, H};
    if (v.waiting) {
        c.Center(Tr(L"Carregando…", L"Loading…"), body, 14, dim);
    } else if (!k.problem.empty() || (k.px.empty() && k.kind != LookKind::Text)) {
        // Sem prévia: o desenho do tipo e o motivo (ou o nome). O tamanho já está no cabeçalho.
        const float mid = (body.top + body.bottom) / 2;
        c.Icon(k.folder ? L"\uE8B7" : k.kind == LookKind::Image ? L"\uEB9F" : L"\uE8A5", {0, mid - 44, W, mid + 8}, 40, dim);
        c.Center(k.problem.empty() ? k.name : k.problem, {16, mid + 18, W - 16, mid + 42}, 14, ink, 600);
    } else if (k.kind == LookKind::Text) {
        c.dc->FillRectangle({body.left, body.top, body.right, body.bottom}, c.Brush(paper).get());
        com_ptr<IDWriteTextFormat> mono;
        G->dw->CreateTextFormat(L"Cascadia Mono", nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.5f,
                                Tr(L"pt-BR", L"en-US"), mono.put());
        if (!mono)
            return;
        mono->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        c.dc->PushAxisAlignedClip({kLookEdge, body.top, body.right - kLookEdge, body.bottom}, D2D1_ANTIALIAS_MODE_ALIASED);
        float y = body.top + kLookEdge;
        for (size_t i = v.top; i < k.lines.size() && y < body.bottom; i++, y += kLookLine)
            c.dc->DrawText(k.lines[i].c_str(), (UINT32)k.lines[i].size(), mono.get(), {kLookEdge, y, 6000, y + kLookLine}, c.Brush(ink).get());
        c.dc->PopAxisAlignedClip();
    } else {
        com_ptr<ID2D1Bitmap> picture;
        const auto as = D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        // Pela interface antiga: a nova esconde estas duas funções com outras de mesmo nome.
        auto* target = static_cast<ID2D1RenderTarget*>(c.dc);
        if (FAILED(target->CreateBitmap(D2D1::SizeU(k.w, k.h), k.px.data(), k.w * 4, as, picture.put())))
            return;
        const float w = k.w / v.scale, h = k.h / v.scale;
        // Em pixels inteiros, para a imagem não borrar.
        const float x = roundf((W - w) / 2 * v.scale) / v.scale, y = roundf((body.top + (H - body.top - h) / 2) * v.scale) / v.scale;
        target->DrawBitmap(picture.get(), D2D1::RectF(x, y, x + w, y + h), 1, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }
    c.Edge(W, H);
}

static void LookRepaint(HWND h) { InvalidateRect(h, nullptr, FALSE); }

// Ajusta a janela ao conteúdo, no meio da tela do Explorador, e a mostra.
static void LookPlace(HWND h, LookWindow& v) {
    const SIZE s = v.waiting ? SIZE{(LONG)(440 * v.scale), (LONG)(210 * v.scale)} : LookSize(v.c, v.work, v.scale);
    const int x = (v.work.left + v.work.right - s.cx) / 2, y = (v.work.top + v.work.bottom - s.cy) / 2;
    SetWindowPos(h, HWND_TOPMOST, x, y, s.cx, s.cy, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    LookRepaint(h);
}

struct LookJob {
    HWND window;
    std::wstring path;
    UINT page;
    SIZE max;
    unsigned gen;
    HMODULE module;  // uma leitura presa num disco lento não pode perder o código
};

static DWORD WINAPI LookReader(void* p) {
    std::unique_ptr<LookJob> j((LookJob*)p);
    // O leitor de PDF do Windows quer uma thread solta (MTA) para ser esperado.
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    auto* result = new LookContent;
    try {
        *result = LookLoad(j->path, j->page, j->max);
    } catch (...) {
        result->path = j->path;
        result->name = PathFindFileNameW(j->path.c_str());
        result->problem = Tr(L"Não foi possível mostrar a prévia", L"The preview could not be shown");
    }
    if (SUCCEEDED(com))
        CoUninitialize();
    if (j->gen != g_lookGen || !PostMessageW(j->window, WM_LOOK_DONE, j->gen, (LPARAM)result))
        delete result;
    const HMODULE module = j->module;
    j.reset();
    g_lookLoads--;
    if (module)
        FreeLibraryAndExitThread(module, 0);
    return 0;
}

static void LookRead(HWND h, const std::wstring& path, UINT page, SIZE max) {
    auto* j = new LookJob{h, path, page, max, ++g_lookGen, nullptr};
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (PCWSTR)&LookReader, &j->module);
    g_lookLoads++;
    if (HANDLE t = CreateThread(nullptr, 0, LookReader, j, 0, nullptr)) {
        CloseHandle(t);
    } else {
        g_lookLoads--;
        if (j->module)
            FreeLibrary(j->module);
        delete j;
    }
}

static void LookHide(HWND h, LookWindow& v) {
    g_lookGen++;  // o que estiver sendo lido não interessa mais
    g_lookShown = false;
    KillTimer(h, 1);
    ShowWindow(h, SW_HIDE);
    v.c = {};
    v.path.clear();
}

static LRESULT CALLBACK LookProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    auto* v = (LookWindow*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!v)
        return DefWindowProcW(h, m, w, l);
    switch (m) {
        case WM_LOOK_OPEN: {
            std::unique_ptr<LookRequest> r((LookRequest*)l);
            v->owner = r->owner;
            v->path = r->path;
            v->scale = GetDpiForWindow(v->owner) / 96.f;
            MONITORINFO mi{sizeof mi};
            GetMonitorInfoW(MonitorFromWindow(v->owner, MONITOR_DEFAULTTONEAREST), &mi);
            v->work = mi.rcWork;
            v->top = 0;
            const BOOL dark = AppsDark();
            DwmSetWindowAttribute(h, kDarkMode, &dark, sizeof dark);
            LookRead(h, v->path, 0, LookRoom(v->work, v->scale, LookKindOf(v->path)));
            SetTimer(h, 1, kLookWait, nullptr);
            return 0;
        }
        case WM_LOOK_DONE: {
            std::unique_ptr<LookContent> c((LookContent*)l);
            if ((unsigned)w != g_lookGen)
                return 0;
            KillTimer(h, 1);
            v->c = std::move(*c);
            v->waiting = false;
            LookPlace(h, *v);
            return 0;
        }
        case WM_TIMER:  // a leitura demora: a janela avisa que está carregando
            KillTimer(h, 1);
            v->c = {};
            v->c.name = PathFindFileNameW(v->path.c_str());
            v->waiting = true;
            LookPlace(h, *v);
            return 0;
        case WM_LOOK_CLOSE:
            LookHide(h, *v);
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT r;
            GetClientRect(h, &r);
            Present(dc, r.right, r.bottom, v->scale, [&](Canvas& c) { LookPaint(c, *v, r.right / v->scale, r.bottom / v->scale); });
            EndPaint(h, &ps);
            return 0;
        }
        case WM_MOUSEMOVE:
        case WM_MOUSELEAVE: {
            const bool hot = m == WM_MOUSEMOVE && GET_X_LPARAM(l) < 34 * v->scale && GET_Y_LPARAM(l) < kLookHead * v->scale;
            if (m == WM_MOUSEMOVE) {
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
            }
            if (hot != v->hot) {
                v->hot = hot;
                LookRepaint(h);
            }
            return 0;
        }
        case WM_LBUTTONUP:
            if (GET_X_LPARAM(l) < 34 * v->scale && GET_Y_LPARAM(l) < kLookHead * v->scale)
                LookHide(h, *v);
            return 0;
        case WM_MOUSEWHEEL: {  // o texto rola; o PDF passa as páginas
            const int d = GET_WHEEL_DELTA_WPARAM(w) > 0 ? -1 : 1;
            if (v->c.kind == LookKind::Text && v->c.problem.empty()) {
                RECT r;
                GetClientRect(h, &r);
                const int shown = (int)((r.bottom / v->scale - kLookHead - kLookEdge) / kLookLine);
                v->top = std::clamp(v->top + d * 3, 0, std::max(0, (int)v->c.lines.size() - shown));
                LookRepaint(h);
            } else if (v->c.pages > 1) {
                const int to = std::clamp((int)v->c.page + d, 0, (int)v->c.pages - 1);
                if (to != (int)v->c.page) {
                    v->c.page = to;  // o número já muda; a página chega em seguida
                    LookRead(h, v->path, to, LookRoom(v->work, v->scale, LookKind::Pdf));
                }
            }
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI LookThread(void* ready) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ComThread com;
    LookWindow state;
    WNDCLASSW wc{};
    wc.lpfnWndProc = LookProc;
    wc.hInstance = g_inst;
    wc.lpszClassName = kLookClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    HWND h = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kLookClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, g_inst, nullptr);
    if (h) {
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)&state);
        const int round = 2;  // DWMWCP_ROUND
        DwmSetWindowAttribute(h, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
    }
    g_look = h;
    SetEvent(ready);
    MSG m;
    while (h && GetMessageW(&m, nullptr, 0, 0) > 0)
        DispatchMessageW(&m);
    g_look = nullptr;
    g_lookShown = false;
    if (h)
        DestroyWindow(h);
    UnregisterClassW(kLookClass, g_inst);
    return 0;
}

static HWND LookWindowHandle() {
    std::lock_guard l(g_lookLock);
    if (!g_lookThread) {
        HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_lookThread = CreateThread(nullptr, 0, LookThread, ready, 0, nullptr);
        if (g_lookThread)
            WaitForSingleObject(ready, 2000);
        CloseHandle(ready);
    }
    return g_look;
}

////////////////////////////////////////////////////////////////////////////////
// Na thread da janela do Explorador

// Em `thread_local`, só números: a DLL pode sair com a thread ainda viva.
thread_local ULONGLONG t_typed;  // a última letra digitada na lista
thread_local UINT_PTR t_lookTimer;

std::mutex g_lookStateLock;  // cada janela do Explorador pode ter a própria thread
HWND g_lookTop;              // a janela cuja prévia está aberta
HWND g_lookHost;             // a aba dela
std::wstring g_lookPath;

// A thread atual só acompanha a seleção enquanto a prévia for de uma janela dela.
static bool LookMine() {
    std::lock_guard l(g_lookStateLock);
    return g_lookTop && GetWindowThreadProcessId(g_lookTop, nullptr) == GetCurrentThreadId();
}

static void LookDropTimer() {
    if (t_lookTimer && !LookMine()) {
        KillTimer(nullptr, t_lookTimer);
        t_lookTimer = 0;
    }
}

static void LookStop() {
    {
        std::lock_guard l(g_lookStateLock);
        if (g_lookTop) {
            g_lookShown = false;
            if (HWND w = g_look)
                PostMessageW(w, WM_LOOK_CLOSE, 0, 0);
        }
        g_lookTop = g_lookHost = nullptr;
        g_lookPath.clear();
    }
    LookDropTimer();
}

static void LookShow(HWND top, HWND host, const std::wstring& path) {
    HWND w = LookWindowHandle();
    if (!w)
        return;
    {
        std::lock_guard l(g_lookStateLock);
        g_lookTop = top;
        g_lookHost = host;
        g_lookPath = path;
        g_lookShown = true;
    }
    auto* r = new LookRequest{path, top};
    if (!PostMessageW(w, WM_LOOK_OPEN, 0, (LPARAM)r))
        delete r;
}

// A prévia acompanha a seleção e some quando o Explorador deixa a frente.
static void LookFollow() {
    if (!LookMine()) {
        LookDropTimer();
        return;
    }
    HWND top, host;
    std::wstring shown;
    {
        std::lock_guard l(g_lookStateLock);
        top = g_lookTop;
        host = g_lookHost;
        shown = g_lookPath;
    }
    const bool gone = !g_lookShown || !IsWindowVisible(host) || IsIconic(top) || GetForegroundWindow() != top;
    const std::wstring path = gone ? std::wstring() : LookSelected(host);
    if (path.empty())
        LookStop();
    else if (path != shown)
        LookShow(top, host, path);
}

static void CALLBACK LookTimer(HWND, UINT, UINT_PTR, DWORD) {
    InCall in;
    if (!g_unloading)
        LookFollow();
}

// O laço do Explorador trata o Espaço antes das janelas.
static LRESULT CALLBACK LookKeys(int code, WPARAM w, LPARAM l) {
    InCall in;
    auto* m = (MSG*)l;
    if (code != HC_ACTION || w != PM_REMOVE || g_unloading || (m->message != WM_KEYDOWN && m->message != WM_CHAR))
        return CallNextHookEx(nullptr, code, w, l);
    const ULONGLONG now = GetTickCount64();
    const bool typing = t_typed && now - t_typed < kLookTyping;
    if (m->message == WM_CHAR) {  // a busca pelo nome: letras e, no meio delas, espaços
        if ((m->wParam != L' ' || typing) && IsFileList(m->hwnd))
            t_typed = now;
    } else if (m->wParam == VK_SPACE || m->wParam == VK_ESCAPE) {
        bool modified = false;
        for (int k : {VK_CONTROL, VK_SHIFT, VK_MENU, VK_LWIN, VK_RWIN})
            modified |= GetKeyState(k) < 0;
        const HWND top = GetAncestor(m->hwnd, GA_ROOT);
        bool shown;
        {
            std::lock_guard l(g_lookStateLock);
            shown = g_lookShown && g_lookTop == top;
        }
        LookAct act = LookKeyAct(m->wParam, IsFileList(m->hwnd), modified, (m->lParam >> 30) & 1, typing, shown);
        if (act == LookAct::Open) {
            const HWND host = LookHost(m->hwnd);
            const std::wstring path = LookSelected(host);
            if (path.empty() || LookKindOf(path) == LookKind::None) {
                act = LookAct::Pass;  // o Espaço continua fazendo o que fazia
            } else {
                LookStop();
                LookShow(top, host, path);
                if (!t_lookTimer)
                    t_lookTimer = SetTimer(nullptr, 0, kLookFollow, LookTimer);
            }
        } else if (act == LookAct::Close) {
            LookStop();
        }
        if (act != LookAct::Pass)
            m->message = WM_NULL;
    }
    return CallNextHookEx(nullptr, code, w, l);
}

// Um gancho por janela; se duas dividem a thread, o segundo já não vê a tecla que o primeiro tirou.
static void LookAttach(Frame& f) {
    if (!f.look)
        f.look = SetWindowsHookExW(WH_GETMESSAGE, LookKeys, nullptr, GetWindowThreadProcessId(f.hwnd, nullptr));
}

// Na thread da janela: o temporizador e o estado da prévia são dela.
static void LookDetach(Frame& f) {
    if (f.look)
        UnhookWindowsHookEx(f.look);
    f.look = nullptr;
    bool its;
    {
        std::lock_guard l(g_lookStateLock);
        its = g_lookTop == f.hwnd;
    }
    its ? LookStop() : LookDropTimer();
}

// Mantém o código na memória até o app fechar.
static void LookKeepModule() {
    HMODULE m;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (PCWSTR)&LookKeepModule, &m);
}

// Ao descarregar: a thread da janela termina antes de o código sair da memória.
static void LookShutdown() {
    {
        std::lock_guard g(g_lock);
        for (auto* f : g_frames)
            if (f->look) {  // uma janela travada não respondeu: o gancho sai daqui
                UnhookWindowsHookEx(f->look);
                f->look = nullptr;
                LookKeepModule();  // o temporizador dela pode ainda estar ligado
            }
    }
    std::lock_guard l(g_lookLock);
    if (!g_lookThread)
        return;
    PostThreadMessageW(GetThreadId(g_lookThread), WM_QUIT, 0, 0);
    if (WaitForSingleObject(g_lookThread, 3000) != WAIT_OBJECT_0)
        LookKeepModule();
    CloseHandle(g_lookThread);
    g_lookThread = nullptr;
}
