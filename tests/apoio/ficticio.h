// Dados de demonstração: apps, ícones, aparelhos e arquivos inventados.
//
// Nada daqui vem do computador. Os ícones são formas simples geradas na hora; os de
// Explorador, Loja, Configurações, Terminal e Fotos são os desenhos do próprio MacUI.
#pragma once

namespace ficticio {

using namespace Ui;

// Um ícone colorido de 256 pixels. `forma`: 0 círculo, 1 quadrado, 2 losango, 3 anel,
// 4 barras. Com `cheio`, ocupa o bloco inteiro, como os ícones da Loja.
inline std::shared_ptr<IconImage> Icone(int forma, UINT32 a, UINT32 b, bool cheio = false, int lado = 256) {
    auto r = std::make_shared<IconImage>();
    r->w = r->h = lado;
    r->px.assign((size_t)lado * lado, 0);
    for (int y = 0; y < lado; y++)
        for (int x = 0; x < lado; x++) {
            float u = (x + .5f) / lado * 2 - 1, v = (y + .5f) / lado * 2 - 1, d;
            if (forma == 0)
                d = hypotf(u, v) - .92f;
            else if (forma == 1)
                d = std::max(fabsf(u), fabsf(v)) - .8f;
            else if (forma == 2)
                d = (fabsf(u) + fabsf(v) - .98f) * .7071f;
            else if (forma == 3)
                d = fabsf(hypotf(u, v) - .66f) - .25f;
            else
                d = std::max(fabsf(fmodf(u + 1.99f, .68f) - .26f) - .22f, std::max(fabsf(u), v > 0 ? v : -v - (u + 1) * .4f) - .88f);
            float cob = cheio ? 1 : std::clamp(.5f - d * lado / 2, 0.f, 1.f);
            float t = (v + 1) / 2;
            bool marca = cheio && hypotf(u, v) < .45f;
            UINT32 c = 0;
            for (int i = 0; i < 24; i += 8) {
                float k = marca ? 255 : ((a >> i & 255) * (1 - t) + (b >> i & 255) * t);
                c |= (UINT32)(k * cob + .5f) << i;
            }
            r->px[(size_t)y * lado + x] = c | (UINT32)(255 * cob + .5f) << 24;
        }
    r->box = {0, 0, lado, lado};
    r->fullBleed = cheio;
    return r;
}

struct Modelo {
    PCWSTR aumid, pt, en;
    int forma;
    UINT32 a, b;
    bool cheio;
};

inline const std::vector<Modelo>& Modelos() {
    static const std::vector<Modelo> m = {
        {L"Microsoft.Windows.Explorer", L"Explorador", L"File Explorer", 1, 0x5AA9F0, 0x2F6FD0},
        {L"Exemplo.Navegador", L"Navegador", L"Browser", 3, 0x2FB6F5, 0x2455D8},
        {L"Exemplo.Correio", L"Correio", L"Mail", 1, 0x41C7F4, 0x1667C9, true},
        {L"Exemplo.Musica", L"Música", L"Music", 0, 0xFF6B8A, 0xD6245C, true},
        {L"Exemplo.Notas", L"Notas", L"Notes", 1, 0xFFD45E, 0xF2A20C},
        {L"Exemplo.Planilhas", L"Planilhas", L"Spreadsheets", 4, 0x39C172, 0x14794A},
        {L"Exemplo.Texto", L"Editor de Texto", L"Text Editor", 1, 0x5B8DEF, 0x2B4FB8},
        {L"Microsoft.WindowsStore_8wekyb3d8bbwe!App", L"Loja", L"Store", 1, 0x3B82F6, 0x1D4ED8},
        {L"windows.immersivecontrolpanel_cw5n1h2txyewy!microsoft.windows.immersivecontrolpanel", L"Configurações", L"Settings", 3, 0x9CA3AF, 0x4B5563},
        {L"Microsoft.WindowsTerminal_8wekyb3d8bbwe!App", L"Terminal", L"Terminal", 1, 0x374151, 0x111827},
        {L"Microsoft.Windows.Photos_8wekyb3d8bbwe!App", L"Fotos", L"Photos", 2, 0xF59E0B, 0xDB2777},
        {L"Exemplo.Agenda", L"Agenda", L"Agenda", 1, 0xF87171, 0xB91C1C},
        {L"Exemplo.Calculadora", L"Calculadora", L"Calculator", 1, 0x6B7280, 0x1F2937},
        {L"Exemplo.Camera", L"Câmera", L"Camera", 0, 0x94A3B8, 0x334155},
        {L"Exemplo.Captura", L"Captura de Tela", L"Screen Capture", 3, 0x22D3EE, 0x0E7490},
        {L"Exemplo.Clima", L"Clima", L"Weather", 0, 0x7DD3FC, 0x0284C7},
        {L"Exemplo.Desenho", L"Desenho", L"Drawing", 2, 0xC084FC, 0x7E22CE},
        {L"Exemplo.Gravador", L"Gravador", L"Recorder", 0, 0xFB7185, 0xBE123C},
        {L"Exemplo.Mapas", L"Mapas", L"Maps", 2, 0x4ADE80, 0x15803D},
        {L"Exemplo.Mensagens", L"Mensagens", L"Messages", 0, 0x4ADE80, 0x16A34A},
        {L"Exemplo.Apresentacoes", L"Apresentações", L"Presentations", 4, 0xFB923C, 0xC2410C},
        {L"Exemplo.Relogio", L"Relógio", L"Clock", 3, 0x60A5FA, 0x1E3A8A},
        {L"Exemplo.Videos", L"Vídeos", L"Videos", 2, 0x818CF8, 0x3730A3},
        {L"Exemplo.Biblioteca", L"Gerenciador de Biblioteca de Fotos e Vídeos", L"Photo and Video Library Manager", 1, 0x2DD4BF, 0x0F766E},
        {L"Exemplo.Remover", L"Desinstalar Câmera Extra", L"Uninstall Extra Camera", 1, 0x9CA3AF, 0x6B7280},
    };
    return m;
}

// Os apps de demonstração, como a leitura dos instalados os devolveria.
inline AppDb Lista() {
    AppDb db;
    for (auto& m : Modelos()) {
        auto a = std::make_shared<App>();
        a->aumid = m.aumid;
        a->key = Lower(a->aumid);
        a->name = Tr(m.pt, m.en);
        a->parse = L"exemplo:" + a->key;
        a->icon = Icone(m.forma, m.a, m.b, m.cheio);
        a->small = Icone(m.forma, m.a, m.b, m.cheio, 128);
        db.byAumid[a->key] = a;
    }
    return db;
}

// Põe os apps de demonstração no lugar dos instalados.
inline void Apps() { Db = Lista(); }

inline AppPtr App_(PCWSTR aumid) { return FindAumid(aumid); }

// Os itens do Dock, no formato da opção dockExtraApps.
inline const char* kDock =
    "[start, explorer, Exemplo.Navegador, Exemplo.Correio, Exemplo.Musica, Exemplo.Notas, Exemplo.Planilhas, Exemplo.Texto, store, settings, terminal, photos]";

inline std::vector<AppPtr> Fixados() {
    std::vector<AppPtr> v;
    for (auto& m : Modelos())
        if (v.size() < 14)
            v.push_back(App_(m.aumid));
    return v;
}

inline std::vector<Recent> Recentes() {
    // O "há quanto tempo" sai do mesmo texto que o mod usa, para aparecer no idioma da tela.
    struct {
        PCWSTR pt, en, n, upt, uen;
        UINT32 cor;
    } f[] = {{L"Orçamento 2027.xlsx", L"Budget 2027.xlsx", L"5", L" min", L" min", 0x14794A},
             {L"Relatório final.docx", L"Final report.docx", L"2", L" h", L" h", 0x2B4FB8},
             {L"Apresentação.pptx", L"Presentation.pptx", nullptr, L"", L"", 0xC2410C},
             {L"Notas da reunião.txt", L"Meeting notes.txt", L"3", L" dias", L" days", 0x4B5563}};
    std::vector<Recent> v;
    for (auto& i : f)
        v.push_back({Tr(i.pt, i.en), std::wstring(L"C:\\Exemplo\\") + Tr(i.pt, i.en),
                     i.n ? FillIn(Tr(L"Há {0}{1}", L"{0}{1} ago"), i.n, Tr(i.upt, i.uen)) : std::wstring(Tr(L"Ontem", L"Yesterday")),
                     Icone(1, i.cor, i.cor, false, 64), L""});
    return v;
}

inline std::vector<Hit> Arquivos() {
    return {{nullptr, Tr(L"Calendário de entregas.xlsx", L"Delivery calendar.xlsx"), Tr(L"Arquivo", L"File"), L"C:\\Exemplo\\a", nullptr, Icone(1, 0x14794A, 0x14794A, false, 64)},
            {nullptr, Tr(L"Cardápio", L"Menu cards"), Tr(L"Pasta", L"Folder"), L"C:\\Exemplo\\b", nullptr, Icone(1, 0x5AA9F0, 0x2F6FD0, false, 64)}};
}

// Estado do sistema mostrado na Central.
inline SysState Sistema() {
    SysState y;
    y.wifi = y.wifiOn = true;
    y.ssid = L"Casa";
    y.nets = {{L"Casa", L"Casa", 4, true, true},
              {Tr(L"Escritório", L"Office"), Tr(L"Escritório", L"Office"), 3, true, false},
              {Tr(L"Visitantes", L"Guests"), L"", 3, false, false},
              {Tr(L"Vizinho 5G", L"Neighbor 5G"), L"", 2, true, false, AUTH_WPA2},
              {Tr(L"Cafeteria", L"Coffee Shop"), L"", 1, true, false}};
    y.bt = y.btOn = true;
    y.devices = {{Tr(L"Fones de Ouvido", L"Headphones"), true, 82, DeviceGlyph(false, 4, 6, L"")},
                 {L"Mouse", true, 45, DeviceGlyph(true, 15, 2, L"")},
                 {Tr(L"Teclado sem Fio com um Nome Bem Longo", L"Wireless Keyboard with a Very Long Name"), true, 12, DeviceGlyph(true, 15, 1, L"")},
                 {Tr(L"Controle", L"Controller"), true, 100, DeviceGlyph(true, 15, 4, L"")},
                 {Tr(L"Caixa de Som", L"Speaker"), true, -1, DeviceGlyph(false, 4, 5, L"")},
                 {Tr(L"Celular", L"Phone"), false, -1, DeviceGlyph(false, 2, 3, L"")},
                 {Tr(L"Relógio", L"Watch"), false, -1, DeviceGlyph(true, 3, 0, L"")},
                 {Tr(L"Caneta", L"Pen"), false, -1, DeviceGlyph(true, 15, 7, L"")}};
    y.quietOk = true;
    y.bright = 72;
    y.outs = {{L"1", Tr(L"Alto-falantes", L"Speakers"), true}, {L"2", Tr(L"Fones de Ouvido", L"Headphones"), false}, {L"3", L"Monitor", false}};
    // Dois apps de demonstração, um programa que não está na lista, mudo, e os sons do sistema.
    y.apps = {{L"Exemplo.Navegador", L"", .55f, false},
              {L"Exemplo.Musica", L"", .8f, false},
              {L"", Tr(L"C:\\Exemplo\\Jogo.exe", L"C:\\Exemplo\\Game.exe"), 1, true},
              {L"", L"", .4f, false}};
    y.media = y.playing = y.session = true;
    y.title = Tr(L"Canção de Exemplo", L"Example Song");
    y.artist = Tr(L"Banda Fictícia", L"Fictional Band");
    y.art = Icone(3, 0xF59E0B, 0x7C3AED, true, 128);
    return y;
}

// Uma semana inventada, a partir da quinta-feira do relógio dos testes (24/12/2026).
inline void Clima() {
    struct {
        int code;
        double max, min;
    } d[] = {{2, 30, 21}, {61, 27, 20}, {95, 25, 19}, {3, 26, 18}, {0, 31, 20}, {45, 24, 17}, {80, 23, 16}};
    Weather w{true, true, 27, 2, Tr(L"Cidade", L"City")};
    for (int i = 0; i < 7; i++)
        w.days.push_back({{2026, 12, (WORD)((4 + i) % 7), (WORD)(24 + i), 12}, d[i].code, d[i].max, d[i].min});
    std::lock_guard l(g_weatherLock);
    g_weather = std::move(w);
}

// Uma paisagem desenhada, para os testes da prévia: sempre os mesmos pixels.
inline imagem::Imagem Paisagem(int w, int h) {
    imagem::Imagem im(w, h);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const float u = (float)x / w, v = (float)y / h;
            const float sol = std::hypot((u - .72f) * w / h, v - .3f);
            const float morro1 = .68f - .16f * std::sin(u * 5.2f + .4f), morro2 = .82f - .10f * std::sin(u * 7.9f + 2.1f);
            float r = 120 + 110 * v, g = 170 + 60 * v, b = 235;
            if (sol < .11f)
                r = 255, g = 222, b = 130;
            if (v > morro1)
                r = 88, g = 150, b = 118;
            if (v > morro2)
                r = 52, g = 104, b = 96;
            BYTE* p = im.em(x, y);
            p[0] = (BYTE)std::min(255.f, b), p[1] = (BYTE)std::min(255.f, g), p[2] = (BYTE)std::min(255.f, r), p[3] = 255;
        }
    return im;
}

