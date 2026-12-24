# Backlog do MacUI

Levantado em 24/12/2026 sobre a versão 2.4.3 (commit `ecb05d0`), com leitura do `macui.wh.cpp`, do `install.ps1` e medições no mod em execução. Os números de linha são dessa versão: do `install.ps1` em D-11, D-12 e Q-1, e do `macui.wh.cpp` nos demais.

**Feito na 2.4.4 (etapa 1):** C-1, C-2, C-3, D-11, Q-1 e Q-2. Eles saíram do quadrante, e as fichas abaixo contam o que mudou.

**Feito na etapa 2 (sem versão nova):** Q-3, e as três provas que I-1 e I-3 pediam. As respostas estão nas duas fichas.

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
| **Prioridade alta (4 a 5)** | **Fazer primeiro**<br>I-2 Ilha: dispositivos, energia e rede<br>D-2 Partida mais rápida<br>D-3 Indicadores por eventos<br>D-4 Central lê só o que mostra<br>D-5 Redesenhar menos<br>F-2 Reordenar o Dock arrastando<br>F-8 Busca mais esperta<br>F-9 Clima em °F e previsão<br>F-19 Aviso de versão nova | **Planejar**<br>I-1 Ilha: base, animações, mídia e volume<br>I-3 Ilha: notificações<br>D-1 Animações na taxa da tela<br>F-1 Prévias das janelas no Dock<br>F-6 Vários monitores<br>F-14 Visualização rápida com Espaço |
| **Prioridade baixa (1 a 3)** | **Encaixar quando der**<br>D-6 Explorador sem verificação periódica<br>D-7 Botões externos mais leves<br>D-8 Lista de apps sob demanda<br>D-9 Cache das pastas azuis<br>D-10 Lixeira por eventos<br>D-12 Limpar DLLs antigas<br>F-3 Soltar arquivos no Dock<br>F-5 Contadores no Dock<br>F-10 Modo escuro pelo pôr do sol<br>F-11 Primeiro dia da semana<br>F-12 Indicador de brilho<br>F-13 Volume por app<br>F-15 Cantos ativos<br>F-16 Cor de destaque<br>F-17 Mais idiomas<br>F-18 Senha do Wi-Fi no painel<br>C-5 Alto contraste<br>Q-4 Dividir o código-fonte<br>Q-5 Testar em ARM64<br>Q-6 Catálogo do Windhawk | **Adiar ou repensar**<br>I-4 Ilha: atividades extras<br>F-4 Listas de atalhos no Dock<br>F-7 Menus reais do app na barra<br>F-20 Visão geral das janelas<br>C-4 Leitor de tela e teclado |

## Ordem sugerida

A ilha depende de duas peças que também melhoram o resto do mod: animação feita pelo compositor (D-1) e indicadores por eventos (D-3). Por isso elas vêm antes ou junto.

| Etapa | Itens | Por que nesta ordem |
| --- | --- | --- |
| 1. Base segura (feita) | Q-1, Q-2, C-1, C-2, C-3, D-11 | Um push no `main` já chega a quem instala. Vale proteger isso antes de mudanças grandes |
| 2. Ilha, primeira entrega | D-3, I-1, I-2 | Já entrega mídia, volume, Bluetooth, bateria e rede com animação |
| 3. Ilha com notificações | I-3 (Q-3 já feito) | Parte com mais risco técnico, isolada das outras |
| 4. Fluidez | D-1, D-2, D-4, D-5 | Leva a técnica de animação da ilha ao Dock e aos painéis |
| 5. Uso diário | F-2, F-8, F-9, F-19, F-1 | Ganhos visíveis em telas que já existem |
| 6. Depois | F-6, F-14 e o quadrante "Encaixar quando der" | F-6 muda a estrutura; convém fazer com os testes de Q-3 prontos |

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
| DLLs antigas acumuladas | 18,6 MB só na pasta de 64 bits | D-12 |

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

Pronto quando:
- [ ] As transições acompanham a taxa da tela e podem ser interrompidas no meio sem salto.
- [ ] Nenhuma sobreposição com os menus em 1366x768 a 100% e em 2560x1600 a 150%.
- [ ] Some em tela cheia, junto com a barra.
- [ ] Cliques fora da cápsula chegam ao app que está atrás.
- [ ] Conferida por imagem nos modos claro e escuro.
- [ ] Parada, não aumenta de forma perceptível a CPU medida acima.

