// Compara as imagens geradas com as de referência e diz quais mudaram.
#pragma once

namespace comparar {

inline std::vector<std::wstring> Pngs(const std::wstring& pasta) {
    std::vector<std::wstring> v;
    WIN32_FIND_DATAW f;
    HANDLE h = FindFirstFileW((pasta + L"\\*.png").c_str(), &f);
    if (h == INVALID_HANDLE_VALUE)
        return v;
    do
        v.push_back(f.cFileName);
    while (FindNextFileW(h, &f));
    FindClose(h);
    std::sort(v.begin(), v.end());
    return v;
}

inline int Rodar(const std::wstring& ref, const std::wstring& novas, const std::wstring& dif) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    auto nomesNovas = Pngs(novas), nomesRef = Pngs(ref);
    int falhas = 0, iguais = 0;
    for (auto& n : nomesNovas) {
        imagem::Imagem a, b, mapa;
        if (!imagem::Ler(novas + L"\\" + n, a)) {
            fprintf(stderr, "  não li        %ls\n", n.c_str());
            falhas++;
        } else if (!imagem::Ler(ref + L"\\" + n, b)) {
            fprintf(stderr, "  SEM REFERÊNCIA %ls\n", n.c_str());
            falhas++;
        } else if (auto d = imagem::Comparar(a, b, &mapa); d.mudou) {
            falhas++;
            if (a.w != b.w || a.h != b.h) {
                fprintf(stderr, "  MUDOU         %ls: tamanho %dx%d, a referência tem %dx%d\n", n.c_str(), a.w, a.h, b.w, b.h);
                continue;
            }
            CreateDirectoryW(dif.c_str(), nullptr);
            imagem::Gravar(mapa, dif + L"\\" + n);
            fprintf(stderr, "  MUDOU         %ls: %zu pontos muito diferentes, %zu diferentes, %zu com outro tom (maior desvio %d), em x %ld-%ld y %ld-%ld\n",
                    n.c_str(), d.fortes, d.medios, d.leves, d.maior, d.onde.left, d.onde.right, d.onde.top, d.onde.bottom);
        } else {
            iguais++;
        }
    }
    for (auto& n : nomesRef)
        if (!std::binary_search(nomesNovas.begin(), nomesNovas.end(), n)) {
            fprintf(stderr, "  NÃO GERADA    %ls\n", n.c_str());
            falhas++;
        }
    fprintf(stderr, "  %d iguais, %d com diferença\n", iguais, falhas);
    return falhas ? 1 : 0;
}

}  // namespace comparar
