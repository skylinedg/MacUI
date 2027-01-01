# Backlog do MacUI

Levantado em 24/12/2026 sobre a versão 2.4.3 (commit `ecb05d0`), com leitura do `macui.wh.cpp`, do `install.ps1` e medições no mod em execução. Os números de linha são dessa versão: do `install.ps1` em D-11, D-12 e Q-1, e do `macui.wh.cpp` nos demais.

**Feito na 2.4.4 (etapa 1):** C-1, C-2, C-3, D-11, Q-1 e Q-2. Eles saíram do quadrante, e as fichas abaixo contam o que mudou.

**Feito na etapa 2 (sem versão nova):** Q-3, e as três provas que I-1 e I-3 pediam. As respostas estão nas duas fichas.

**Feito na 2.5:** D-3, D-4, F-19 e D-12, reunidos na etapa 3 do plano de ação. Eles saíram do quadrante, e as fichas abaixo contam o que mudou.

**Feito na 2.8:** I-3, a etapa 6 do plano de ação: notificações na ilha, desligadas até a pessoa aceitar, e a ocultação do aviso do Windows como opção experimental, também desligada. Falta o que só o computador prova (veja a ficha).

**Feito na 2.9 (etapa 7, fluidez, e o lote "Consumo"):** D-1, D-2, D-5, D-8 e D-10. D-6, D-7 e D-9 foram medidos e não valem o que custariam; os números estão nas fichas. Falta conferir em uma tela de verdade o que só ela mostra.

**Feito na 2.10 (etapa 8a, uso diário):** F-8, F-9, F-10 e F-11. Falta o que só o computador prova (veja as fichas, depois da tabela de funcionalidades).

**Feito na 2.11 (etapa 8b, Dock):** F-1, F-2, F-3 e F-5. Eles saíram do quadrante. Falta o que só a tela de verdade prova (veja as fichas, depois da tabela de funcionalidades).

**Feito na 3.0 (etapa 9, estrutura):** Q-4, F-6 e F-14. Eles saíram do quadrante. Falta o que só o computador prova (veja as fichas).

**Feito na 3.1 (lote "Painéis"):** F-13, F-15, F-16 e F-18. Eles saíram do quadrante. Falta o que só o computador prova (veja as fichas).

**Feito na 3.2 (lote "Alcance"):** F-17 (espanhol) e C-5 (alto contraste), que saíram do quadrante, e o estudo de Q-6, sem nada enviado. Q-5 continua pendente: não há aparelho ARM64. Falta o que só o computador prova (veja as fichas). Com isso o plano de ação acabou.

**Feito na 3.3**, quatro pedidos de 01/01/2027, na frente do resto: C-6, I-5, F-21 e C-7 (fichas logo abaixo). Falta o que só o computador prova.

## Pedidos de 01/01/2027 (3.3)