### I-2. Dispositivos, energia e rede

**Prioridade 5, esforço 3.** Depende de: I-1 e D-3.

- **Bluetooth:** ao conectar, nome, ícone e anel de bateria; ao desconectar, um aviso curto. Os ícones (`DeviceGlyph`, linha 4375), a bateria (`ReadBatteries`, linha 4415) e o anel (`BatteryRing`, linha 5220) já existem. Falta observar conexões com `DeviceWatcher`, no Bluetooth clássico e no de baixa energia, sem avisar duas vezes sobre o mesmo fone.
- **Energia:** carregador ligado ou desligado, e bateria em 20% e 10%.
- **USB:** unidade conectada, com ação para abrir. Ejetar fica para depois.
- **Rede:** Wi-Fi conectado ou perdido, e troca da saída de som.

Pronto quando:
- [ ] A bateria aparece mesmo se o dispositivo só a informar segundos depois da conexão.
- [ ] Acordar do repouso não dispara uma sequência de avisos.
- [ ] Nada é anunciado na partida do mod: só mudanças.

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

**Ainda por verificar:**
- [ ] Com o mod injetado: o `ToastBackgroundBorder` surge a cada aviso, inclusive empilhados, e pode ser ocultado.
- [ ] Sem o Não Perturbe, com app em tela cheia, com a tela bloqueada e com mais de três avisos seguidos.
- [ ] Nome e ícone de apps da Store e dos avisos do próprio Windows (a prova só leu avisos de teste).
- [ ] Balão da área de notificação (programas antigos): não entrou na lista na prova, feita com o Não Perturbe ligado.
- [ ] Com Não Perturbe, um app registrado só no Registro não exibiu nem o alarme. Causa não isolada.
- [ ] O que acontece quando a permissão está negada, e como pedi-la.

**Limites conhecidos:** a interface de leitura não aciona os botões do aviso nem a resposta rápida. Para isso, a pessoa abre a central do Windows.

Pronto quando:
- [ ] Nenhuma notificação se perde: se a ilha falhar, o aviso do Windows aparece.
- [ ] Há opção para esconder o conteúdo e mostrar só o app.
- [ ] A seção de privacidade do README explica que as notificações são lidas e não saem do computador.

### I-4. Atividades extras

**Prioridade 3, esforço 4.** Depende de: I-1 a I-3.

Duas atividades ao mesmo tempo, temporizador, aviso de microfone ou câmera em uso, Caps Lock e arrastar arquivos até a ilha para compartilhar. Melhor escolher depois de usar as três primeiras.

---

## Desempenho

### D-1. Animações na taxa da tela

**Prioridade 5, esforço 4.**

- **Hoje:** o Dock anima com `SetTimer` (`DockAnimate`, linha 3068), limitado a cerca de 64 quadros por segundo. Cada passo recalcula tudo na thread da interface e pode mover uma janela. A rolagem do Iniciar usa o mesmo tipo de temporizador (linha 6459).
- **Proposta:** ocultar e exibir o Dock com animação do compositor. Na ampliação, sincronizar o cálculo com a tela em vez do temporizador. Na rolagem, desenhar o conteúdo uma vez e mover a camada.
- **Pronto quando:** o intervalo entre quadros, medido, acompanhar a tela em 60, 144 e 240 Hz.

### D-2. Partida mais rápida

**Prioridade 4, esforço 2.**

- **Hoje:** `UiThread` lê todos os apps antes de criar a interface (linha 7111; 213 a 262 ms medidos). Depois, `DrawItem` (linha 2903) carrega cada ícone do Dock na thread da interface, um por um. Sem o cache do Windows, 23 ícones levaram 1 s.
- **Proposta:** ler os apps em outra thread enquanto a barra aparece, e carregar os ícones do Dock pela fila que o Iniciar já usa (`StartIconThread`, linha 5589), com um bloco neutro até chegarem.
- **Pronto quando:** a barra aparecer sem esperar a lista de apps, e um ícone lento não travar o Dock.