// Um PDF mínimo, com uma página A4 por texto (só ASCII).
inline std::string Pdf(const std::vector<std::string>& paginas) {
    std::string s = "%PDF-1.4\n";
    std::vector<size_t> onde;
    auto objeto = [&](const std::string& corpo) {
        onde.push_back(s.size());
        s += std::to_string(onde.size()) + " 0 obj\n" + corpo + "\nendobj\n";
    };
    const size_t n = paginas.size();
    std::string filhos;
    for (size_t i = 0; i < n; i++)
        filhos += std::to_string(4 + i * 2) + " 0 R ";
    objeto("<< /Type /Catalog /Pages 2 0 R >>");
    objeto("<< /Type /Pages /Count " + std::to_string(n) + " /Kids [ " + filhos + "] >>");
    objeto("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>");
    for (size_t i = 0; i < n; i++) {
        std::string c = "BT /F1 30 Tf 60 760 Td (" + paginas[i] + ") Tj ET\n";
        for (int l = 0; l < 14; l++)  // linhas que fazem as vezes de parágrafos
            c += "0.82 g 60 " + std::to_string(700 - l * 30) + " " + std::to_string(470 - (l * 97 + (int)i * 41) % 160) + " 9 re f\n";
        objeto("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] /Resources << /Font << /F1 3 0 R >> >> /Contents " + std::to_string(5 + i * 2) + " 0 R >>");
        objeto("<< /Length " + std::to_string(c.size()) + " >>\nstream\n" + c + "endstream");
    }
    const size_t xref = s.size();
    s += "xref\n0 " + std::to_string(onde.size() + 1) + "\n0000000000 65535 f \n";
    for (size_t p : onde) {
        char linha[32];
        snprintf(linha, sizeof linha, "%010zu 00000 n \n", p);
        s += linha;
    }
    s += "trailer\n<< /Size " + std::to_string(onde.size() + 1) + " /Root 1 0 R >>\nstartxref\n" + std::to_string(xref) + "\n%%EOF\n";
    return s;
}

}  // namespace ficticio
