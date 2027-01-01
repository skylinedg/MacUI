# Testes do MacUI

Um comando testa o `macui.wh.cpp` inteiro sem instalá-lo e sem mexer no computador:

```
powershell -ExecutionPolicy Bypass -File tests\testar.ps1
```

Ele precisa do Windows 11 e do Windhawk instalado (usa o compilador que vem com ele), e
compila em 32 e 64 bits. O código de saída é 0 quando tudo passa e 1 quando algo falha.
Programas, imagens geradas e diferenças ficam em `%TEMP%\macui-testes`. O GitHub
roda só os casos.

| Parte | O que faz |
| --- | --- |
| `casos` | Confere busca, datas, calendário, opções, leituras da Central, avisos do Windows, relógio, aviso de versão nova e a ilha dinâmica (fila, janelas, mídia, barra, as regras dos avisos de Bluetooth, energia, USB, Wi-Fi, som e brilho e as notificações), chamando as funções do mod, em português e inglês; os casos `idioma_*` rodam também em espanhol |
| `imagens` | Desenha as telas em 1366x768 a 100% e 2560x1600 a 150%, claro e escuro, e compara com `referencia/`. Em espanhol, mais comprido, só as telas com mais texto (`MuitoTexto`, em `cenas.h`), no claro, em `referencia/es/`. As telas `contraste_*` são as de um tema de contraste do Windows (o sistema falso dá o estado e as cores; nenhum tema é ligado de verdade) |
| `uso` | Roda a interface de verdade em uma área de trabalho que não aparece: tecla Windows, atalhos, volume, ilha dinâmica, painéis, menus, mudança de resolução e de tema, vazamentos e a volta da barra de tarefas |

Para rodar só uma parte: `testar.ps1 -So casos` (ou `imagens`, `uso`). Com
`-Arquiteturas 32` roda só em 32 bits, que é como a interface roda de verdade.

## O código em partes

O Windhawk exige um arquivo só, então o `macui.wh.cpp` continua no repositório (é ele que o
instalador baixa e que os testes compilam), mas é gerado a partir das partes de `src/`:

```
powershell -ExecutionPolicy Bypass -File src\juntar.ps1
```

- Edite a parte, junte e teste. Não edite o `macui.wh.cpp`.
- A ordem é a do número no nome (`NNN_nome.cpp`); para uma parte nova, basta um número livre no
  lugar certo. Entre duas partes sai uma linha em branco. As partes não compilam sozinhas.
- `juntar.ps1 -Conferir` diz, sem mudar nada, se o arquivo corresponde às partes e onde está a
  primeira diferença. O `testar.ps1` e o `verificar.ps1` (no GitHub também) fazem essa
  conferência e falham se não corresponder, ou se houver em `src/` um arquivo que não é parte
  (como as cópias "Name clash" do disco sincronizado).
- `000` é o cabeçalho do Windhawk (metadados, leia-me e opções); `0xx`, o código comum; `1xx` a
  `6xx`, a interface (barra, Dock, painéis, ilha, Iniciar); `7xx` e `8xx`, o que roda dentro dos
  apps (painéis do Windows, janelas, menus e Explorador); `900`, a entrada do mod.

## Quando uma imagem muda

O relato diz a imagem, quantos pontos mudaram e a região. A pasta `diferencas*` traz a
imagem nova clareada, com os pontos diferentes em rosa. Diferenças mínimas de suavização
são toleradas.

- **Não era para mudar:** conserte o código.
- **Era para mudar:** abra as imagens geradas, confira uma a uma e rode
  `testar.ps1 -So imagens -Atualizar`. Só as que mudaram são regravadas.

## Acrescentar uma tela ou um caso

- Tela: um bloco em `Todas()`, em `cenas.h`. Monte o estado, chame `Fotografar` com um
  nome novo e, no fim, `FecharTudo()`.
- Caso: um `CASO(nome) { ... }` em `casos.h`, com `IGUAL` e `CONFERE`. Cada caso começa
  com o sistema falso zerado.
- Dados de exemplo (apps, ícones, arquivos, redes, clima): `apoio/ficticio.h`. O
  repositório é público: nada de nomes, apps, redes ou arquivos de verdade.

## Avisos da ilha sem hardware

As decisões ficam em `NoticeRules`, que recebe a hora em cada chamada: os casos simulam
conexões, trocas de carregador, repouso e atrasos sem esperar. As fontes (vigia do Bluetooth,
carga, Wi-Fi, saída de som e unidades) são chamadas por `g_calls` e, nos testes, respondem com o
que o caso preparar em `ambiente::C()`. Nenhum aparelho, rede ou unidade de verdade é lido.

As notificações também: a central é de mentira, com textos inventados, e a janela de aviso do
Windows é uma janela qualquer do teste. **Nenhum teste, prova ou imagem lê, escreve ou guarda
notificações de verdade.**

## Como funciona

`principal.cpp` inclui o próprio `macui.wh.cpp` depois de `apoio/falso.h`, que troca por
versões falsas o que dependeria do computador ou mexeria nele: relógio, idioma, tela,
registro, som, bateria, redes, arquivos recentes, teclado, energia, barra de tarefas. O
relógio é sempre quinta-feira, 24 de dezembro de 2026, 14:07. **Se o mod passar a usar uma
função nova do sistema que leia dados da pessoa ou mude algo, acrescente a falsa em
`falso.h`.**

As imagens saem de um compositor simples, em software (`apoio/compositor.h`), que lê a
árvore de visuais do mod: posição, escala, opacidade, cantos, cores, superfícies e
desfoque. O Direct3D roda pelo WARP, para o resultado ser igual em qualquer placa.

## O que estes testes não cobrem

- O que o Windows faz por fora: o desfoque e as sombras de verdade, o ritmo das
  animações e o desenho dos menus e janelas nativos dos outros apps.
- As partes que só existem injetadas (barra de título dos apps, painéis do ShellHost). Da
  ocultação do aviso do Windows, os casos `veu_*` cobrem a decisão, a leitura de uma árvore de
  mentira e a pergunta à interface; o XAML de verdade só se confere no computador.
- As vigias de verdade dos avisos: conectar um fone, ligar um pendrive, as teclas de brilho e o
  repouso de verdade só podem ser conferidos no computador.
- A leitura da central de notificações do Windows, a permissão dela e a janela de aviso de
  verdade: só no computador.
- O instalador (veja `verificar.ps1`) e a instalação de verdade.
- As referências dependem das fontes do Windows 11 (Segoe UI Variable e Segoe Fluent
  Icons).