### D-3. Indicadores por eventos

**Prioridade 4, esforço 3.** Prepara a I-2.

- **Hoje:** `UpdateStatus` (linha 2533) roda a cada 2 s e consulta bateria e volume; Bluetooth a cada 10 s. Uma mudança feita fora do mod demora até 2 s para aparecer, e o relógio pode virar o minuto atrasado.
- **Proposta:** avisos do Windows para volume, energia e Bluetooth, e um temporizador alinhado à virada do minuto. Manter uma verificação lenta como garantia.
- **Pronto quando:** volume e carregador refletirem na hora, com menos ativações por minuto do que hoje.

### D-4. A Central lê só o que mostra

**Prioridade 4, esforço 2.**

- **Hoje:** com qualquer painel aberto, `RefreshSystem` (linha 4755) relê a cada 2,5 s Wi-Fi, Bluetooth, modo avião, brilho, som e mídia, mesmo no calendário. O Bluetooth faz duas enumerações completas.
- **Proposta:** cada página declara o que precisa, e cada parte publica o resultado ao ficar pronta, sem esperar a mais lenta.
- **Pronto quando:** abrir o calendário não consultar rádios, e um Bluetooth lento não atrasar o Wi-Fi.

### D-5. Redesenhar menos

**Prioridade 4, esforço 3.**

- **Cursor piscando:** a cada piscada, `StartKey` redesenha o menu Iniciar inteiro (linha 6465). Pode ser uma camada própria.
- **Mouse sobre um item:** cada troca redesenha o painel todo (`Panel::Paint`, linha 3992). O realce pode ser uma camada que se move.
- **Sombra:** `Panel::Place` (linha 4007) redesenha 17 camadas a cada mudança de altura, inclusive enquanto se digita na busca. O Dock já resolve isso com uma imagem em nove partes (linha 3551).
- **Pronto quando:** o Iniciar parado, com o cursor piscando, não redesenhar o conteúdo.

### D-6. Explorador sem verificação periódica

**Prioridade 3, esforço 3.** Cada janela confere posição e conteúdo a cada 350 ms em primeiro plano e a cada 1,5 s em segundo (linha 9959), com várias chamadas ao shell. Trocar por avisos de navegação e seleção, mantendo uma verificação espaçada. A barra lateral também redesenha tudo a cada item sob o mouse (`PaintTree`, linha 10129).

### D-7. Botões externos mais leves

**Prioridade 3, esforço 3.** Para Chrome, Claude e semelhantes, `HostScan` (linha 10954) percorre todas as janelas a cada 1 s, e `Watch` (linha 8200) consulta o app e copia pixels da tela a cada 400 ms. Aumentar o intervalo enquanto nada muda e voltar ao ritmo rápido após um evento. Cuidado: esses apps mudam de cor sem avisar.

### D-8. Lista de apps sob demanda

**Prioridade 2, esforço 2.** Abrir o Iniciar relê todos os apps, no máximo a cada 30 s (`ReloadApps`, linha 6548). O Windows pode avisar quando um app é instalado ou removido.

### D-9. Cache das pastas azuis

**Prioridade 2, esforço 2.** Cada desenho de uma pasta refaz a troca de cor (`GdiAlphaBlend_Hook`). Guardar as últimas imagens convertidas ajudaria em pastas grandes. Medir antes: a amostragem de 64 pontos já descarta a maior parte dos outros ícones.

### D-10. Lixeira por eventos

**Prioridade 2, esforço 1.** `CheckTrash` (linha 3234) abre uma thread a cada 16 s para verificar todos os discos fixos. Registrar um aviso de mudança do shell.

### D-11. Compilação em paralelo (feito na 2.4.4)

As arquiteturas são compiladas ao mesmo tempo, conforme a memória livre. Medido nesta máquina: 28 s em vez de 49 s, com pico de cerca de 1,1 GB. Com menos de 4 processadores ou pouca memória, continua em sequência. Se uma falha, as outras são encerradas e a mensagem diz qual foi.

### D-12. Limpar DLLs antigas

**Prioridade 3, esforço 2.** O instalador tenta apagar as versões anteriores e ignora a falha (linha 523). Nesta máquina restaram oito. Conferido na instalação da 2.4.4: quem as segura é o `ShellHost`, que mantém todas as versões carregadas até o Windows reiniciar. Agendar a remoção para o próximo reinício resolve.