| Item | P | E | O que é | Issue |
| --- | --- | --- | --- | --- |
| C-6 Apps que não abrem | 5 | 2 | Iniciar, busca e Dock mostram "O caminho especificado não existe" para apps de 64 bits, como o Office | [#17](https://github.com/skylinedg/MacUI/issues/17) |
| I-5 Clique na ilha | 5 | 3 | Clicar na ilha leva ao app, ou à aba, que está tocando, com animação | [#18](https://github.com/skylinedg/MacUI/issues/18) |
| F-21 Lado dos botões | 4 | 3 | Escolher o lado dos botões de janela, igual em todos os apps | [#19](https://github.com/skylinedg/MacUI/issues/19) |
| C-7 Prévia do Dock | 5 | 2 | A prévia das janelas (F-1) não funciona | [#20](https://github.com/skylinedg/MacUI/issues/20) |

### C-6. Apps que não abrem (feito na 3.3)

A interface é um processo de 32 bits, e os atalhos de apps de 64 bits apontam para `C:\Program Files`, que um processo de 32 bits resolve como `C:\Program Files (x86)`. Agora, em 32 bits, quem abre é o Explorador (`IShellDispatch2::ShellExecute`), que é de 64 bits e não herda a elevação da interface; sem ele, vale o caminho de antes.

**Conferido no Windows de verdade:** com um atalho sintético para um programa de 64 bits, o modo antigo falha com o erro 3 e o novo abre; um app do menu Iniciar em `Program Files` também abriu.

**Falta conferir no computador:**
- [ ] Os apps do Office pelo Iniciar, pela busca e pelo Dock, com o mod instalado.

### I-5. Clique na ilha (feito na 3.3)

Um clique na ilha, ou na capa e no nome no cartão, leva ao app que está tocando; o cartão continua abrindo com o mouse parado. A janela é escolhida pela identidade do app, pelo executável e pelo título; em um navegador, a aba é selecionada pela árvore de acessibilidade, que não inclui o conteúdo das páginas. Uma placa cresce da ilha até a janela; com a redução de movimento ou em tela cheia, a janela só vem para a frente. Nenhum app novo é aberto, salvo o que só está na bandeja, chamado como pelo Iniciar para mostrar a janela que já tem.

**Conferido no Windows de verdade:** no Chrome aberto, a aba aparece na árvore de acessibilidade e aceita a seleção. A janela tinha uma aba só, então a troca entre abas não foi provada.

**Falta conferir no computador:**
- [ ] A animação em uma tela de verdade, em 100% e 150% e com dois monitores.
- [ ] A troca de aba no Chrome, no Edge e no Firefox, com o aviso de áudio em cada idioma.
- [ ] Spotify minimizado e fechado na bandeja.

### F-21. Lado dos botões (feito na 3.3)

Opção `buttonsSide`. **Direita** é o padrão: fica igual em todos os apps, porque os que desenham a própria barra não têm como receber os botões à esquerda, onde há abas e menus. **Esquerda** vale nas janelas comuns, no Explorador, no *Sobre o Windows* e no **×** das prévias. À direita a ordem é a do Windows: minimizar, maximizar e fechar. Quem atualiza vê os botões das janelas comuns irem para a direita.

### C-7. Prévia do Dock (conferida na 3.3)

O mod instalado no computador do pedido era o 2.10, anterior às prévias (2.11), e estava desativado. Nada foi mudado no código da prévia, além do lado do **×**. Na 3.3 entraram o teste do caminho do mouse (parar no ícone, ir até a prévia e sair) e a conferência das miniaturas em uma tela de verdade, em 32 e 64 bits, que fecha o item em aberto da F-1.

**Falta conferir no computador:**
- [ ] Atualizar para a 3.3 e parar o mouse sobre um app aberto.

**Destaque: ilha dinâmica (I-1 a I-4).** É viável: os testes confirmaram que o processo da interface consegue ler notificações, dispositivos Bluetooth e mídia.

## Como ler

| Nota | Prioridade | Esforço |
| --- | --- | --- |
| 1 | Pode nunca ser feito | Poucas linhas, em um lugar só |
| 2 | Bom ter | Uma função ou área |
| 3 | Melhora visível para parte das pessoas | Várias partes do mod, com teste nos dois modos |
| 4 | Melhora clara no uso diário, ou erro | Componente novo |
| 5 | Pedido direto ou risco para quem instala | Muda a estrutura do mod |

Nos quadrantes, prioridade alta é 4 ou 5, e esforço alto também. As notas são uma avaliação, não uma medição.

Códigos: **I** ilha, **D** desempenho, **F** funcionalidade, **C** correção e acessibilidade, **Q** qualidade e distribuição.

## Quadrante de prioridade x esforço

| | Esforço baixo (1 a 3) | Esforço alto (4 a 5) |
| --- | --- | --- |
| **Prioridade alta (4 a 5)** | **Fazer primeiro**<br>I-2 Ilha: dispositivos, energia e rede | **Planejar**<br>I-1 Ilha: base, animações, mídia e volume<br>I-3 Ilha: notificações |
| **Prioridade baixa (1 a 3)** | **Encaixar quando der**<br>F-12 Indicador de brilho<br>Q-5 Testar em ARM64 | **Adiar ou repensar**<br>D-6 Explorador sem verificação periódica<br>D-7 Botões externos mais leves<br>D-9 Cache das pastas azuis<br>I-4 Ilha: atividades extras<br>F-4 Listas de atalhos no Dock<br>F-7 Menus reais do app na barra<br>F-20 Visão geral das janelas<br>C-4 Leitor de tela e teclado |

## Ordem sugerida

A ilha depende de duas peças que também melhoram o resto do mod: animação feita pelo compositor (D-1) e indicadores por eventos (D-3). Por isso elas vêm antes ou junto.

| Etapa | Itens | Por que nesta ordem |
| --- | --- | --- |
| 1. Base segura (feita) | Q-1, Q-2, C-1, C-2, C-3, D-11 | Um push no `main` já chega a quem instala. Vale proteger isso antes de mudanças grandes |
| 2. Ilha, primeira entrega (feita) | D-3 (feito na 2.5), I-1 (feito na 2.6), I-2 (feito na 2.7) | Já entrega mídia, volume, Bluetooth, bateria e rede com animação |
| 3. Ilha com notificações | I-3 (Q-3 já feito) | Parte com mais risco técnico, isolada das outras |
| 4. Fluidez (feita) | D-1, D-2 e D-5 (feitos na 2.9), D-4 (feito na 2.5) | Leva a técnica de animação da ilha ao Dock e aos painéis |
| 5. Uso diário (feita) | F-8 e F-9 (feitos na 2.10), F-19 (feito na 2.5), F-1 e F-2 (feitos na 2.11) | Ganhos visíveis em telas que já existem |
| 6. Estrutura e alcance (feita, menos Q-5) | Q-4, F-6 e F-14 (feitos na 3.0), F-17 e C-5 (feitos na 3.2), Q-6 (estudado) | F-6 muda a estrutura; convém fazer com os testes de Q-3 prontos |

## O que foi medido

Máquina de teste: Windows 11 compilação 26300, 20 processadores lógicos, tela de 2560x1600 a 240 Hz.

| Medida | Resultado | Conclusão |
| --- | --- | --- |
| CPU da interface parada | 47 ms em 60 s; em outra amostra, 188 ms em 30 s | O consumo em repouso já é baixo. O ganho está na fluidez e no tempo de resposta |
| Memória privada da interface | 31 MB, mais 24 MB de vídeo compartilhada | Adequado |
| Temporizador das animações | 15,6 ms por quadro, cerca de 64 por segundo | Longe dos 240 Hz da tela (D-1) |
| Leitura da lista de apps | 181 itens em 213 a 262 ms | Bloqueia a partida (D-2) |
| Leitura de 23 ícones | 1.019 ms na primeira vez, 63 a 114 ms com cache do Windows | Pesa logo após ligar o computador (D-2) |
| Processos com o mod carregado | Pelo menos 78 de 326 | Todo custo em `namespace Win` se multiplica |
| Tamanho da DLL | 2,4 MB (64 bits) e 2,2 MB (32 bits) | |
| DLLs antigas acumuladas | 18,6 MB só na pasta de 64 bits | D-12 (feito na 2.5) |

### Antes e depois da 2.5

Medido em 25/12/2026, sem instalar: a interface parada em uma área de trabalho isolada, 32 bits, janelas de 3 minutos, duas voltas alternadas de cada versão. Energia, rede, rádio e volume são consultados de verdade; o que mudaria algo é falso. Não é o mesmo modo das linhas acima, então só as duas colunas se comparam.

| Por minuto, parada | 2.4.4 | 2.5 |
| --- | --- | --- |
| Temporizadores que acordam a interface | 30 e 30 | 13 e 13 |
| Trocas de contexto da thread da interface | 217 e 230 | 70 e 71 |
| Trocas de contexto do processo | 351 e 405 | 204 e 251 |
| CPU do processo | 10 e 26 ms | 26 e 26 ms (o contador anda de 16 em 16 ms: sem diferença visível) |
| Ciclos do processo | 61 e 63 milhões | 46 e 53 milhões |
| Memória privada | 21,4 e 20,5 MB | 20,0 e 19,9 MB |
| Threads | 10 e 8 | 11 e 10 |

No teste de uso, que abre o Iniciar, a Central e os menus oito vezes, a memória depois da última volta variou, entre uma execução e outra, de 64 a 69 MB (32 bits) e de 70 a 79 MB (64 bits) na 2.4.4, e de 66 a 69 MB e de 70 a 79 MB na 2.5, sem crescer com as voltas. A interface passou a ter uns 7 objetos USER a mais, que surgem quando as threads de leitura entregam o resultado e também não crescem (provavelmente o contexto de entrada de cada thread).

### Antes e depois da 2.6

Medido em 31/12/2026, sem instalar, no mesmo modo da tabela acima, com duas diferenças: janelas de 60 segundos e a mídia sempre fictícia. Duas voltas alternadas, 32 bits. A 2.5 não mostra nada em nenhum dos cenários, e por isso a coluna dela junta as seis medidas.

| Por minuto | 2.5 | 2.6, ilha oculta | 2.6, compacta sem onda | 2.6, compacta com a onda |
| --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 a 18 | 13 e 13 | 13 e 18 | 13 e 13 |
| Trocas de contexto da thread da interface | 66 a 167 | 75 e 74 | 94 e 149 | 107 e 110 |
| CPU do processo | 0 a 47 ms | 63 e 63 ms | 0 e 109 ms | 16 e 31 ms |
| Ciclos do processo | 43 a 74 milhões | 102 e 49 milhões | 69 e 92 milhões | 67 e 78 milhões |
| Memória privada | 20,1 a 22,0 MB | 21,3 e 21,5 MB | 25,4 e 25,0 MB | 25,3 e 25,3 MB |

A ilha não acrescenta temporizador nem consulta periódica: a mídia chega por avisos do Windows. O contador de CPU anda de 16 em 16 ms, e o maior valor visto, 109 ms por minuto, é menos de 0,2% de um núcleo. Com a ilha à vista, o processo usa cerca de 4 MB a mais.

A onda é animada pelo compositor e não gasta CPU do MacUI, mas faz o Windows montar um quadro a cada atualização da tela enquanto a música toca. Medido no `dwm.exe` (31/12/2026, com o computador em uso, quatro voltas alternadas de 5 segundos): o CPU ficou igual com a onda parada ou em movimento (cerca de 184 ms por segundo nos dois, dominado pelo resto do computador), e a placa de vídeo passou de 0% para 7,7% de um motor. É um teto, porque inclui o trabalho da captura usada na medição. A onda para quando a música pausa, quando a ilha some (tela cheia, tela bloqueada) e com a tela apagada. Em degraus de 30 por segundo o uso seria de 5,8%, ganho pequeno para uma onda menos fluida, e por isso ficou contínua.

### Antes e depois da 2.7

Medido em 31/12/2026, sem instalar, como na tabela da 2.6, com as vigias novas de verdade (Bluetooth, Wi-Fi, rede e saída de som, só lendo). Duas voltas alternadas de 60 segundos, 32 bits. A 2.6 foi medida de novo na mesma rodada: os ciclos saíram bem acima dos da tabela anterior nas duas versões, por causa do computador, e só valem comparados entre si. A onda ficou parada nas duas.

| Por minuto | 2.6, ilha oculta | 2.7, ilha oculta | 2.6, ilha compacta | 2.7, ilha compacta |
| --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 | 13 | 13 | 13 |
| Trocas de contexto da thread da interface | 72 e 84 | 70 e 86 | 81 a 84 | 78 a 97 |
| CPU do processo | 47 e 47 ms | 16 e 156 ms | 47 a 109 ms | 47 a 94 ms |
| Ciclos do processo | 146 e 157 milhões | 112 e 147 milhões | 162 a 171 milhões | 166 a 187 milhões |
| Memória privada | 19,8 e 21,3 MB | 20,7 e 22,1 MB | 24,2 a 27,4 MB | 26,0 a 27,3 MB |
| Threads | 16 e 18 | 19 e 20 | 17 a 20 | 19 a 21 |

Os avisos não acrescentam temporizador nem consulta periódica (o temporizador deles só existe enquanto algo está para vencer). A memória sobe cerca de 1 MB e há de 2 a 4 threads a mais, do Windows, para a vigia do Bluetooth. O maior valor de CPU, 156 ms em um minuto, é menos de 0,3% de um núcleo e não se repetiu.

### Antes e depois da 2.8

Medido em 31/12/2026, sem instalar, como na tabela da 2.7. A central de notificações é sempre de mentira (nenhuma é lida); os ganchos de janela das notificações são os de verdade, numa área de trabalho isolada. Duas voltas alternadas de 60 segundos, 32 bits, com a onda parada. "Desligadas" é o padrão.

| Por minuto | 2.7, oculta | 2.8 desligadas, oculta | 2.8 ligadas, oculta | 2.7, compacta | 2.8 desligadas, compacta | 2.8 ligadas, compacta |
| --- | --- | --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 | 13 | 13 | 13 | 13 | 13 |
| Trocas de contexto da thread da interface | 73 e 85 | 89 e 90 | 76 e 77 | 67 e 74 | 84 e 85 | 94 e 76 |
| CPU do processo | 16 e 16 ms | 47 e 125 ms | 16 e 47 ms | 0 e 47 ms | 47 e 47 ms | 94 e 47 ms |
| Ciclos do processo | 61 e 132 milhões | 61 e 164 milhões | 59 e 146 milhões | 77 e 178 milhões | 105 e 192 milhões | 164 e 191 milhões |
| Memória privada | 22,4 e 22,4 MB | 22,3 e 21,2 MB | 21,9 e 21,2 MB | 25,8 e 26,3 MB | 26,6 e 26,8 MB | 26,4 e 27,3 MB |
| Threads | 19 e 20 | 21 e 19 | 19 e 20 | 20 e 21 | 18 e 18 | 20 e 21 |

As notificações não acrescentam temporizador nem consulta periódica: a releitura de 1 s só existe com a janela de aviso do Windows à vista. Os ciclos variaram mais entre as voltas, na própria 2.7, que entre as versões; o relógio de CPU anda em passos de 16 ms, e o maior valor, 125 ms em um minuto, é cerca de 0,2% de um núcleo e não se repetiu nas outras cinco medições da 2.8 com a ilha do mesmo jeito. As trocas de contexto ficaram na faixa das medidas da 2.6 e 2.7 (70 a 97). O que não foi medido: o custo do gancho das janelas numa área de trabalho em uso, onde há eventos.

### Antes e depois da 2.9

Medido em 31/12/2026, sem instalar, em áreas de trabalho isoladas, 32 bits. Os apps e os ícones são os de verdade (só leitura; só saem contagens e tempos). A tela estava apagada em parte das medições (o relógio do compositor não anda; ver D-1); os ritmos de animação foram medidos com ela acesa.

| Partida (187 apps, 21 no Dock, mediana de 3) | 2.8 | 2.9 |
| --- | --- | --- |
| Barra na tela | 205 ms | 22 ms |
| Dock pronto | 1,36 s | 214 ms |
| Todos os ícones do Dock | 1,36 s | 427 ms |
| Maior pausa da interface depois da barra | 1,16 s | 90 ms |
| Com 40 ms a mais por ícone: Dock pronto | 2,08 s | 221 ms |
| Com 40 ms a mais por ícone: maior pausa | 1,88 s | 91 ms |

Os tempos da 2.8 variam entre sessões com o cache de ícones do Windows: em outra, o Dock ficou pronto em 631 ms, contra 233 ms.

| Animações, em tela de 240 Hz | 2.8 | 2.9 |
| --- | --- | --- |
| Esconder e mostrar o Dock, intervalo entre quadros | 16,7 ms | 4,2 ms |
| Ampliação do Dock, quadros entregues | um a cada 16,7 ms | um a cada 4,5 ms (a largura do ícone anda de 2 em 2 px, e muda a cada 8,3 ms) |
| Rolagem do Iniciar, mediana e p95 | 16,7 e 25 a 33 ms | 4,2 e 4,2 a 8,3 ms |
| Doze passos de rolagem, CPU (com a captura ligada) | 650 a 1800 ms | 200 a 400 ms |
| Quadros novos em 3 s de repouso | 0 | 0 |

| Iniciar aberto | 2.8 | 2.9 |
| --- | --- | --- |
| Parado 10 s: desenhos e ciclos da thread da interface | 19 e 206 milhões | 0 e 44 milhões |
| Mouse passando por 200 posições: desenhos e ciclos | 33 e 330 milhões | 0 e 68 milhões |
| Redesenhar todos os apps (ao abrir e ao buscar) | 2,6 ms | 3,3 ms |
| Mudar a altura (sombra) | 1,36 ms | 1,34 ms |

O redesenho da lista ficou 0,7 ms mais caro porque a folha tem duas vezes a altura visível; em troca, rolar só redesenha a cada meia altura.

| Parada, por minuto (duas voltas) | 2.8, oculta | 2.9, oculta | 2.8, compacta | 2.9, compacta |
| --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 | 13 | 13 | 13 |
| Trocas de contexto da thread da interface | 84 e 92 | 92 e 107 | 92 e 96 | 100 e 104 |
| CPU do processo | 31 e 31 ms | 47 e 47 ms | 109 e 94 ms | 63 e 63 ms |
| Ciclos do processo | 146 e 154 milhões | 164 e 185 milhões | 188 e 181 milhões | 215 e 218 milhões |
| Memória privada | 52,9 e 51,5 MB | 44,9 e 47,8 MB | 50,9 e 51,0 MB | 45,4 e 45,0 MB |
| Threads | 25 e 23 | 22 e 22 | 22 e 24 | 22 e 24 |

Essa tabela tem 20 apps de verdade no Dock, e por isso a memória é maior que nas tabelas anteriores. Trocas de contexto e ciclos ficaram um pouco acima (até 15 trocas e 40 milhões por minuto, menos de 0,03% de um núcleo), sem temporizador nem mensagem periódica novos.

| Depois de abrir o Iniciar com todos os apps, rolar, buscar e fechar (64 bits, 4 voltas) | 2.8 | 2.9 |
| --- | --- | --- |
| Memória privada com o Iniciar fechado | 100 a 112 MB | 86 a 96 MB |
| Com ele aberto, da segunda volta em diante | 98 a 113 MB | 100 a 117 MB |
| Com ele aberto, pico na primeira rolagem | 103 a 121 MB | 174 a 196 MB |

A folha da rolagem custa memória do desenho: sem devolver, ela ficava em 155 a 210 MB mesmo com o Iniciar fechado. Por isso o mod devolve os caches do Direct2D e do driver quando o último painel some (19 ms na primeira vez, 2 a 5 ms depois). Medido com a tela apagada, o que pode segurar memória a mais; vale repetir com ela acesa.

### Antes e depois da 2.10

Medido em 01/01/2027, como na 2.9: sem instalar, em áreas de trabalho isoladas, 32 bits, duas voltas de 60 s alternando as versões, com 20 apps no Dock. A busca, a previsão e os calendários só trabalham quando são abertos.

| Parada, por minuto (duas voltas) | 2.9, oculta | 2.10, oculta | 2.9, compacta | 2.10, compacta |
| --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 | 13 | 13 | 13 |
| Trocas de contexto da thread da interface | 83 e 79 | 93 e 76 | 102 e 81 | 91 e 75 |
| CPU do processo | 16 e 31 ms | 78 e 16 ms | 16 e 0 ms | 0 e 0 ms |
| Ciclos do processo | 196 e 54 milhões | 178 e 52 milhões | 83 e 74 milhões | 72 e 73 milhões |
| Memória privada | 46,7 e 43,9 MB | 46,6 e 46,0 MB | 45,3 e 45,0 MB | 45,6 e 45,9 MB |
| Threads | 23 e 23 | 24 e 24 | 23 e 23 | 24 e 24 |

Nenhum temporizador nem consulta nova. O relógio de CPU anda em passos de 16 ms, e a diferença entre as voltas da mesma versão é maior que a diferença entre as versões. A thread a mais das duas voltas é da fila de trabalho do Windows: listando por módulo, o mod tem 9 nas duas versões, e numa terceira medição a ordem se inverteu (23 na 2.9, 22 na 2.10). A memória ficou até cerca de 1 MB maior em média.

### Antes e depois da 2.11

Medido em 01/01/2027, como na 2.10: sem instalar, em áreas de trabalho isoladas, 32 bits, duas voltas de 60 s alternando as versões, com 20 apps no Dock e as notificações ainda não aceitas. O computador estava em uso: voltas em que chegaram avisos de som do Windows (a medida usa o volume de verdade) foram descartadas e repetidas.

| Parada, por minuto (duas voltas) | 2.10, oculta | 2.11, oculta | 2.10, compacta | 2.11, compacta |
| --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 | 13 | 13 | 13 |
| Trocas de contexto da thread da interface | 72 e 208 | 96 e 74 | 139 e 103 | 113 e 126 |
| CPU do processo | 31 e 47 ms | 0 e 31 ms | 94 e 47 ms | 94 e 31 ms |
| Ciclos do processo | 55 e 158 milhões | 56 e 69 milhões | 184 e 152 milhões | 358 e 158 milhões |
| Memória privada | 44,4 e 45,7 MB | 45,3 e 46,6 MB | 47,0 e 47,0 MB | 46,2 e 45,3 MB |

Nenhum temporizador nem consulta nova com o Dock parado, e a diferença entre as voltas da mesma versão é maior que a diferença entre as versões. No teste de uso, que agora abre uma prévia e arrasta um ícone em cada uma das oito voltas, a memória privada vai de 67 a 70 MB entre a quarta e a oitava (na 2.10, sem esses passos, de 70 a 71 MB), sem objetos nem janelas sobrando.

Com as notificações aceitas há uma leitura a mais a cada 30 s, só da identidade dos apps. Não foi medida com a central de verdade; pela medida do I-3 (uns 13 ms por leitura), fica perto de 26 ms por minuto.

### Antes e depois da 3.0

Medido em 01/01/2027, como na 2.11: sem instalar, em áreas de trabalho isoladas, 32 bits, duas voltas de 60 s alternando as versões, com 20 apps no Dock e um monitor. Uma volta com a 2.11 em que chegou um aviso de som do Windows foi repetida, junto com a da 3.0.

| Parada, por minuto (duas voltas) | 2.11, oculta | 3.0, oculta | 2.11, compacta | 3.0, compacta |
| --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 | 13 | 13 | 13 |
| Trocas de contexto da thread da interface | 89 e 80 | 95 e 80 | 91 e 72 | 78 e 84 |
| CPU do processo | 94 e 94 ms | 94 e 47 ms | 47 e 31 ms | 63 e 47 ms |
| Ciclos do processo | 203 e 170 milhões | 211 e 198 milhões | 227 e 117 milhões | 196 e 117 milhões |
| Memória privada | 43,9 e 44,2 MB | 45,1 e 44,3 MB | 44,9 e 43,8 MB | 45,2 e 44,6 MB |

Nenhum temporizador nem consulta nova com um monitor só, e a diferença entre as voltas da mesma versão é maior que a diferença entre as versões; a memória ficou até cerca de 1 MB maior. Com mais de um monitor há uma barra a mais por tela, que não foi medida em telas de verdade. A prévia com o Espaço não pesa nada na interface: ela vive no processo do Explorador e só trabalha quando é aberta. No teste de uso, que agora liga e desliga uma segunda tela, a memória privada vai de 72 a 73 MB (32 bits) e fica em 75 MB (64 bits) entre a quarta e a oitava volta, sem objetos nem janelas sobrando.

### Antes e depois da 3.1

Medido em 01/01/2027, como na 3.0: sem instalar, em áreas de trabalho isoladas, 32 bits, duas voltas de 60 s alternando as versões, com 20 apps no Dock e um monitor.

| Parada, por minuto (duas voltas) | 3.0, oculta | 3.1, oculta | 3.0, compacta | 3.1, compacta |
| --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 | 13 | 13 | 13 |
| Trocas de contexto da thread da interface | 74 e 92 | 79 e 100 | 92 e 77 | 80 e 81 |
| CPU do processo | 31 e 47 ms | 16 e 31 ms | 16 e 47 ms | 47 e 78 ms |
| Ciclos do processo | 111 e 100 milhões | 93 e 99 milhões | 119 e 97 milhões | 115 e 107 milhões |
| Memória privada | 44,1 e 45,1 MB | 45,3 e 45,6 MB | 45,3 e 44,4 MB | 44,6 e 45,2 MB |
| Threads | 22 e 23 | 23 e 23 | 23 e 22 | 23 e 24 |

Nenhum temporizador nem consulta nova com as opções no padrão: os cantos só contam tempo com o mouse em um canto, a cor de destaque só é lida quando o Windows avisa de uma mudança, e o volume por app e a senha do Wi-Fi só trabalham com o painel aberto. A diferença de CPU fica dentro do passo de 16 ms do relógio, e os ciclos não aumentaram; a memória ficou em média 0,5 MB maior, e houve de zero a duas threads a mais entre as voltas (as da fila de trabalho do Windows variam assim). No teste de uso, que agora também abre o campo da senha do Wi-Fi em cada volta, a memória privada oscila de 72 a 77 MB (32 bits) e vai de 76 a 77 MB (64 bits) da quarta à oitava volta, sem crescer de volta para volta e sem objetos nem janelas sobrando. Sem esse passo, no mesmo dia, ficou entre 71 e 74 MB (32 bits).

### Antes e depois da 3.2

Medido em 01/01/2027, como na 3.1: sem instalar, em áreas de trabalho isoladas, 32 bits, duas voltas de 60 s alternando as versões, com 20 apps no Dock e um monitor, em português e sem tema de contraste.

| Parada, por minuto (duas voltas) | 3.1, oculta | 3.2, oculta | 3.1, compacta | 3.2, compacta |
| --- | --- | --- | --- | --- |
| Temporizadores que acordam a interface | 13 | 13 | 13 | 13 |
| Trocas de contexto da thread da interface | 88 e 89 | 96 e 86 | 78 e 169 | 90 e 85 |
| CPU do processo | 63 e 31 ms | 78 e 94 ms | 0 e 94 ms | 94 e 16 ms |
| Ciclos do processo | 108 e 92 milhões | 93 e 200 milhões | 81 e 203 milhões | 187 e 92 milhões |
| Memória privada | 46,7 e 43,9 MB | 44,8 e 44,2 MB | 45,8 e 46,4 MB | 44,9 e 45,4 MB |
| Threads | 24 e 23 | 25 e 22 | 25 e 23 | 22 e 25 |

Nenhum temporizador nem consulta nova: o contraste só é lido quando o Windows avisa de uma mudança (e a cada desenho da visualização rápida, quando ela está aberta). Os ciclos variam muito neste computador em uso, e nas duas versões há voltas perto de 100 e perto de 200 milhões; a memória ficou igual. Em espanhol, cada texto é procurado na tabela ao ser desenhado; isso não foi medido à parte.

No teste de uso, a memória privada vai de 67 a 69 MB (32 bits) e fica em 75 MB (64 bits) da quarta à oitava volta, sem objetos nem janelas sobrando.

### Teste de viabilidade da ilha

Um programa mínimo, sem pacote como o `windhawk.exe`, foi compilado em 32 e 64 bits. Ele contou as notificações, sem ler o conteúdo.

| Recurso | Resultado |
| --- | --- |
| Permissão para ler notificações | Permitida nesta máquina. Em outras pode estar negada |
| `GetNotificationsAsync` | Funciona: 53 ms em 32 bits, 20 ms em 64 bits |
| Evento `NotificationChanged` | **Falha** com `80070490`. É preciso outro gatilho (veja I-3) |
| Bluetooth pareado, com `DeviceWatcher` | Funciona |
| Eventos de mídia | Funcionam |

---

## Ilha dinâmica

Uma cápsula no centro da barra de menus que cresce, encolhe e muda de forma conforme o que acontece no computador.

### Comportamento

| Estado | Quando | Aparência |
| --- | --- | --- |
| Repouso | Nada acontecendo | Oculta, ou uma cápsula pequena, conforme a opção |
| Compacta | Atividade contínua, como música | Ícone à esquerda e informação à direita, na altura da barra |
| Aviso | Evento curto: fone conectado, carregador, notificação | Cresce para baixo, fica alguns segundos e volta |
| Expandida | Clique, ou mouse parado sobre ela | Cartão com controles |
| Dividida | Duas atividades ao mesmo tempo | Cápsula principal e um círculo ao lado (I-4) |

Prioridade entre eventos: ação do usuário (volume), alerta (bateria fraca), notificação, dispositivo e, por último, mídia. Um evento curto cobre o contínuo e depois devolve o lugar. Vários avisos seguidos entram em fila, e os do mesmo app se agrupam.

### Desenho técnico

- **Janelas:** duas, como no Dock (`CreateDock`, linha 3551): uma só de desenho, transparente a cliques, e outra do tamanho exato da cápsula para o mouse. Assim a área em volta não rouba cliques dos apps.
- **Animação:** a cápsula já pode nascer de `GlassWin` (linha 1058), cuja geometria arredondada é animável. Usar animações de mola do Windows.UI.Composition, que rodam no compositor e não dependem do temporizador de 15,6 ms. O conteúdo antigo some enquanto o novo aparece; o texto nunca estica.
- **Eventos:** uma fila única (`IslandEvent`, com tipo, prioridade, duração e conteúdo). Cada fonte só publica nela.
- **Espaço na barra:** `PaintBar` (linha 2565) posiciona os menus sem limite à direita. Com nome de app longo ou tela estreita eles alcançam o centro, então o nome precisa ser cortado ou os últimos menus recolhidos.
- **Opções:** ligar ou desligar a ilha, sempre visível ou só com atividade, e quais tipos de aviso mostrar.

### I-1. Base, animações, mídia e volume

**Prioridade 5, esforço 4.** Depende de: nada. Compartilha técnica com D-1.

- Janelas, estados, fila de eventos e transições.
- Mídia: capa, título, onda animada e controles ao expandir. Hoje a mídia só é lida com a Central aberta (`ReadMedia`, linha 4698); passa a usar os eventos do sistema.
- Volume: o indicador atual (`ShowOsd`, linha 5429) vai para a ilha quando ela estiver ligada. Com ela desligada, continua como está.

**Prova da animação (etapa 2): a mola do compositor serve, com um cuidado na interrupção.** Cápsula com `CompositionRoundedRectangleGeometry` e `SpringVector2NaturalMotionAnimation` em `Size` (amortecimento 0,8, período 60 ms), programa de 32 bits, janela pequena na tela de 240 Hz, três voltas. Os quadros foram lidos pela duplicação de tela, só uma linha de pontos dentro da própria janela.

| Pergunta | Medido |
| --- | --- |
| Acompanha a tela? | Intervalo mediano entre quadros de 4,16 a 4,18 ms (240 Hz); percentil 95 de até 4,5 ms, com uma exceção de 12,8 ms |
| Depende da thread da interface? | Só para começar. O comando é entregue quando a thread volta ao laço de mensagens; depois disso a mola seguiu por 500 ms com a thread travada. Sem voltar ao laço, nada se move |
| Aceita troca de destino sem salto? | A posição não salta. Mas a animação nova começa parada (de 12 px por quadro para 0), também quando se reaproveita o mesmo objeto |
| Dá para manter a velocidade? | Sim, informando `InitialVelocity`. A mola segue ω0 = 1/`Period` (não 2π/`Period`) e ζ = `DampingRatio`, e aparece na tela cerca de 13,5 ms depois do comando; o modelo erra 0,5 a 0,7 px em 106 quadros. Fica um quadro repetido na troca |

**Técnica escolhida:** molas do compositor. A interface guarda, de cada mola, o instante, a origem, o destino e a velocidade inicial, calcula a velocidade no momento da troca e a passa à animação nova. Nada demorado logo depois de `StartAnimation` na mesma thread. Vale também para D-1.

Limites da prova: mede o que o compositor do Windows montou, não o que o monitor exibiu; uma forma só, sem carga na máquina.

**Feito na 2.6.**

- **Decisões:** preta nos dois modos; oculta em repouso, com a opção `islandAlways` de deixar a cápsula à vista; ligada para quem atualiza, com a opção `island` para desligar. Com a barra de menus desligada não há ilha, e o indicador de volume é o de antes.
- **Espaço na barra:** o meio é reservado sempre no tamanho compacto, para a barra não mudar quando a música começa. Primeiro o nome do app é encurtado; depois os últimos menus vão para **»**; do lado direito, o relógio perde a data e saem os ícones cujas funções estão na Central.
- **Mídia:** `WatchMedia` assina os avisos da sessão atual. Música nunca ouvida não aparece; pausada, fica 30 segundos.

**Ritmo da ilha real, medido sem nada na tela** (31/12/2026): em uma área de trabalho isolada, `GraphicsCaptureItem.CreateFromVisual` entrega cada quadro que o compositor desenha do visual (precisa de `MinUpdateInterval`, senão para em 60 por segundo). Em todas as transições, intervalo mediano de 4,17 ms (240 Hz) e maior passo de 8 px a 150%. Trocando o destino no meio, a largura segue no mesmo sentido, desacelera e volta, sem salto, com um intervalo de 12 ms (dois quadros) na troca. O primeiro quadro aparece 20 a 36 ms depois do comando. Em uma das seis passagens para o aviso de volume houve um intervalo de 34 ms, que não se repetiu na segunda rodada. É o que o compositor montou, não o que o monitor exibiu.

Para as próximas etapas: um aviso novo entra com `g_island.Publish` seguido de `IslandUpdate(true)`; `IslandNews` é o ponto que recebe os avisos do sistema; o estado `Event` em `DrawIsland` e a largura em `IslandSize` hoje só desenham o volume, e precisam passar a escolher pelo grupo do evento. A fila já trata prioridade, interrupção, agrupamento e teto.

Não conferido: a troca de sessão entre dois apps de mídia de verdade (só com dados falsos), e a ilha instalada pelo Windhawk.

Pronto quando:
- [x] As transições acompanham a taxa da tela e podem ser interrompidas no meio sem salto. (Ritmo acima.)
- [x] Nenhuma sobreposição com os menus em 1366x768 a 100% e em 2560x1600 a 150%. (Caso `ilha_barra_sem_sobreposicao` e imagem `ilha_barra_nome_longo`.)
- [x] Some em tela cheia, junto com a barra. (Teste de uso, com as animações, e caso `ilha_tela_cheia_e_bloqueada`.)
- [x] Cliques fora da cápsula chegam ao app que está atrás. (Teste de uso, com `WindowFromPoint` ao redor da cápsula e do cartão.)
- [x] Conferida por imagem nos modos claro e escuro. (Imagens `ilha_*`.)
- [x] Parada, não aumenta de forma perceptível a CPU medida acima. (Tabela da 2.6.)

### I-2. Dispositivos, energia e rede

**Prioridade 5, esforço 3.** Depende de: I-1 e D-3.

- **Bluetooth:** ao conectar, nome, ícone e anel de bateria; ao desconectar, um aviso curto. Os ícones (`DeviceGlyph`, linha 4375), a bateria (`ReadBatteries`, linha 4415) e o anel (`BatteryRing`, linha 5220) já existem. Falta observar conexões com `DeviceWatcher`, no Bluetooth clássico e no de baixa energia, sem avisar duas vezes sobre o mesmo fone.
- **Energia:** carregador ligado ou desligado, e bateria em 20% e 10%.
- **USB:** unidade conectada, com ação para abrir. Ejetar fica para depois.
- **Rede:** Wi-Fi conectado ou perdido, e troca da saída de som.

**Feito na 2.7.**

- **Onde fica:** as decisões em `NoticeRules` (sem janelas nem relógio); as fontes em `g_calls` (vigia do Bluetooth, carga, Wi-Fi, saída de som, unidade); o desenho em `DrawNotice`.
- **Bluetooth:** um `DeviceWatcher` por lista, as duas unidas pelo `ContainerId`. A desconexão espera 4 s (reconectar antes disso não avisa nada); com o rádio desligado, nenhum aviso. A carga é perguntada em 0, 0,8, 2,3, 4,8 e 7,3 s, só enquanto o aviso existe.
- **Energia:** depois de um aviso, 8 s sem outro; se no fim o estado for diferente do anunciado, um só. 20% volta a valer acima de 25% (ou carregando acima de 20%), e 10% acima de 15% (ou carregando acima de 10%). Abaixo do limite já na partida, o ícone da barra basta; um limite cruzado durante o repouso ou com a tela apagada avisa passado o silêncio.
- **Wi-Fi:** o estado vem de `WlanEnumInterfaces` e o nome, do perfil de rede (`INetworkListManager`), sem pedir localização. Conectar avisa em 2 s; cair, em 6 s.
- **Saída de som:** espera 1,5 s (3 s quando há um fone no meio). Com o aviso do aparelho, o da saída não aparece.
- **USB:** removíveis com volume, e discos ligados por USB, SD ou FireWire. **Abrir** chama o `explorer.exe` com a pasta: nada da unidade é executado.
- **Silêncio:** 5 s na partida, 10 s ao acordar (Wi-Fi 20 s), tela apagada e, por 30 s depois de acordar, o que já estava conectado antes.
- **Tela cheia e bloqueada:** os avisos passageiros se perdem; o de bateria fraca aparece depois, se ainda fizer sentido. Com a Central aberta, sem avisos de Wi-Fi e de saída.
- **Sem ilha ou sem barra de menus:** nenhum aviso novo e nenhuma vigia; só o indicador de brilho, no indicador antigo.
- **Não Perturbe:** não esconde os avisos da ilha, que não são notificações do Windows.
- **Opções:** `islandBluetooth`, `islandPower` e `islandConnections` (ligadas) e `brightnessIndicator` (desligada).

**Conferido no sistema de verdade, só lendo** (31/12/2026, 32 e 64 bits): as listas da vigia ficam prontas em 140 a 200 ms e a lista inicial não gera avisos; parar a vigia leva de 31 a 47 ms e nenhum recado chega depois; Wi-Fi com nome em 15 ms; saída de som com nome, `ContainerId` e tipo; um leitor de cartão vazio não conta como unidade.

**Não conferido:** conexão e desconexão de um aparelho de verdade, a carga que chega depois, o repouso e o retorno, um pendrive de verdade, o carregador, e a ilha instalada pelo Windhawk.

Pronto quando (os três passam nos testes com fontes simuladas; só se marcam com um fone real):
- [ ] A bateria aparece mesmo se o dispositivo só a informar segundos depois da conexão. (Caso `ilha_aviso_bluetooth_com_bateria_atrasada`.)
- [ ] Acordar do repouso não dispara uma sequência de avisos. (Casos `avisos_silencio_na_partida_e_depois_do_repouso`, `avisos_wifi_depois_do_repouso` e `ilha_aviso_partida_e_repouso_em_silencio`.)
- [ ] Nada é anunciado na partida do mod: só mudanças. (Casos `avisos_bluetooth_lista_inicial_nao_e_conexao` e `ilha_aviso_partida_e_repouso_em_silencio`, e a prova no sistema.)

### I-3. Notificações

**Prioridade 5, esforço 4.** Depende de: I-1.

Mostra app, título e texto do aviso. O clique abre o app e um botão dispensa a notificação.

**Gatilho (provado na etapa 2).** Como `NotificationChanged` não funciona sem pacote, a interface escuta as janelas do `ShellExperienceHost` que mostram o aviso, sem injetar nada:
1. `EVENT_OBJECT_UNCLOAKED` na `Windows.UI.Core.CoreWindow` desse processo: o aviso apareceu. A interface já escuta esse evento (linha 7162). Identificar por processo e classe, não pelo título, que muda com o idioma.
2. Ler a lista com `GetNotificationsAsync` e mostrar o que for novo.
3. Enquanto a janela estiver visível, um aviso seguinte não gera esse evento, só `EVENT_OBJECT_LOCATIONCHANGE` (a altura muda). Escutar os dois, e reler a lista a cada 1 s, só com a janela visível, como garantia.

| O que foi testado | Medido |
| --- | --- |
| A lista já tem o aviso quando a janela aparece? | Sim: na lista de 13 a 45 ms depois do envio (consulta a cada 10 ms; cada leitura leva uns 13 ms); a janela aparece entre 73 e 105 ms |
| Aviso sozinho | `UNCLOAKED` nas três vezes; ao fechar, `CLOAKED` |
| Segundo aviso com o primeiro na tela | Sem `UNCLOAKED`; `LOCATIONCHANGE` com a altura passando de 200 para 368 px, aos 166 ms |
| Não Perturbe (ligado na máquina de teste) | O aviso comum entra na lista (29 ms) e a janela não aparece: o gatilho respeita o modo sem código. Um aviso do tipo alarme atravessa e é percebido |
| Mensagem de um processo AppContainer, como o `ShellExperienceHost` | `PostMessage`, `SendMessage` e `WM_COPYDATA` são barrados (erro 5). Passam se a janela que recebe liberar a mensagem com `ChangeWindowMessageFilterEx`. `NotifyWinEvent` chega sem liberar nada |

A DLL do mod dentro do `ShellExperienceHost` só é necessária para ocultar o aviso do Windows. Se ela precisar avisar a interface, `NotifyWinEvent` ou uma mensagem liberada servem.

**Identidade do app (provada na etapa 2).**

| Como o programa se registra | `AppInfo` | Nome e ícone |
| --- | --- | --- |
| Atalho no menu Iniciar com AppUserModelID (programa instalado comum) | Funciona | Nome do atalho. `GetLogo` volta vazio: o ícone vem de `shell:AppsFolder`, a lista que o mod já lê (`Db.byAumid`) |
| Só no Registro (`HKCU\Software\Classes\AppUserModelId`, com nome e ícone) | Erro `80004001`, também 3 s depois | Nenhum. Título e texto são lidos |
| Sem registro | Erro `80004001` | Nenhum. Título e texto são lidos |

**Técnica escolhida:** nome de `AppInfo` e ícone da lista de apps. Quando `AppInfo` falhar, mostrar título e texto com um ícone genérico, sem nome de app (nem o nome vem).

**Evitar aviso duplicado.** O Windows continuaria mostrando o dele no canto. O mod já alcança esse elemento (`ToastBackgroundBorder`, em `KindOf`, linha 7355) e poderia ocultá-lo. Só deve fazer isso com a ilha funcionando; senão a pessoa perderia avisos.

**Feito na 2.8 (etapa 6).**
- **Ligar:** opção `islandNotifications`: *Perguntar uma vez* (padrão: desligadas até aceitar o convite da ilha), *Ligadas* ou *Desligadas*. O convite só aparece com alguém diante do computador, sem Não Perturbe e sem tela cheia, uma única vez; a resposta fica nos valores do mod e a opção manda sobre ela.
- **Só o que é novo:** o que já existe ao ligar, ao acordar, ao desbloquear ou ao sair da tela cheia só é anotado. Com tela cheia, bloqueada, tela apagada ou Não Perturbe, nada é mostrado.
- **Cartão:** app, ícone, título e até duas linhas; várias juntas viram linhas (por app, com contagem) e "Mais N na central". Clique abre o app (sem identidade, abre a central); só o **×** chama `RemoveNotification`. Fica de 7 a 30 s conforme a acessibilidade do Windows, no máximo 60 s mesmo com o mouse em cima, e, depois de 20 s de notificações seguidas, dá a vez a um aviso de aparelho. Volume, brilho e bateria fraca continuam passando na frente.
- **Privacidade:** o conteúdo não vai para arquivo nem registro (nas falhas, só o código), é zerado na memória quando o aviso sai, e a camada desenhada é apagada. *Esconder o conteúdo* nem chega a pedir o texto.
- **Permissão negada:** a ilha explica uma vez, com um botão para os Ajustes, e os avisos do Windows ficam como estão.
- **Ocultar o aviso do Windows** (`islandHideWindowsToast`, experimental e desligada): a DLL no `ShellExperienceHost` acha a `FlexibleToastView` a partir do `ToastBackgroundBorder`, junta resumos (FNV-1a) dos textos e só a torna transparente enquanto a interface confirma por `WM_COPYDATA` (resposta em 150 ms, renovada a cada 500 ms) que a ilha mostra aquele aviso agora, ou que a pessoa acabou de agir nele. Nunca com botões com nome, campos ou progresso; itens dentro de uma lista (central) ficam de fora; versão diferente da DLL, interface fechada ou travada, leitura com falha ou painel aberto: o aviso aparece. Depois de reaparecer, não some de novo.

**Conferido no sistema de verdade, só lendo** (31/12/2026): permissão, contagem e tempo da leitura, o Não Perturbe e o gancho das janelas. Nenhum app, título ou texto foi lido. A etapa 2 já tinha mostrado que um processo em AppContainer acha a janela da interface e recebe a resposta, com a mensagem liberada.

**Ainda por verificar:**
- [ ] A leitura de verdade do app, do título e do texto, instalada pelo Windhawk, e o convite e o cartão na tela.
- [ ] A ocultação: a árvore de verdade do aviso (`FlexibleToastView` acima do `ToastBackgroundBorder`), se o aviso pisca antes de sumir, os cliques na área dele e os avisos empilhados. Nada foi injetado; a parte XAML só foi compilada.
- [ ] Com o mod injetado: o `ToastBackgroundBorder` surge a cada aviso, inclusive empilhados, e pode ser ocultado.
- [ ] Sem o Não Perturbe, com app em tela cheia, com a tela bloqueada e com mais de três avisos seguidos.
- [ ] Nome e ícone de apps da Store e dos avisos do próprio Windows (a prova só leu avisos de teste).
- [ ] Balão da área de notificação (programas antigos): não entrou na lista na prova, feita com o Não Perturbe ligado.
- [ ] Com Não Perturbe, um app registrado só no Registro não exibiu nem o alarme. Causa não isolada.
- [ ] O que acontece quando a permissão está negada ou ainda não foi decidida (o pedido é feito fora da thread da interface; se o Windows recusar, vale como negada).
- [ ] Quanto custa o gancho de janelas (`CLOAKED`/`UNCLOAKED`) no uso de verdade: a medição é numa área de trabalho isolada.

**Limites conhecidos:** a interface de leitura não aciona os botões do aviso nem a resposta rápida. Para isso, a pessoa abre a central do Windows.

Pronto quando (os dois primeiros passam com uma central de mentira; só se marcam no computador):
- [ ] Nenhuma notificação se perde: se a ilha falhar, o aviso do Windows aparece. (Casos `notas_*` e `veu_*`; sem a opção experimental, o aviso do Windows nunca é tocado.)
- [ ] Há opção para esconder o conteúdo e mostrar só o app. (Caso `notas_conteudo_escondido` e as imagens `ilha_*escondid*`.)
- [x] A seção de privacidade do README explica que as notificações são lidas e não saem do computador.

### I-4. Atividades extras

**Prioridade 3, esforço 4.** Depende de: I-1 a I-3.

Duas atividades ao mesmo tempo, temporizador, aviso de microfone ou câmera em uso, Caps Lock e arrastar arquivos até a ilha para compartilhar. Melhor escolher depois de usar as três primeiras.

---

## Desempenho

### D-1. Animações na taxa da tela (feito na 2.9)

Ocultar e mostrar o Dock é uma animação do compositor. A interface conhece a curva e só atualiza a área que recebe o mouse na metade do caminho e no fim; voltar no meio parte de onde o Dock está. A ampliação é calculada a cada quadro do compositor (`DCompositionWaitForCompositorClock`; no Windows 10, `DwmFlush`), e só enquanto algo se anima. No Iniciar, a lista é desenhada uma vez em uma folha maior que o recorte, e a rolagem só a move; ela é redesenhada a cada meia altura rolada. Com a tela apagada o relógio falha e o `DwmFlush` leva quase 600 ms: nesse caso o intervalo é curto, para a animação não ficar em câmera lenta.

**Falta conferir em tela:** só foi medido a 240 Hz. A 60 e 144 Hz, e em um computador com uma tela de cada frequência, ninguém mediu.

### D-2. Partida mais rápida (feito na 2.9)

A barra é criada primeiro, e a lista de apps é lida em outra thread; o Dock entra quando ela chega (ou em 10 s, sem ela). Os ícones do Dock vêm pela fila do Iniciar, em até duas threads, com um bloco neutro até chegarem; um ícone que falha ou nunca chega deixa o bloco no lugar, sem travar nem entortar o Dock.

### D-3. Indicadores por eventos (feito na 2.5)

Volume e mudo (inclusive a troca da saída padrão), carregador e carga, rede e rádio Bluetooth chegam por aviso do Windows. O relógio tem um temporizador próprio, alinhado à virada do minuto, e é acertado depois do repouso, de a tela voltar e de uma mudança de hora, fuso ou formato.

Tudo passa por uma função, `Publish`, com o que mudou (`NEWS_VOLUME`, `NEWS_POWER` e os outros). É nela que a ilha vai entrar. Conexão e desconexão de aparelhos Bluetooth não são avisadas ainda: ficam com a I-2.

O temporizador de 2 s virou uma verificação de garantia a cada 5 s. Ela esconde a barra de tarefas que reaparecer, recupera uma troca de janela perdida, cuida da Lixeira (a cada 15 s, contra 16 antes) e do modo por horário, e a cada 30 s relê os indicadores. O preço: se um aviso se perder, o conserto pode levar 5 s em vez de 2 (30 s para volume, energia, rede e Bluetooth).

### D-4. A Central lê só o que mostra (feito na 2.5)

Cada página declara o que lê; calendário e bateria não consultam rádios, som nem mídia. Cada assunto tem a sua fila e publica ao ficar pronto, e os comandos de mídia têm uma fila separada. Uma leitura pedida antes de uma mudança da pessoa é descartada. Ao desativar o mod, as threads são esperadas e as chamadas assíncronas desistem. Com um Bluetooth falso que demora 8 s, os casos passam com o Wi-Fi respondendo em menos de 1 s e a pausa da música em menos de 0,5 s.

### D-5. Redesenhar menos (feito na 2.9)

No Iniciar, o cursor de busca e o realce sob o mouse são camadas pequenas: piscar, ou passar o mouse por apps, resultados, recentes e botões do rodapé, não o redesenha (o botão que alterna entre fixados e todos os apps ainda redesenha). A Central, a central de notificações e os menus continuam redesenhando quando o item sob o mouse muda (0,8 ms na Central). A sombra é uma imagem em nove partes, como a do Dock, e mudar a altura só a estica.

### D-6. Explorador sem verificação periódica (medido na 2.9, não feito)

Cada janela confere posição e conteúdo a cada 350 ms em primeiro plano e a cada 1,5 s em segundo. Ler uma janela custa cerca de 0,007 ms (visão de pasta de verdade, com 300 arquivos, em área isolada), e redesenhar a barra lateral, 1,6 ms por item sob o mouse. Trocar a verificação por avisos de navegação e seleção exigiria ganchos dentro do Explorador, que os testes não conseguem exercitar, para economizar milésimos de porcento de um núcleo.

### D-7. Botões externos mais leves (medido na 2.9, não feito)

`HostScan` percorre as janelas a cada 1 s (0,07 ms com 276 janelas), e `Watch` copia uma faixa de pixels a cada 400 ms, só das janelas acompanhadas (0,12 ms de processador; 4 ms de espera pelo compositor). Somados, cerca de 0,04% de um núcleo. Aumentar o intervalo atrasaria o acompanhamento de cor desses apps, que mudam sem avisar.

### D-8. Lista de apps sob demanda (feito na 2.9)

O Windows avisa quando um atalho do menu Iniciar ou um pacote da Store muda, e a lista só é relida então (ao abrir o Iniciar), ou de cinco em cinco minutos por garantia. Antes, a releitura a cada 30 s levava cerca de 210 ms e 116 ms de processador, com 187 apps. Sem os avisos, vale o comportamento antigo. O aviso da chave dos pacotes foi conferido com uma chave temporária; instalar e remover um app de verdade fica para a pessoa.

### D-9. Cache das pastas azuis (medido na 2.9, não feito)

Cada desenho de uma pasta copia o ícone (8 a 12 µs) e troca a cor (2 a 12 µs de 16 a 48 px; 59 e 357 µs a 256 px). Um cache teria de ler o ícone para reconhecê-lo (88 µs a 256 px): só ganharia cerca de 0,3 ms por ícone em visões de ícones enormes, e nada nos tamanhos comuns, com o risco de mostrar imagem velha dentro de outros programas.

### D-10. Lixeira por eventos (feito na 2.9)

A pasta da lixeira na unidade do Windows avisa quando algo entra ou sai, e o ícone muda em menos de um segundo. As outras unidades não são vigiadas, para não impedir a remoção de um disco, e a verificação periódica continua igual (0,17 ms por vez): o ganho é a resposta, não o consumo.

### D-11. Compilação em paralelo (feito na 2.4.4)

As arquiteturas são compiladas ao mesmo tempo, conforme a memória livre. Medido nesta máquina: 28 s em vez de 49 s, com pico de cerca de 1,1 GB. Com menos de 4 processadores ou pouca memória, continua em sequência. Se uma falha, as outras são encerradas e a mensagem diz qual foi.

### D-12. Limpar DLLs antigas (feito na 2.5)

O instalador apagava as versões anteriores e ignorava a falha. Quem as segura é o `ShellHost`, que mantém as versões carregadas até o Windows reiniciar. Agora o que não sai na hora é marcado com `MoveFileEx` para o próximo reinício, sem janela nem pergunta, e a DLL nova nunca usa um nome já marcado. O `verificar.ps1` testa a escolha em uma pasta de mentira. **Falta conferir em uma instalação de verdade:** depois de atualizar e reiniciar, só a DLL atual deve restar em cada arquitetura.

---

## Funcionalidades

| Item | P | E | O que é |
| --- | --- | --- | --- |
| F-1 Prévias no Dock | 4 | 4 | **Feito na 2.11** (ficha abaixo) |
| F-2 Reordenar o Dock | 4 | 3 | **Feito na 2.11** (ficha abaixo) |
| F-3 Soltar arquivos | 3 | 3 | **Feito na 2.11** (ficha abaixo) |
| F-4 Listas de atalhos | 3 | 4 | Arquivos recentes e tarefas do app no menu do Dock. Não há uma forma documentada de ler a lista de outro app |
| F-5 Contadores no Dock | 3 | 3 | **Feito na 2.11** (ficha abaixo) |
| F-6 Vários monitores | 4 | 5 | **Feito na 3.0** (ficha abaixo) |
| F-7 Menus reais do app | 3 | 5 | Mostrar os menus do próprio app na barra, quando ele usar menus nativos. Muitos apps atuais não usam, então o alcance é limitado |
| F-8 Busca mais esperta | 4 | 2 | **Feito na 2.10** (ficha abaixo) |
| F-9 Clima | 4 | 2 | **Feito na 2.10** (ficha abaixo) |
| F-10 Pôr do sol | 3 | 1 | **Feito na 2.10** (ficha abaixo) |
| F-11 Primeiro dia da semana | 3 | 1 | **Feito na 2.10** (ficha abaixo) |
| F-12 Indicador de brilho | 3 | 2 | **Feito na 2.7**, desligado por padrão (`brightnessIndicator`): o Windows mostra o próprio indicador nas teclas de brilho e não há como escondê-lo sem injetar no ShellHost. Usa o mesmo indicador do volume, na ilha ou, sem ela, o antigo. A fonte é o aviso do brilho guardado no plano de energia (`GUID_DEVICE_POWER_POLICY_VIDEO_BRIGHTNESS`), que confere com o valor do WMI; escurecer sozinho não o muda, e a troca de fonte é ignorada por 3 s. Falta conferir com as teclas de verdade |
| F-13 Volume por app | 3 | 3 | **Feito na 3.1** (ficha abaixo) |
| F-14 Visualização rápida | 4 | 4 | **Feito na 3.0** (ficha abaixo) |
| F-15 Cantos ativos | 2 | 1 | **Feito na 3.1** (ficha abaixo) |
| F-16 Cor de destaque | 3 | 2 | **Feito na 3.1** (ficha abaixo) |
| F-17 Mais idiomas | 2 | 3 | **Feito na 3.2** (ficha abaixo) |
| F-18 Senha do Wi-Fi | 3 | 3 | **Feito na 3.1** (ficha abaixo) |
| F-19 Aviso de versão nova | 4 | 2 | **Feito na 2.5.** Uma consulta por dia ao GitHub; havendo versão mais nova, o menu do logo oferece a página dela. Se o GitHub recusar, o que inclui o limite de uso por endereço de internet, tenta de novo em uma hora. Nada é baixado nem executado. Com opção para desligar e registro na privacidade |
| F-20 Visão geral das janelas | 2 | 5 | Todas as janelas lado a lado. O Win+Tab já cobre boa parte |

### F-1. Prévias das janelas no Dock (feito na 2.11)

Com o mouse parado meio segundo sobre um app aberto, aparece um cartão por janela, com o título, um **×** e a miniatura ao vivo do próprio Windows (`DwmRegisterThumbnail`, sem injetar nada). Passar para outro app aberto troca a prévia; ela some pouco depois de o mouse sair, com `Esc`, com o menu do Dock, o Iniciar, a Central, um alerta ou a tela cheia. O nome do ícone dá lugar a ela.

- **Clique:** traz a janela para a frente, restaurando a minimizada.
- **×:** um pedido normal de fechamento (`WM_SYSCOMMAND`, `SC_CLOSE`). Se a janela continuar aberta depois de 0,7 s (perguntando se é para salvar), vem para a frente. Nenhum processo é encerrado.
- **Minimizada:** a miniatura que o Windows guardou; sem ela, o ícone do app e *Minimizada*.
- **Muitas janelas:** uma grade, com os cartões encolhendo até 60% e, se ainda não couber, *Mais N*.
- **Opção:** `dockPreviews`, ligada.

**Conferido no Windows de verdade** (área de trabalho isolada, com janelas da própria prova): registrar a miniatura, ler o tamanho da origem e posicioná-la funcionam com a janela aberta e minimizada.

**Falta conferir no computador:**
- [x] O desenho das miniaturas: conferido na 3.3 em uma tela de verdade (C-7). As imagens dos testes usam janelas desenhadas por eles.
- [ ] Apps da Store minimizados, janelas de vídeo protegido e apps que rodam como administrador.
- [ ] O conforto dos tempos (aparecer, trocar, sumir) com o mouse de verdade.

### F-2. Reordenar o Dock (feito na 2.11)

Arrastar um ícone muda o lugar dele; soltar bem longe do Dock, com o aviso *Remover*, tira o app do Dock do MacUI. A barra de tarefas do Windows não muda. O arraste começa só depois da distância de arraste do Windows, então o clique continua abrindo o app; `Esc` ou o botão direito cancelam.

- A ordem é do MacUI e fica guardada (`dockOrder`). O que for fixado depois entra no fim; o que sair da barra de tarefas e voltar retorna ao lugar que tinha.
- O Iniciar muda de lugar, mas não sai. A Lixeira e o separador são fixos.
- Um app aberto solto entre os fixados passa a ser fixado.
- Um app removido volta pelo menu dele no Iniciar, em *Manter no Dock*, ou pelo menu do ícone quando ele estiver aberto.

**Falta conferir no computador:**
- [ ] O arraste com o mouse e o toque de verdade, e o `Esc` com outro programa em foco.

### F-3. Soltar arquivos no Dock (feito na 2.11)

Com arquivos sobre um ícone, um balão diz o que vai acontecer; onde não dá, o cursor mostra que não pode.

- **Em um app:** abre os arquivos nele (até 32). Programa comum: o próprio programa recebe os caminhos. App da Store: só os tipos que ele declara. Os arquivos não são movidos.
- **Na Lixeira:** `IFileOperation` que só segue se o Windows confirmar que vai para a Lixeira (`TSF_DELETE_RECYCLE_IF_POSSIBLE`); senão é cancelada. Disco de rede, pendrive, CD, Lixeira desligada e arquivo grande demais são recusados, com um aviso. Nunca há exclusão permanente.
- **Não recebem arquivos:** atalhos com argumentos (sites instalados como app e alguns programas), atalhos que não são de um programa e interpretadores (Prompt, PowerShell, Python e parecidos), para um arquivo solto nunca virar comando.

**Conferido no Windows de verdade** (só contagens): dos 187 itens da lista de apps, 83 têm um programa que recebe arquivos e 32 são da Store (de 1 a 3 abrem texto, imagem, vídeo e PDF); a consulta de tipos levou até 32 ms. A Lixeira foi provada com um arquivo criado pela própria prova.

**Falta conferir no computador:**
- [ ] Arrastar do Explorador de verdade, em um app comum e em um da Store.
- [ ] Pendrive, disco de rede e Lixeira desligada (testados só com o sistema falso e o Registro).
- [ ] Arquivo vindo de um programa que roda como administrador (o Windows bloqueia o arraste).

### F-5. Contadores no Dock (feito na 2.11)

O número de notificações na central, sobre o ícone do app (até *99+*). Só com as notificações aceitas (I-3), que continuam desligadas por padrão. A leitura pede apenas a identidade do app de cada aviso: título e texto não são pedidos nem guardados.

- Atualiza quando um aviso aparece, ao fechar a Central, alguns segundos depois de clicar no ícone e, como garantia, a cada 30 s. Com tela cheia, tela bloqueada ou apagada, não lê.
- Opção: `dockBadges`, ligada.

**Falta conferir no computador:**
- [ ] A contagem com notificações de verdade, e se a identidade de cada app bate com o ícone (um aviso sem identidade não conta).

### F-6. Vários monitores (feito na 3.0)

- **Barra:** uma em cada tela, com a escala dela (`menuBarAllScreens`, ligada). Só a principal abre espaço para a ilha.
- **Dock:** um só. Parado um quarto de segundo na borda de baixo de outra tela, o mouse o leva até ela (`dockFollowsMouse`, ligada). Com um botão apertado ele não vai. A tela escolhida continua valendo depois de desligar e religar o monitor.
- **Onde abre:** menus, Central, Iniciar, busca, alertas e *Sobre*, na tela em que a pessoa clicou; pelo teclado, na tela do mouse. Widgets, ilha e indicador de volume ficam na principal.
- **Tela cheia:** por tela. Um filme em uma tela continua sem barra enquanto a pessoa trabalha em outra.
- **Ligar, desligar, trocar:** a interface é refeita (`WM_DISPLAYCHANGE`, ou `WM_DPICHANGED` quando só a escala muda).
- **Corrigido junto, achado na leitura do código:** ao refazer a interface, a barra pedia a remoção do espaço reservado sem dizer de que janela. O sistema falso dos testes agora só remove o espaço de quem o reservou, como o Windows.

Provado com monitores falsos (casos `telas_*`, o teste de uso, que liga e desliga uma segunda tela, e a imagem `duas_telas`, com escalas diferentes): nenhuma janela nem espaço reservado sobra. Com um monitor só, as imagens de referência não mudaram.

**Falta conferir no computador, com dois monitores de verdade:**
- [ ] Barra e espaço reservado em cada tela, com escalas diferentes; janelas maximizadas nas duas.
- [ ] Ligar, desligar, trocar a principal e suspender com o monitor externo.
- [ ] Levar o Dock de uma tela a outra, inclusive com telas em alturas diferentes (a borda de baixo de uma pode encostar no meio da outra).
- [ ] Tela cheia de um vídeo e de um jogo na segunda tela.

### F-14. Visualização rápida (feito na 3.0)

No Explorador, **Espaço** abre uma prévia do arquivo selecionado (imagem, PDF ou texto); **Espaço**, **Esc** ou o botão vermelho fecham. Opção `quickLook`, ligada.

- **Não rouba o Espaço:** só vale com o foco na lista de arquivos (não em renomear, busca, endereço ou árvore), sem Ctrl, Shift, Alt ou Windows, e não no meio de um nome que está sendo digitado (1,2 s depois da última letra). Em outro tipo de arquivo, ou sem seleção, a tecla segue o caminho de sempre.
- **A prévia** não ganha o foco: as setas continuam na lista, e ela acompanha a seleção. Some quando o Explorador sai da frente. A roda do mouse rola o texto e passa as páginas do PDF.
- **Segurança:** nada é executado. Imagem pelo decodificador do Windows (WIC, com a rotação da foto), PDF pelo leitor do Windows, texto como texto (até 128 KB). A leitura roda em outra thread e a janela em mais uma; acima de 256 MB ou 120 megapixels não há prévia; arquivo só na nuvem não é aberto.
- **PDF desenhado pelo processador:** pelo caminho comum (`RenderToStreamAsync`), o processo que desenhava a página ficava preso no driver de vídeo ao encerrar, gastando um núcleo; foi visto nos testes, em um vídeo integrado. Com um dispositivo WARP próprio (`PdfCreateRenderer`) isso não acontece.
- **Fora:** área de trabalho, janelas de abrir e salvar, vídeo, música, Office e o que está dentro de ZIP ou celular.

Provado com arquivos criados pelos testes e um navegador do Explorador de verdade dentro do executável de teste (casos `previa_*`, imagens `previa_*`).

**Falta conferir no computador, com o mod instalado:**
- [ ] Espaço e Esc no Explorador de verdade, com abas, na Galeria e na Início.
- [ ] Renomear, buscar, digitar na barra de endereço e procurar pelo nome com espaços.
- [ ] Uma pasta de rede lenta e um arquivo só no OneDrive.
- [ ] Desativar o mod com a prévia aberta.

### F-8. Busca mais esperta (feito na 2.10)

- **Contas:** `+ - * / ^ %` e parênteses, com um leitor próprio (nada é avaliado como código). Os números seguem a região: onde o decimal é a vírgula, o ponto separa milhares ou, quando não forma grupos de três, vale como decimal (o do teclado numérico). Texto com mais de 120 caracteres, mais de 32 níveis, divisão por zero ou resultado que não cabe em um número ficam sem resultado. **Enter** ou o clique copiam o valor, sem separador de milhares.
- **Conversões:** comprimento, massa, temperatura, volume, área, velocidade, tempo e dados (de 1024 em 1024), em português e em inglês. O galão é o americano. Moedas ficaram de fora: pediriam um serviço novo na internet.
- **Siglas:** as iniciais das palavras, com ou sem as preposições, inclusive as maiúsculas de "PowerPoint".
- **Erros de digitação:** só quando nada combina no começo de uma palavra ou pela sigla. Um erro de 4 a 7 letras, dois a partir de 8; a primeira letra precisa estar certa (ou invertida com a segunda). Palavras de até 3 letras não são adivinhadas.
- **Mais usados:** a ordem é primeiro o quanto o nome combina, depois apps antes de ajustes e, só então, o uso; um app muito usado não passa por cima de um nome que combina melhor. Conta o que é aberto pelo Iniciar e pelo Dock. Fica no armazenamento do mod, só o identificador do app e a contagem (até 60 apps; passando de 40, tudo cai pela metade). Com o rastreamento de apps desligado no Windows (`Start_TrackProgs`), nada é contado e o que havia é apagado.

**Falta conferir no computador:** colar o resultado copiado em outro programa (nos testes, a área de transferência é falsa).

### F-9. Clima (feito na 2.10)

O mesmo pedido ao open-meteo.com traz agora o tempo atual, sete dias e o nascer e o pôr do sol; nenhum serviço novo. Um clique no widget abre a previsão ao lado dele (até seis dias, de hoje em diante), com o link para o app Clima. A temperatura sai em Fahrenheit quando o país ou região do Windows (`GetUserDefaultGeoName`) é um dos que usam essa escala; sem opção nova.

**Falta conferir no computador:** a resposta de verdade do serviço (os testes usam uma resposta inventada no mesmo formato), o clique no widget e o fechamento do painel ao clicar fora.

### F-10. Modo escuro pelo pôr do sol (feito na 2.10)

A opção *Aparência: clara de dia e escura à noite* segue o nascer e o pôr do sol da previsão. Continua às 6h e 18h quando o widget de clima está desligado (para não fazer um pedido novo à internet), quando não há horários guardados para o dia e quando a cidade das opções está em outro fuso. Os horários dos sete dias ficam guardados, para a partida já começar no tema certo: sem internet, valem por até uma semana.

**Falta conferir no computador:** a troca na hora do pôr do sol.

### F-11. Primeiro dia da semana (feito na 2.10)

O calendário do widget e o da Central começam no dia escolhido na região do Windows (`LOCALE_IFIRSTDAYOFWEEK`); o realce do fim de semana continua no sábado e no domingo.

### F-13. Volume por app (feito na 3.1)

A página de som ganhou a seção dos apps, como o mixer do Windows: uma linha por app com som aberto na saída atual, com o ícone (um clique liga e desliga o mudo só dele), o nome e o controle de volume. As sessões de um mesmo app (um navegador, por exemplo) aparecem juntas, os sons do sistema ficam por último e a lista rola quando passa de cinco. Nada muda sozinho: o MacUI só altera o volume de um app quando a pessoa mexe na linha dele.

**Conferido no Windows de verdade** (só leitura, só contagens): a enumeração devolveu as sessões abertas na máquina.

**Falta conferir no computador:**
- [ ] Mudar o volume e o mudo de apps de verdade, comparando com o mixer do Windows.
- [ ] Abrir e fechar um app com som, e trocar a saída, com a página aberta.

### F-15. Cantos ativos (feito na 3.1)

Uma opção por canto (`cornerTopLeft`, `cornerTopRight`, `cornerBottomLeft`, `cornerBottomRight`), todas desligadas: Iniciar, busca, Central de Controle, notificações, mostrar a área de trabalho, Visão de Tarefas ou bloquear.

- O mouse precisa parar 0,2 s no canto, e a ação só se repete depois que ele sai de lá.
- Vale nos cantos de cada tela. Nada acontece com app em tela cheia naquela tela, durante um arraste, com um botão apertado ou com a tela bloqueada.
- Nos cantos de cima quem percebe o mouse é a barra; nos de baixo, e onde não há barra, uma janela invisível de 2 pixels (vezes a escala). Sem o mouse em um canto, nenhum temporizador roda.

**Falta conferir no computador:**
- [ ] Os quatro cantos com dois monitores de verdade, inclusive cantos que encostam no meio da outra tela.
- [ ] Um jogo e um vídeo em tela cheia.
- [ ] O conforto da espera de 0,2 s e o canto de baixo junto do Dock.

### F-16. Cor de destaque (feito na 3.1)

Opção `accentColor`: o azul do MacUI (padrão) ou a cor do Windows, lida do Registro (`DWM\AccentColor`). Vale para chaves, botões, item selecionado, links e os painéis do Windows redesenhados, e acompanha a troca feita com o MacUI aberto.

A cor é escurecida ou clareada quando preciso, para o texto branco sobre ela e ela sobre o vidro claro e o escuro continuarem à vista (luminância entre 0,16 e 0,22, o que dá pelo menos 3,8:1 com o branco).

**Falta conferir no computador:** trocar a cor de destaque nas Configurações do Windows com o MacUI instalado, inclusive a escolha automática pelo papel de parede.

### F-18. Senha do Wi-Fi no painel (feito na 3.1)

Clicar em uma rede nova que só pede senha (WPA2 ou WPA3 pessoal, e WPA) abre o campo no próprio painel, com pontos no lugar das letras. Redes de empresa, abertas, com página de entrada ou WEP continuam no painel do Windows.

- **Conexão:** por um perfil temporário (`WlanConnect`). Só depois de conectar o MacUI pede ao Windows para guardar a rede (`WlanSaveTemporaryProfile`), para todas as contas e, sem permissão, só para a da pessoa. Um perfil que já exista não é sobrescrito. Com a senha errada nada é guardado, e o campo volta vazio com o aviso.
- **O que o Windows guarda:** o mesmo de uma rede adicionada pelo painel dele, com a senha cifrada; ela é vista e removida em *Configurações > Rede e Internet > Wi-Fi > Gerenciar redes conhecidas*.
- **A senha no MacUI:** fica em um espaço fixo de memória, apagado ao enviar, ao sair da página ou ao fechar o painel; o perfil montado com ela é apagado logo depois do pedido ao Windows. Não é gravada nem registrada (o log tem só o código do erro). Colar é aceito (a área de transferência não é alterada); copiar não existe.
- **Teclado:** enquanto o campo está aberto o painel fica com o foco, e fecha se perder o foco. Enter conecta, Esc volta.

Nos testes todas as chamadas de Wi-Fi vão para um adaptador falso; nenhum perfil foi criado nem conexão feita neste computador.

**Falta conferir no computador:**
- [ ] Conectar a uma rede WPA2 e a uma WPA3 de verdade, com a senha certa e com a errada, e ver em *Redes conhecidas* que só a certa ficou.
- [ ] Uma conta sem permissão de administrador.
- [ ] Um adaptador ou roteador lento (o MacUI espera a resposta por até 30 s).

### F-17. Mais idiomas (feito na 3.2)

O espanhol entrou ao lado do português e do inglês. O idioma segue o do Windows (qualquer espanhol) e, nos que o MacUI não tem, sai o inglês. Vale para a interface, as datas (no formato da região do Windows quando ela é de língua espanhola, senão no da Espanha), a busca (unidades de medida e palavras que acham cada página das Configurações), o idioma pedido aos serviços de clima, as opções do mod no Windhawk e as mensagens do `install.ps1`.

- **Estrutura:** o português e o inglês continuam escritos em cada chamada (`Tr`), então nada muda neles; os demais idiomas são tabelas em `src/025_idiomas.cpp` que partem do texto em inglês. Um idioma novo pede as duas tabelas, uma linha em `kLanguages`, as linhas `$name:xx-XX` das opções, a tabela do `install.ps1` e o README.
- **Verificação:** o `tests/verificar.ps1` acusa texto sem tradução no mod, nas opções e no instalador, e tradução que perdeu `{0}`, tabulação ou espaço nas pontas. Os casos rodam em português, inglês e espanhol.
- **Imagens:** em espanhol, só as telas com mais texto, no modo claro (`tests/referencia/es/`), nas duas resoluções. Conferidas uma a uma, sem cortes nem sobreposições; as imagens em português ficaram iguais.

**Falta conferir no computador:** um Windows em espanhol de verdade (interface, datas, opções no Windhawk e o instalador) e uma revisão do texto por quem fala a língua.

## Correções e acessibilidade

### C-1. Espaço reservado pelo Dock sempre visível (feito na 2.4.4)

A suspeita inicial estava errada: ignorar o aviso do Windows não deixou a área errada no teste. O erro era outro. Com muitos apps o Dock encolhe, mas a reserva continuava do tamanho original e sobrava uma faixa vazia (101 px no teste). Agora ela acompanha o tamanho do Dock.

### C-2. Tecla Windows depois de bloquear com Win+L (feito na 2.4.4)

Se a soltura da tecla se perdia, o toque seguinte abria o Iniciar original. Reproduzido com um teclado simulado e corrigido: o gancho confere o estado real da tecla e recomeça quando a tela é bloqueada. Conferido também com um bloqueio de verdade em 24/12/2026, com a 2.4.4 instalada: o primeiro toque abriu o menu do MacUI.

### C-3. Respeitar "reduzir animações" (feito na 2.4.4)

Com os efeitos de animação desligados no Windows, Dock, painéis, widgets e rolagem do Iniciar mudam de estado sem movimento. No teste, o Dock passou de cerca de 430 ms para 30 ms. A ilha deve usar a mesma função, `ReduceMotion`.

### C-4. Leitor de tela e teclado

**Prioridade 3, esforço 5.** A interface é desenhada diretamente e não se descreve ao Narrador. Barra, Dock e Central também não têm navegação completa por teclado. As áreas clicáveis dos painéis (`Panel::regs`) são um bom ponto de partida.

### C-5. Alto contraste (feito na 3.2)

Com um tema de contraste do Windows ligado, o MacUI troca o vidro por um fundo opaco e usa as cores do tema (fundo, texto, texto esmaecido, destaque e link), com contorno no que antes se separava só pelo vidro ou pela sombra: barra, Dock, widgets, painéis, menus, Iniciar, busca, indicador de volume, alerta, Sobre, ilha, prévias do Dock, visualização rápida e o Explorador no estilo do Finder. Entra e sai sem reiniciar.

- **O que o Windows desenha:** a barra de título e os botões dos apps, os menus de contexto dos apps e os painéis do ShellHost ficam como o próprio Windows os mostra nesses temas.
- **Opções que esperam:** o modo (claro ou escuro) e o papel de parede das opções não são aplicados enquanto o tema está ligado; voltam quando ele sai.
- **Cores que ficam:** os ícones dos apps, as capas e as pastas azuis continuam coloridos.
- **Testes:** o estado e as cores vêm do sistema falso (cores dos temas Deserto e Aquático); nenhum tema de contraste foi ligado neste computador. As imagens `contraste_*` mostram as telas nos dois.

**Falta conferir no computador:** ligar e desligar um tema de contraste com o MacUI instalado (Alt+Shift+Print), conferir os quatro temas do Windows, a barra de título e os menus dos apps, os painéis do Windows e o Explorador.

## Qualidade e distribuição

### Q-1. Instalar de uma versão fixa (feito na 2.4.4)

O instalador baixa o mod da tag em `$ModVersion` e confere o SHA-256 em `$ModHash`. Mudar só o `macui.wh.cpp` no `main` não chega mais a quem instala. O próprio `install.ps1` ainda vem do `main`, então uma mudança nele continua chegando na hora.

Para publicar: subir a versão no mod, no README e no instalador, rodar `tests/verificar.ps1` (ele informa o hash) e enviar o commit e a tag juntos, com `git push --atomic origin main vX.Y.Z`.

### Q-2. Verificação automática no GitHub (feito na 2.4.4)

`.github/workflows/verificar.yml` roda `tests/verificar.ps1` em cada pull request e em cada push no `main`: sintaxe do instalador, versões, hash, opções e compilação para 32 bits, 64 bits e ARM64. O script usa as funções do próprio instalador e também roda localmente.

### Q-3. Testes no repositório (feito na etapa 2)

`powershell -ExecutionPolicy Bypass -File tests\testar.ps1` compila o mod em 32 e 64 bits com um sistema falso em volta, sem instalar nada, e roda:

- 33 casos de busca, datas, calendário, opções, Central, avisos do Windows, relógio e aviso de versão, em português e inglês (eram 18 na etapa 2);
- 27 telas em claro e escuro, a 1366x768 a 100% e 2560x1600 a 150%, comparadas com as referências de `tests/referencia` (cerca de 6 MB);
- o teste de uso em uma área de trabalho isolada: teclado, volume, painéis, menus, mudança de resolução e de tema, vazamentos e a volta da barra de tarefas.

A rodada completa levou 99 s nesta máquina na etapa 2, e 149 s na 2.5. Os casos da fila da ilha entram com a I-1. Como acrescentar telas e casos está em `tests/README.md`. No GitHub rodam o `verificar.ps1` e os casos; as imagens, que dependem das fontes do Windows 11, rodam só no computador.

### Q-4. Dividir o código-fonte (feito na 3.0)

O código fica em 42 partes por assunto, em `src/`, e `src/juntar.ps1` as junta no `macui.wh.cpp`, que continua no repositório e é o que o instalador baixa. O `tests/verificar.ps1` (também no GitHub) e o `testar.ps1` conferem que ele corresponde às partes. Logo depois da divisão, o arquivo gerado era byte a byte igual ao da 2.11. Veja `tests/README.md`.

### Q-5. Testar em ARM64

**Prioridade 2, esforço 3.** O instalador compila para ARM64, mas o mod nunca foi testado nele. Precisa de acesso a um aparelho.

**Continua pendente na 3.2:** não há aparelho ARM64, e nada foi testado nele. O `tests/verificar.ps1` só confere que o mod compila para essa arquitetura.

### Q-6. Catálogo do Windhawk (estudado na 3.2, nada enviado)

**Prioridade 3, esforço 3.** Estar no catálogo oficial traria atualização automática e dispensaria o instalador próprio. Regras lidas em 01/01/2027: o [processo de revisão](https://github.com/ramensoftware/windhawk/wiki/Mod-submission-review-process) (uma revisão por IA e depois uma humana), o [repositório de mods](https://github.com/ramensoftware/windhawk-mods) (um pull request com um arquivo `mods/<id>.wh.cpp`), o [script que valida o envio](https://github.com/ramensoftware/windhawk-mods/blob/main/.github/pr_validation.py), o [modelo do pull request](https://github.com/ramensoftware/windhawk-mods/blob/main/.github/pull_request_template.md) e a página sobre [mods em processo próprio](https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process). As regras podem mudar: reler antes de enviar.

**Já atende:**
- um arquivo só, com licença MIT, versão em números e pontos, autor e GitHub (o autor do pull request tem de ser o mesmo do `@github`);
- descrição de 147 caracteres (o limite é de 30 a 250), bloco README, opções em YAML e linhas de até 4096 caracteres;
- não há limite de tamanho escrito (há mods no catálogo com vários megabytes; o MacUI tem cerca de 0,85 MB), e já existem lá mods de temas parecidos (Dock, ilha, Finder, widgets), o que não impede outro.

**Falta ou pede decisão:**
- `@id` e `@name` precisam de 6 caracteres ou mais, e `macui`/`MacUI` têm 5. Um nome novo (por exemplo `macui-desktop`, "MacUI for Windows 11") cria outro mod para o Windhawk: quem usa o `local@macui` não recebe a troca sozinho, e as opções não passam de um para o outro;
- as opções de compilação além de `-l` (os `-Wl,--delayload`) vão para revisão manual, e `@include *` com um processo próprio (`-tool-mod`) provavelmente será questionado;
- o aviso de versão nova pelo GitHub perde o sentido com a atualização do catálogo;
- o modelo do pull request pergunta se houve ajuda de IA, e é preciso responder;
- a revisão humana de cerca de 21 mil linhas injetadas em todos os processos tende a ser demorada e a pedir mudanças.

**Conclusão:** é possível, mas não é só enviar. Vale a pena se a pessoa quiser acompanhar a revisão e aceitar o mod com outro nome; o ganho é a atualização automática e a instalação por um clique (o catálogo compila a partir do código, como o instalador já faz). Nada foi aberto nem enviado.

---

## Regras para qualquer item

- Conferir por imagem nos modos claro e escuro, sem sobreposições.
- Testar em 32 e 64 bits, e com programas antigos.
- Não esperar nada dentro de `Wh_ModInit`: o Windhawk mostra uma janela enquanto ele não volta.
- Para mudar o padrão de uma opção já publicada, criar outra com nome novo.
- Desativar o mod tem de devolver o Windows ao que era.
- Comparar CPU e memória com a tabela de medições antes de publicar.