---

## Funcionalidades

| Item | P | E | O que é |
| --- | --- | --- | --- |
| F-1 Prévias no Dock | 4 | 4 | Miniaturas ao vivo das janelas ao parar o mouse em um app. Hoje só há os títulos, no botão direito (`DockMenu`, linha 3414) |
| F-2 Reordenar o Dock | 4 | 3 | Arrastar ícones para mudar a ordem e para fora para remover. Hoje a ordem vem da barra de tarefas |
| F-3 Soltar arquivos | 3 | 3 | Soltar em um app abre o arquivo nele; na Lixeira, apaga |
| F-4 Listas de atalhos | 3 | 4 | Arquivos recentes e tarefas do app no menu do Dock. Não há uma forma documentada de ler a lista de outro app |
| F-5 Contadores no Dock | 3 | 3 | Número de notificações sobre o ícone. Depende de I-3 |
| F-6 Vários monitores | 4 | 5 | Barra em todas as telas e Dock na tela do mouse. O estado é global e único (`B`, `D`, `g_mon`), e `CreateUi` (linha 6893) só usa o monitor principal |
| F-7 Menus reais do app | 3 | 5 | Mostrar os menus do próprio app na barra, quando ele usar menus nativos. Muitos apps atuais não usam, então o alcance é limitado |
| F-8 Busca mais esperta | 4 | 2 | Contas e conversões, tolerância a erro de digitação, siglas e apps mais usados primeiro. Hoje só acha o trecho exato (`Score`, linha 5864) |
| F-9 Clima | 4 | 2 | Fahrenheit conforme a região: hoje é sempre Celsius, mesmo em inglês (linha 3772). E uma previsão de alguns dias ao clicar |
| F-10 Pôr do sol | 3 | 1 | O modo escuro automático usa 6h e 18h fixos (`DayTime`, linha 1297). Usar o horário real, que o serviço de clima informa |
| F-11 Primeiro dia da semana | 3 | 1 | O calendário sempre começa no domingo (linhas 2418 e 5296). Seguir a região do Windows |
| F-12 Indicador de brilho | 3 | 2 | O volume tem indicador próprio e o brilho não. Vai para a ilha quando ela estiver ligada |
| F-13 Volume por app | 3 | 3 | Um controle por app na página de som |
| F-14 Visualização rápida | 4 | 4 | Espaço sobre um arquivo no Explorador abre uma prévia. Começar por imagem, texto e PDF |
| F-15 Cantos ativos | 2 | 1 | Ação ao levar o mouse a um canto da tela. Desligado por padrão |
| F-16 Cor de destaque | 3 | 2 | O azul é fixo (`kAccent`, linha 529). Oferecer a cor do Windows |
| F-17 Mais idiomas | 2 | 3 | Os textos vêm em pares português e inglês (`Tr`). Um terceiro idioma pede uma tabela |
| F-18 Senha do Wi-Fi | 3 | 3 | Rede nova abre o painel do Windows (`Join`, linha 4356). Pedir a senha no próprio painel |
| F-19 Aviso de versão nova | 4 | 2 | Quem instalou não fica sabendo de atualizações. Consultar as versões publicadas, com opção de desligar e registro no README, por ser um novo acesso à internet |
| F-20 Visão geral das janelas | 2 | 5 | Todas as janelas lado a lado. O Win+Tab já cobre boa parte |

## Correções e acessibilidade

### C-1. Espaço reservado pelo Dock sempre visível (feito na 2.4.4)

A suspeita inicial estava errada: ignorar o aviso do Windows não deixou a área errada no teste. O erro era outro. Com muitos apps o Dock encolhe, mas a reserva continuava do tamanho original e sobrava uma faixa vazia (101 px no teste). Agora ela acompanha o tamanho do Dock.

### C-2. Tecla Windows depois de bloquear com Win+L (feito na 2.4.4)

Se a soltura da tecla se perdia, o toque seguinte abria o Iniciar original. Reproduzido com um teclado simulado e corrigido: o gancho confere o estado real da tecla e recomeça quando a tela é bloqueada. Conferido também com um bloqueio de verdade em 24/12/2026, com a 2.4.4 instalada: o primeiro toque abriu o menu do MacUI.

### C-3. Respeitar "reduzir animações" (feito na 2.4.4)

Com os efeitos de animação desligados no Windows, Dock, painéis, widgets e rolagem do Iniciar mudam de estado sem movimento. No teste, o Dock passou de cerca de 430 ms para 30 ms. A ilha deve usar a mesma função, `ReduceMotion`.

### C-4. Leitor de tela e teclado

**Prioridade 3, esforço 5.** A interface é desenhada diretamente e não se descreve ao Narrador. Barra, Dock e Central também não têm navegação completa por teclado. As áreas clicáveis dos painéis (`Panel::regs`) são um bom ponto de partida.

### C-5. Alto contraste

**Prioridade 2, esforço 2.** O mod não detecta os temas de contraste. No mínimo, trocar o vidro por fundo opaco e usar as cores do sistema.

## Qualidade e distribuição

### Q-1. Instalar de uma versão fixa (feito na 2.4.4)

O instalador baixa o mod da tag em `$ModVersion` e confere o SHA-256 em `$ModHash`. Mudar só o `macui.wh.cpp` no `main` não chega mais a quem instala. O próprio `install.ps1` ainda vem do `main`, então uma mudança nele continua chegando na hora.

Para publicar: subir a versão no mod, no README e no instalador, rodar `tests/verificar.ps1` (ele informa o hash) e enviar o commit e a tag juntos, com `git push --atomic origin main vX.Y.Z`.

### Q-2. Verificação automática no GitHub (feito na 2.4.4)

`.github/workflows/verificar.yml` roda `tests/verificar.ps1` em cada pull request e em cada push no `main`: sintaxe do instalador, versões, hash, opções e compilação para 32 bits, 64 bits e ARM64. O script usa as funções do próprio instalador e também roda localmente.

### Q-3. Testes no repositório (feito na etapa 2)

`powershell -ExecutionPolicy Bypass -File tests\testar.ps1` compila o mod em 32 e 64 bits com um sistema falso em volta, sem instalar nada, e roda:

- 18 casos de busca, datas, calendário e opções, em português e inglês;
- 25 telas em claro e escuro, a 1366x768 a 100% e 2560x1600 a 150%, comparadas com as referências de `tests/referencia` (cerca de 6 MB);
- o teste de uso em uma área de trabalho isolada: teclado, volume, painéis, menus, mudança de resolução e de tema, vazamentos e a volta da barra de tarefas.

A rodada completa levou 99 s nesta máquina. Os casos da fila da ilha entram com a I-1. Como acrescentar telas e casos está em `tests/README.md`. No GitHub rodam o `verificar.ps1` e os casos; as imagens, que dependem das fontes do Windows 11, rodam só no computador.

### Q-4. Dividir o código-fonte

**Prioridade 3, esforço 3.** São 11.547 linhas em um arquivo, e a ilha vai aumentar isso. O Windhawk exige um arquivo único, então o caminho é manter as partes separadas e juntá-las com um script. Só compensa com Q-2 pronto.

### Q-5. Testar em ARM64

**Prioridade 2, esforço 3.** O instalador compila para ARM64, mas o mod nunca foi testado nele. Precisa de acesso a um aparelho.

### Q-6. Catálogo do Windhawk

**Prioridade 3, esforço 3.** Estar no catálogo oficial traria atualização automática e dispensaria o instalador próprio. Os pedidos passam por [revisão](https://github.com/ramensoftware/windhawk/wiki/Mod-submission-review-process); o tamanho e a abrangência do mod podem pesar. Ler as regras atuais antes de investir.

---

## Regras para qualquer item

- Conferir por imagem nos modos claro e escuro, sem sobreposições.
- Testar em 32 e 64 bits, e com programas antigos.
- Não esperar nada dentro de `Wh_ModInit`: o Windhawk mostra uma janela enquanto ele não volta.
- Para mudar o padrão de uma opção já publicada, criar outra com nome novo.
- Desativar o mod tem de devolver o Windows ao que era.
- Comparar CPU e memória com a tabela de medições antes de publicar.
