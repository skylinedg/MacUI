// ==WindhawkMod==
// @id              macui
// @name            MacUI
// @description     Gives Windows 11 a macOS look: menu bar, Dock, Start menu, Control Center, context menus, File Explorer and window buttons, in light and dark modes
// @description:pt-BR Deixa o Windows 11 no estilo macOS: barra de menus, Dock, menu Iniciar, Central de Controle, menus de contexto, Explorador e botões de janela, nos modos claro e escuro
// @description:es-ES Da a Windows 11 el aspecto de macOS: barra de menús, Dock, menú Inicio, Centro de control, menús contextuales, Explorador y botones de ventana, en los modos claro y oscuro
// @version         3.3
// @author          skylinedg
// @github          https://github.com/skylinedg
// @license         MIT
// @include         *
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lcoremessaging -ldwmapi -ld3d11 -ld2d1 -ldwrite -lgdi32 -lshell32 -lshlwapi -lpropsys -liphlpapi -lbthprops -lcfgmgr32 -lpowrprof -lwlanapi -lwtsapi32 -ldxgi -lsecur32 -lshcore -lcomctl32 -luxtheme -luuid -ldelayimp -Wl,--delayload=ole32.dll -Wl,--delayload=oleaut32.dll -Wl,--delayload=coremessaging.dll -Wl,--delayload=d3d11.dll -Wl,--delayload=dxgi.dll -Wl,--delayload=d2d1.dll -Wl,--delayload=dwrite.dll -Wl,--delayload=shell32.dll -Wl,--delayload=shlwapi.dll -Wl,--delayload=propsys.dll -Wl,--delayload=iphlpapi.dll -Wl,--delayload=bthprops.cpl -Wl,--delayload=cfgmgr32.dll -Wl,--delayload=powrprof.dll -Wl,--delayload=wlanapi.dll -Wl,--delayload=wtsapi32.dll -Wl,--delayload=secur32.dll -Wl,--delayload=api-ms-win-shcore-stream-winrt-l1-1-0.dll -Wl,--delayload=dwmapi.dll -Wl,--delayload=uxtheme.dll -Wl,--delayload=shcore.dll
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MacUI

*Leia em português mais abaixo.*

Turns Windows 11 into a macOS-style environment, in light and dark modes.

* **Menu bar** with the name of the active app, working menus and indicators, on every
  monitor.
* **Dynamic island** in the middle of the menu bar: what is playing, with artwork, a
  wave and playback controls, the volume when you press the volume keys, and short notices:
  Bluetooth devices (with battery), charger and low battery, USB drives, Wi-Fi and sound
  output. App notifications too, if you accept: they are off until then.
* Glass **Dock** with magnification, indicators and context menus. Drag the icons to
  reorder them, see live previews of an app's windows, drop files on an app or on the
  Recycle Bin, and see how many notifications each app has (only if you accept them).
* Its own **Start menu**: pinned apps, all apps, recent files, and search for apps,
  settings and files, with calculations and unit conversions. Opens with the Windows key,
  above the Dock.
* **Control Center**: Wi-Fi, Bluetooth, airplane mode, do not disturb, dark mode,
  brightness, sound, audio output and media playback. The sound page has a volume for each app,
  and a new Wi-Fi network that only needs a password is joined right there.
* **Hot corners** (off until you choose an action) and, if you prefer, the Windows **accent
  color** instead of blue.
* **Battery level of Bluetooth devices**: mouse, headphones, keyboard and others, each
  with its own icon and a charge ring.
* Glass **context menus** across the system, including File Explorer.
* Finder-style **File Explorer**: single toolbar, tabs, sidebar and blue folders. **Space**
  previews the selected picture, PDF or text file.
* **Red, yellow and green buttons** on windows.
* Weather (click it for the next days) and calendar **widgets**, a volume indicator and an
  *About Windows* window.
* The MacUI glass on the Windows **notifications, calendar, Project and Cast** panels.
* Right-click a recent file to copy, cut, share, compress, or send it to the Recycle Bin.

When disabled, the mod restores the taskbar, the theme and the wallpaper.

Requires Windows 11 22H2 or later. The mod is not affiliated with Apple or Microsoft.

**Language:** the interface follows the Windows display language. It is in Portuguese
when Windows is in Portuguese, in Spanish when it is in Spanish, and in English for all other
languages.

## Tips

* **Dark mode:** Control Center > *Dark Mode*, or the *Appearance* option. Its schedule
  follows the real sunrise and sunset when the weather widget is on.
* **Search:** press the Windows key and type, or Win+S to search from the center of the
  screen. Try `200 + 10%` or `10 km in miles` (Enter copies the result). Acronyms work, a typo
  is forgiven, and the apps you open most come first.
* **Control Center:** Win+A or its icon in the menu bar.
* **Volume per app:** the sound page lists the apps with sound open. Click an app's icon to
  mute only that app.
* **New Wi-Fi network:** click it and type the password. Company networks and networks with a
  sign-in page open the Windows panel.
* **Hot corners:** in the options, choose what happens when the mouse reaches each corner of a
  screen: Start, search, Control Center, notifications, show the desktop, Task View or lock.
  Nothing happens in full screen or while you are dragging.
* **Dock:** drag an icon to move it, or away from the Dock to remove it (Esc cancels; the
  Windows taskbar is not changed). Rest the mouse on an open app to see its windows, and
  click one or close it with **×**. Drop a file on an app to open it there, or on the
  Recycle Bin: only what can be recovered goes there.
* **Several monitors:** menus, Control Center and Start open on the screen you are using.
  There is one Dock: rest the mouse on the bottom edge of another screen to bring it there.
* **Space preview:** select a file in File Explorer and press **Space**; **Space** or **Esc**
  closes. The arrows change files and the wheel scrolls text or turns PDF pages. While you
  type, Space just types.
* **System tray:** Windows logo > *Show Taskbar*.
* **File Explorer:** Ctrl+L edits the path, Ctrl+F searches and Ctrl+T opens a tab.
* **Dynamic island:** click it, or rest the mouse on it, to see the controls. The options
  *Dynamic island* and *Keep the island visible at rest* turn it off or keep it in sight.
* **Island notices:** each kind has its own option. Nothing is announced when the mod starts
  or right after sleep. In full screen and on the lock screen they are dropped, except low
  battery, which waits. *MacUI brightness indicator* is off by default, because Windows also
  shows its own for the brightness keys.
* **Notifications in the island:** accept the one-time invitation, or use *Island:
  notifications*. Click one to open the app; **×** dismisses only that one. Nothing is shown
  in full screen, on the lock screen or with Do Not Disturb; it stays in the Windows
  notification center. You can hide their content and, as an experiment, hide the Windows
  pop-up.

## Limitations

* Apps that draw their own title bar (Chrome, Edge, Claude, VS Code) get the colored
  buttons on the right, in place of the original ones.
* While an app running as administrator is in the foreground, the Windows key opens the
  original Start menu. In that case, the Dock moves out of the way.
* Windows of apps running as administrator may keep the original buttons: Windows does
  not let other programs act on them.
* With several monitors, the island, the widgets and the volume indicator stay on the
  primary one. The island is part of the menu bar, and shows the music of apps that appear in
  the Windows media controls.
* The Space preview works in File Explorer windows only, not on the desktop or in open and
  save dialogs, and not for video, music, Office documents or files inside a ZIP or a phone.
* File search uses the Windows index: folders outside it do not show up.
* If an app does not work well with the mod, add it to the exclusion list, in the
  *Advanced* tab, and to *Apps with their own title bar that keep the original buttons*.

## Privacy

The weather widget gets the forecast from open-meteo.com. To find where you are, it uses
the Windows location, when that is on, or your internet address, looked up at
bigdatacloud.net; with a city set in the options, only the city name is sent. The same
request brings the next days and the sunrise and sunset times, which are kept on the computer
for dark mode. To order the search, MacUI counts how often each app was opened from Start and
the Dock: only the app identity and the count, kept on the computer and never sent; nothing
you type is stored, and turning off app launch tracking in Windows stops and erases it.
Calculations are done on the computer. *Search the
web*, in the Start menu, opens a Google search for the typed text in the browser, and only
when you choose that option. Once a day, MacUI asks GitHub (api.github.com) for the number
of its latest version, sending nothing beyond the request itself; GitHub sees your internet
address, as any site does, and the option *Tell me when there is a new version* turns this
off. For the dynamic island, the title, artist and artwork of what is playing are read and
only shown on screen. For its notices, the island also reads the names and battery of paired
Bluetooth devices (without searching for new ones), the Wi-Fi network name, the sound output
name and the label of removable drives, only to show them: they are not stored, logged or
sent. Only if you accept the invitation or turn the option on, MacUI reads your Windows
notifications (app, title and text, which may include personal messages) to show them in the
island: they are wiped from its memory when the notice leaves, never written to disk or logs,
and never sent. With notifications accepted, the Dock counts them per app: only the number and
which app, in memory. The window previews are live images drawn by Windows itself; MacUI
does not read, copy or store what they show. Files dropped on the Dock are only handed to
the app or to the Recycle Bin. The Space preview reads the selected file only to show it:
nothing of it is kept, logged, run or sent. For the volume of each app, MacUI reads which
programs have sound open, only to show them. A Wi-Fi password typed in the Wi-Fi panel goes
straight to Windows: MacUI does not store, log or copy it, and erases it from its memory as soon
as Windows has it. Windows saves the network only if the connection works, as a network added in
its own panel: with the password encrypted, for every account on the computer when the account is
allowed to, and it can be seen and removed later in Settings > Network & internet > Wi-Fi >
Manage known networks. No other data leaves the computer.

---

# MacUI em português

Transforma o Windows 11 em um ambiente no estilo macOS, nos modos claro e escuro.

* **Barra de menus** com o nome do app ativo, menus funcionais e indicadores, em todos os
  monitores.
* **Ilha dinâmica** no meio da barra: a música em reprodução, com capa, onda e controles,
  o volume quando você usa as teclas de volume e avisos curtos: aparelhos Bluetooth (com a
  bateria), carregador e bateria fraca, unidades USB, Wi-Fi e saída de som. Também as
  notificações dos apps, se você aceitar: até lá, ficam desligadas.
* **Dock** de vidro com ampliação, indicadores e menus de contexto. Arraste os ícones
  para mudar a ordem, veja prévias ao vivo das janelas de um app, solte arquivos em um
  app ou na Lixeira e veja quantas notificações cada app tem (só se você as aceitar).
* **Menu Iniciar** próprio: fixados, todos os apps, recentes e busca de apps,
  ajustes e arquivos, com contas e conversões. Abre com a tecla Windows, acima do Dock.
* **Central de Controle**: Wi-Fi, Bluetooth, modo avião, não perturbe, modo escuro,
  brilho, som, saída de áudio e mídia em reprodução. A página de som tem um volume para cada
  app, e uma rede Wi-Fi nova que só pede senha é conectada ali mesmo.
* **Cantos ativos** (desligados até você escolher uma ação) e, se preferir, a **cor de
  destaque** do Windows no lugar do azul.
* **Bateria dos dispositivos Bluetooth**: mouse, fones, teclado e outros, cada um com
  seu ícone e um anel com a carga.
* **Menus de contexto** de vidro em todo o sistema, inclusive no Explorador.
* **Explorador de Arquivos** no estilo Finder: barra única, abas, barra lateral e
  pastas azuis. **Espaço** abre uma prévia da imagem, do PDF ou do texto selecionado.
* **Botões vermelho, amarelo e verde** nas janelas.
* **Widgets** de clima (um clique mostra os próximos dias) e calendário, indicador de volume e
  *Sobre o Windows*.
* O vidro do MacUI nos painéis de **notificações, calendário, Projetar e Transmitir** do
  Windows.
* Com o botão direito em um arquivo recente: copiar, recortar, compartilhar, compactar ou
  mandar para a Lixeira.

Ao ser desativado, o mod restaura a barra de tarefas, o tema e o papel de parede.

Requer o Windows 11 22H2 ou mais recente. O mod não tem vínculo com a Apple nem com a
Microsoft.

**Idioma:** a interface acompanha o idioma do Windows. Fica em português quando o Windows
está em português, em espanhol quando está em espanhol e em inglês nos demais.

## Dicas

* **Modo escuro:** Central de Controle > *Modo Escuro*, ou a opção *Aparência*. No horário,
  com o widget de clima ligado, ele segue o nascer e o pôr do sol de verdade.
* **Buscar:** tecla Windows e digite, ou Win+S para a busca no centro da tela. Experimente
  `200 + 10%` ou `10 km em milhas` (Enter copia o resultado). Siglas funcionam, um erro de
  digitação é perdoado e os apps que você mais abre vêm primeiro.
* **Central de Controle:** Win+A ou o ícone na barra de menus.
* **Volume por app:** a página de som lista os apps com som aberto. Um clique no ícone de um
  app silencia só ele.
* **Rede Wi-Fi nova:** clique nela e digite a senha. Redes de empresa e redes com página de
  entrada abrem o painel do Windows.
* **Cantos ativos:** nas opções, escolha o que acontece quando o mouse chega a cada canto de
  uma tela: Iniciar, busca, Central de Controle, notificações, mostrar a área de trabalho,
  Visão de Tarefas ou bloquear. Em tela cheia e durante um arraste, nada acontece.
* **Dock:** arraste um ícone para mudá-lo de lugar, ou para longe do Dock para removê-lo
  (Esc cancela; a barra de tarefas do Windows não muda). Deixe o mouse parado sobre um app
  aberto para ver as janelas dele, e clique em uma ou feche no **×**. Solte um arquivo em um
  app para abri-lo nele, ou na Lixeira: só vai para lá o que puder ser recuperado.
* **Vários monitores:** menus, Central e Iniciar abrem na tela em que você está. O Dock é um
  só: deixe o mouse um instante na borda de baixo de outra tela para levá-lo até ela.
* **Prévia com o Espaço:** selecione um arquivo no Explorador e aperte **Espaço**;
  **Espaço** ou **Esc** fecham. As setas trocam de arquivo e a roda do mouse rola o texto ou
  passa as páginas do PDF. Enquanto você digita, o Espaço só escreve.
* **Bandeja do sistema:** logo do Windows > *Mostrar Barra de Tarefas*.
* **Explorador:** Ctrl+L edita o caminho, Ctrl+F busca e Ctrl+T abre uma aba.
* **Ilha dinâmica:** clique nela, ou deixe o mouse parado sobre ela, para ver os controles.
  As opções *Ilha dinâmica* e *Manter a ilha à vista em repouso* a desligam ou a deixam
  sempre à vista.
* **Avisos da ilha:** cada tipo tem sua opção. Nada é anunciado na partida do mod nem logo
  depois do repouso. Em tela cheia e na tela bloqueada eles se perdem, menos o de bateria
  fraca, que espera. O *Indicador de brilho do MacUI* vem desligado, porque o Windows também
  mostra o dele para as teclas de brilho.
* **Notificações na ilha:** aceite o convite, que aparece uma vez, ou use *Ilha:
  notificações*. Um clique abre o app; o **×** dispensa só aquela. Em tela cheia, na tela
  bloqueada e com o Não Perturbe nada é mostrado, e tudo fica na central do Windows. Dá para
  esconder o conteúdo e, de forma experimental, ocultar o aviso do Windows.

## Limitações

* Apps que desenham a própria barra de título (Chrome, Edge, Claude, VS Code)
  recebem os botões coloridos à direita, no lugar dos originais.
* Com um app executado como administrador em primeiro plano, a tecla Windows abre o
  Iniciar original. Nesse caso, o Dock sai da frente.
* Janelas de apps executados como administrador podem manter os botões originais: o
  Windows não deixa outros programas agirem sobre elas.
* Com vários monitores, a ilha, os widgets e o indicador de volume ficam na tela principal.
  A ilha faz parte da barra, e mostra a música dos apps que aparecem nos controles de mídia
  do Windows.
* A prévia com o Espaço vale só nas janelas do Explorador: não na área de trabalho nem nas
  janelas de abrir e salvar, e não para vídeo, música, documentos do Office ou arquivos dentro
  de um ZIP ou de um celular.
* A busca de arquivos usa o índice do Windows: pastas fora dele não aparecem.
* Se algum app não se adaptar bem, inclua-o na lista de exclusão, na aba *Avançado*, e
  em *Apps com barra própria que mantêm os botões originais*.

## Privacidade

O widget de clima busca a previsão no open-meteo.com. Para saber onde você está, usa a
localização do Windows, quando ligada, ou o seu endereço de internet, consultado no
bigdatacloud.net; com uma cidade informada nas opções, envia somente o nome dela. Do mesmo
pedido vêm os próximos dias e o nascer e o pôr do sol, cujos horários ficam guardados no
computador para o modo escuro. Para ordenar a busca, o MacUI conta quantas vezes cada app foi
aberto pelo Iniciar e pelo Dock: só o identificador do app e a contagem, guardados no
computador e nunca enviados; nada do que você digita é guardado, e desligar no Windows o
rastreamento de abertura de apps para a contagem e a apaga. As contas são feitas no próprio
computador. *Buscar
na Web*, no menu Iniciar, abre no navegador uma pesquisa do Google com o texto digitado, e
só quando você escolhe essa opção. Uma vez por dia, o MacUI pergunta ao GitHub
(api.github.com) o número da versão mais recente, sem enviar nada além da própria consulta;
o GitHub vê o seu endereço de internet, como qualquer site, e a opção *Avisar quando houver
versão nova* desliga isso. Para a ilha dinâmica, o título, o artista e a capa do que está
tocando são lidos e só mostrados na tela. Para os avisos, a ilha lê também o nome e a
bateria dos aparelhos Bluetooth pareados (sem procurar aparelhos novos), o nome da rede
Wi-Fi, o da saída de som e o rótulo das unidades removíveis, só para mostrá-los: nada disso é
guardado, registrado ou enviado. Só se você aceitar o convite ou ligar a opção, o MacUI lê as
notificações do Windows (app, título e texto, que podem ter mensagens pessoais) para mostrá-las
na ilha: elas são apagadas da memória dele quando o aviso sai, nunca vão para arquivos ou
registros e nunca são enviadas. Com as notificações aceitas, o Dock as conta por app:
só o número e de qual app são, na memória. As prévias das janelas são imagens ao vivo
desenhadas pelo próprio Windows; o MacUI não lê, copia nem guarda o que elas mostram. Os
arquivos soltos no Dock só são entregues ao app ou à Lixeira. A prévia com o Espaço lê o
arquivo selecionado só para mostrá-lo: nada dele é guardado, registrado, executado nem
enviado. Para o volume de cada app, o MacUI lê quais programas têm som aberto, só para
mostrá-los. A senha digitada no painel de Wi-Fi vai direto para o Windows: o MacUI não a
guarda, não a registra e não a copia, e a apaga da memória dele assim que o Windows a recebe.
O Windows só guarda a rede se a conexão der certo, como uma rede adicionada pelo painel dele:
com a senha cifrada, para todas as contas do computador quando a conta pode fazer isso, e ela
pode ser vista e removida depois em Configurações > Rede e Internet > Wi-Fi > Gerenciar redes
conhecidas. Nenhum outro dado sai do computador.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- appearance: windows
  $name: Appearance
  $name:pt-BR: Aparência
  $name:es-ES: Apariencia
  $description: >-
    Dark mode can also be toggled in the Control Center. The schedule follows the real sunrise
    and sunset when the weather widget is on; without it, or while those times are unknown,
    6 AM and 6 PM
  $description:pt-BR: >-
    O modo escuro também pode ser alternado na Central de Controle. O horário segue o nascer e
    o pôr do sol de verdade com o widget de clima ligado; sem ele, ou sem esses horários, 6h e 18h
  $description:es-ES: >-
    El modo oscuro también se puede alternar en el Centro de control. El horario sigue el amanecer y
    el atardecer reales con el widget del tiempo activado; sin él, o sin esas horas, 6:00 y 18:00
  $options:
  - windows: Follow Windows
  - light: Always light
  - dark: Always dark
  - schedule: Light by day and dark at night
  $options:pt-BR:
  - windows: Seguir o Windows
  - light: Sempre clara
  - dark: Sempre escura
  - schedule: Clara de dia e escura à noite
  $options:es-ES:
  - windows: Seguir Windows
  - light: Siempre clara
  - dark: Siempre oscura
  - schedule: Clara de día y oscura de noche
- accentColor: blue
  $name: Accent color
  $name:pt-BR: Cor de destaque
  $name:es-ES: Color de énfasis
  $description: >-
    Color of switches, the selected item and links. The Windows color is made darker or lighter
    when needed, so that text stays readable
  $description:pt-BR: >-
    Cor das chaves, do item selecionado e dos links. A cor do Windows é escurecida ou clareada
    quando preciso, para o texto continuar legível
  $description:es-ES: >-
    Color de los interruptores, el elemento seleccionado y los enlaces. El color de Windows se
    oscurece o se aclara cuando hace falta, para que el texto siga siendo legible
  $options:
  - blue: MacUI blue
  - windows: Windows accent color
  $options:pt-BR:
  - blue: Azul do MacUI
  - windows: Cor de destaque do Windows
  $options:es-ES:
  - blue: Azul de MacUI
  - windows: Color de énfasis de Windows
- wallpaper: bloom
  $name: Wallpaper
  $name:pt-BR: Papel de parede
  $name:es-ES: Fondo de pantalla
  $description: >-
    "bloom" uses the Windows 11 Bloom and follows the light or dark mode. Enter the path
    of an image to use another one, or leave it empty to keep the current wallpaper
  $description:pt-BR: >-
    "bloom" usa o Bloom do Windows 11 e acompanha o modo claro ou escuro. Informe o
    caminho de uma imagem para usar outra, ou deixe vazio para não alterar
  $description:es-ES: >-
    "bloom" usa el Bloom de Windows 11 y acompaña el modo claro u oscuro. Indica la ruta de una
    imagen para usar otra, o déjalo vacío para no cambiarlo
- font: ""
  $name: Font
  $name:pt-BR: Fonte
  $name:es-ES: Fuente
  $description: >-
    When empty, uses SF Pro or Inter, if installed, or Segoe UI Variable
  $description:pt-BR: >-
    Vazio usa SF Pro ou Inter, se instaladas, ou Segoe UI Variable
  $description:es-ES: >-
    Vacío usa SF Pro o Inter, si están instaladas, o Segoe UI Variable
- hideTaskbar: true
  $name: Hide the Windows taskbar
  $name:pt-BR: Ocultar a barra de tarefas do Windows
  $name:es-ES: Ocultar la barra de tareas de Windows
- menuBar: true
  $name: Menu bar
  $name:pt-BR: Barra de menus
  $name:es-ES: Barra de menús
- menuBarAllScreens: true
  $name: Menu bar on all screens
  $name:pt-BR: Barra de menus em todas as telas
  $name:es-ES: Barra de menús en todas las pantallas
  $description: With more than one monitor. Turned off, only the main screen has a bar
  $description:pt-BR: Com mais de um monitor. Desligada, só a tela principal tem barra
  $description:es-ES: Con más de un monitor. Desactivada, solo la pantalla principal tiene barra
- menuBarHeight: 34
  $name: Menu bar height
  $name:pt-BR: Altura da barra de menus
  $name:es-ES: Altura de la barra de menús
- batteryPercentage: false
  $name: Show the battery percentage
  $name:pt-BR: Mostrar a porcentagem da bateria
  $name:es-ES: Mostrar el porcentaje de la batería
- updateCheck: true
  $name: Tell me when there is a new version
  $name:pt-BR: Avisar quando houver versão nova
  $name:es-ES: Avisar cuando haya una versión nueva
  $description: >-
    Once a day, asks GitHub for the number of the latest MacUI version. The Windows logo
    menu then offers its page; nothing is downloaded or installed by itself
  $description:pt-BR: >-
    Uma vez por dia, pergunta ao GitHub o número da versão mais recente do MacUI. O menu do
    logo do Windows passa a oferecer a página dela; nada é baixado nem instalado sozinho
  $description:es-ES: >-
    Una vez al día, pregunta a GitHub el número de la versión más reciente de MacUI. El menú del
    logotipo de Windows pasa a ofrecer su página; no se descarga ni se instala nada por sí solo
- startMenu: true
  $name: MacUI Start menu
  $name:pt-BR: Menu Iniciar do MacUI
  $name:es-ES: Menú Inicio de MacUI
  $description: Replaces the Start menu opened by the Windows key and the Dock
  $description:pt-BR: Substitui o menu Iniciar aberto pela tecla Windows e pelo Dock
  $description:es-ES: Sustituye al menú Inicio que abren la tecla Windows y el Dock
- volumeIndicator: true
  $name: MacUI volume indicator
  $name:pt-BR: Indicador de volume do MacUI
  $name:es-ES: Indicador de volumen de MacUI
- island: true
  $name: Dynamic island
  $name:pt-BR: Ilha dinâmica
  $name:es-ES: Isla dinámica
  $description: >-
    A black capsule in the middle of the menu bar that shows the music playing, with its
    controls, and the volume (when the MacUI volume indicator is on). It needs the menu bar:
    without it, there is no island and the volume indicator appears as before
  $description:pt-BR: >-
    Uma cápsula preta no meio da barra de menus que mostra a música que está tocando, com
    os controles, e o volume (com o indicador de volume do MacUI ligado). Precisa da barra
    de menus: sem ela, não há ilha e o indicador de volume aparece como antes
  $description:es-ES: >-
    Una cápsula negra en el centro de la barra de menús que muestra la música que suena, con sus
    controles, y el volumen (con el indicador de volumen de MacUI activado). Necesita la barra de
    menús: sin ella no hay isla y el indicador de volumen aparece como antes
- islandAlways: false
  $name: Keep the island visible at rest
  $name:pt-BR: Manter a ilha à vista em repouso
  $name:es-ES: Mantener la isla a la vista en reposo
  $description: When off, the island only appears when there is something to show
  $description:pt-BR: Desligada, a ilha só aparece quando há algo para mostrar
  $description:es-ES: Desactivada, la isla solo aparece cuando hay algo que mostrar
- islandBluetooth: true
  $name: "Island: Bluetooth devices"
  $name:pt-BR: "Ilha: aparelhos Bluetooth"
  $name:es-ES: "Isla: dispositivos Bluetooth"
  $description: A notice when a paired device connects, with its battery, or disconnects
  $description:pt-BR: Um aviso quando um aparelho pareado conecta, com a bateria dele, ou desconecta
  $description:es-ES: Un aviso cuando un dispositivo emparejado se conecta, con su batería, o se desconecta
- islandPower: true
  $name: "Island: charger and low battery"
  $name:pt-BR: "Ilha: carregador e bateria fraca"
  $name:es-ES: "Isla: cargador y batería baja"
  $description: A notice when the charger is plugged in or out, and at 20% and 10% of battery
  $description:pt-BR: Um aviso ao ligar ou desligar o carregador, e com 20% e 10% de bateria
  $description:es-ES: Un aviso al conectar o desconectar el cargador, y con el 20 % y el 10 % de batería
- islandConnections: true
  $name: "Island: USB drives, Wi-Fi and sound output"
  $name:pt-BR: "Ilha: unidades USB, Wi-Fi e saída de som"
  $name:es-ES: "Isla: unidades USB, Wi-Fi y salida de sonido"
  $description: A short notice when a USB drive is plugged in, Wi-Fi connects or drops, or the sound output changes
  $description:pt-BR: Um aviso curto quando uma unidade USB é ligada, o Wi-Fi conecta ou cai, ou a saída de som muda
  $description:es-ES: Un aviso breve cuando se conecta una unidad USB, el Wi-Fi se conecta o se cae, o cambia la salida de sonido
- islandNotifications: invite
  $name: "Island: notifications"
  $name:pt-BR: "Ilha: notificações"
  $name:es-ES: "Isla: notificaciones"
  $description: >-
    Shows app notifications in the island. To do that, MacUI reads the app, title and text of
    your Windows notifications; they are only shown on screen, never stored or sent. With
    "Ask once", they stay off until you accept the invitation the island shows one time
  $description:pt-BR: >-
    Mostra as notificações dos apps na ilha. Para isso, o MacUI lê o app, o título e o texto
    das notificações do Windows; eles só aparecem na tela, sem serem guardados nem enviados.
    Em "Perguntar uma vez", ficam desligadas até você aceitar o convite que a ilha mostra
  $description:es-ES: >-
    Muestra en la isla las notificaciones de las apps. Para eso, MacUI lee la app, el título y el
    texto de tus notificaciones de Windows; solo aparecen en pantalla, nunca se guardan ni se
    envían. Con "Preguntar una vez", quedan desactivadas hasta que aceptes la invitación que la
    isla muestra una sola vez
  $options:
  - invite: Ask once (off until you accept)
  - "on": "On"
  - "off": "Off"
  $options:pt-BR:
  - invite: Perguntar uma vez (desligadas até você aceitar)
  - "on": Ligadas
  - "off": Desligadas
  $options:es-ES:
  - invite: Preguntar una vez (desactivadas hasta que aceptes)
  - "on": Activadas
  - "off": Desactivadas
- islandHideContent: false
  $name: "Island: hide the content of notifications"
  $name:pt-BR: "Ilha: esconder o conteúdo das notificações"
  $name:es-ES: "Isla: ocultar el contenido de las notificaciones"
  $description: The notice shows only which app it is from, without title or text
  $description:pt-BR: O aviso mostra só de que app é, sem título nem texto
  $description:es-ES: El aviso muestra solo de qué app es, sin título ni texto
- islandHideWindowsToast: false
  $name: "Island: hide the Windows pop-up (experimental)"
  $name:pt-BR: "Ilha: ocultar o aviso do Windows (experimental)"
  $name:es-ES: "Isla: ocultar el aviso de Windows (experimental)"
  $description: >-
    Hides the corner pop-up while the island is showing the same notification. Pop-ups with
    buttons or reply fields are never hidden. It may flash before hiding, and if anything goes
    wrong the Windows pop-up simply shows up
  $description:pt-BR: >-
    Esconde o aviso do canto da tela enquanto a ilha mostra a mesma notificação. Avisos com
    botões ou campo de resposta nunca são escondidos. Ele pode piscar antes de sumir e, se algo
    der errado, o aviso do Windows aparece normalmente
  $description:es-ES: >-
    Oculta el aviso de la esquina mientras la isla muestra la misma notificación. Los avisos con
    botones o campo de respuesta nunca se ocultan. Puede parpadear antes de desaparecer y, si algo
    sale mal, el aviso de Windows aparece con normalidad
- brightnessIndicator: false
  $name: MacUI brightness indicator
  $name:pt-BR: Indicador de brilho do MacUI
  $name:es-ES: Indicador de brillo de MacUI
  $description: >-
    Shows the screen brightness in the island (or, without it, where the volume indicator
    appears). Off by default because Windows also shows its own indicator for the brightness
    keys, and MacUI cannot hide it: with this on, you see both
  $description:pt-BR: >-
    Mostra o brilho da tela na ilha (ou, sem ela, onde aparece o indicador de volume). Vem
    desligado porque o Windows também mostra o indicador dele para as teclas de brilho, e o
    MacUI não consegue escondê-lo: ligado, aparecem os dois
  $description:es-ES: >-
    Muestra el brillo de la pantalla en la isla (o, sin ella, donde aparece el indicador de
    volumen). Viene desactivado porque Windows también muestra su indicador para las teclas de
    brillo, y MacUI no puede ocultarlo: activado, se ven los dos
- windowsPanels: true
  $name: MacUI look on the Windows panels
  $name:pt-BR: Visual do MacUI nos painéis do Windows
  $name:es-ES: Aspecto de MacUI en los paneles de Windows
  $description: Notifications, calendar, Project (Win+P) and Cast (Win+K)
  $description:pt-BR: Notificações, calendário, Projetar (Win+P) e Transmitir (Win+K)
  $description:es-ES: Notificaciones, calendario, Proyectar (Win+P) y Transmitir (Win+K)
- dock: true
  $name: Dock
  $name:pt-BR: Dock
  $name:es-ES: Dock
- dockBehavior: autohide
  $name: Dock behavior
  $name:pt-BR: Comportamento do Dock
  $name:es-ES: Comportamiento del Dock
  $options:
  - autohide: Hidden, appears when the mouse is at the bottom edge of the screen
  - smart: Hide when a window takes its place
  - always: Always visible, without covering maximized windows
  $options:pt-BR:
  - autohide: Oculto, aparece com o mouse na borda inferior da tela
  - smart: Ocultar quando uma janela ocupar o lugar dele
  - always: Sempre visível, sem cobrir janelas maximizadas
  $options:es-ES:
  - autohide: Oculto, aparece con el ratón en el borde inferior de la pantalla
  - smart: Ocultar cuando una ventana ocupe su lugar
  - always: Siempre visible, sin tapar las ventanas maximizadas
- dockFollowsMouse: true
  $name: Move the Dock to the screen with the mouse
  $name:pt-BR: Levar o Dock para a tela do mouse
  $name:es-ES: Llevar el Dock a la pantalla del ratón
  $description: >-
    With more than one monitor, rest the mouse at the bottom edge of another screen to bring the
    Dock there. Turned off, the Dock stays on the main screen
  $description:pt-BR: >-
    Com mais de um monitor, pare o mouse na borda de baixo de outra tela para levar o Dock até
    ela. Desligada, o Dock fica na tela principal
  $description:es-ES: >-
    Con más de un monitor, detén el ratón en el borde inferior de otra pantalla para llevar el
    Dock hasta ella. Desactivado, el Dock se queda en la pantalla principal
- dockSize: 40
  $name: Dock icon size
  $name:pt-BR: Tamanho dos ícones do Dock
  $name:es-ES: Tamaño de los iconos del Dock
- dockMagnification: 135
  $name: Dock magnification (%)
  $name:pt-BR: Ampliação do Dock (%)
  $name:es-ES: Ampliación del Dock (%)
  $description: 100 disables magnification
  $description:pt-BR: 100 desativa a ampliação
  $description:es-ES: 100 desactiva la ampliación
- dockIndicators: true
  $name: Open app indicator
  $name:pt-BR: Indicador de apps abertos
  $name:es-ES: Indicador de apps abiertas
- dockRunningApps: true
  $name: Show open apps that are not pinned
  $name:pt-BR: Mostrar apps abertos que não estão fixados
  $name:es-ES: Mostrar las apps abiertas que no están fijadas
- dockTaskbarPins: true
  $name: Include the apps pinned to the taskbar
  $name:pt-BR: Incluir os apps fixados na barra de tarefas
  $name:es-ES: Incluir las apps fijadas en la barra de tareas
- dockPreviews: true
  $name: Window previews in the Dock
  $name:pt-BR: Prévias das janelas no Dock
  $name:es-ES: Vistas previas de las ventanas en el Dock
  $description: >-
    Rest the mouse on an open app to see its windows. Click one to bring it forward, or
    close it with ×
  $description:pt-BR: >-
    Deixe o mouse parado sobre um app aberto para ver as janelas dele. Clique em uma para
    trazê-la para a frente, ou feche no ×
  $description:es-ES: >-
    Detén el ratón sobre una app abierta para ver sus ventanas. Haz clic en una para traerla al
    frente, o ciérrala con ×
- dockBadges: true
  $name: Notification count in the Dock
  $name:pt-BR: Número de notificações no Dock
  $name:es-ES: Número de notificaciones en el Dock
  $description: >-
    Only after you accept notifications in the island. Only the count per app is kept, and
    only in memory
  $description:pt-BR: >-
    Só depois de você aceitar as notificações na ilha. Guarda apenas a contagem por app, e
    só na memória
  $description:es-ES: >-
    Solo después de que aceptes las notificaciones en la isla. Solo se guarda la cuenta por app,
    y solo en la memoria
- dockExtraApps: [start]
  $name: Dock apps besides the taskbar ones
  $name:pt-BR: Apps do Dock além dos da barra de tarefas
  $name:es-ES: Apps del Dock además de las de la barra de tareas
  $description: >-
    They come before the apps pinned to the taskbar. Ready-made names: start, explorer,
    edge, word, excel, copilot, store, settings, terminal, photos. Also accepts the path
    of a program or an AppUserModelID. Apps that are not installed are ignored
  $description:pt-BR: >-
    Aparecem antes dos apps fixados na barra de tarefas. Nomes prontos: start, explorer,
    edge, word, excel, copilot, store, settings, terminal, photos. Também aceita o caminho
    de um programa ou um AppUserModelID. Apps não instalados são ignorados
  $description:es-ES: >-
    Aparecen antes de las apps fijadas en la barra de tareas. Nombres listos: start, explorer,
    edge, word, excel, copilot, store, settings, terminal, photos. También admite la ruta de un
    programa o un AppUserModelID. Las apps no instaladas se ignoran
- cornerTopLeft: none
  $name: Top left corner
  $name:pt-BR: Canto superior esquerdo
  $name:es-ES: Esquina superior izquierda
  $description: >-
    What happens when the mouse rests in this corner of a screen. Nothing happens over a
    full-screen app or while a mouse button is held down
  $description:pt-BR: >-
    O que acontece quando o mouse para neste canto de uma tela. Nada acontece sobre um app em
    tela cheia nem com um botão do mouse apertado
  $description:es-ES: >-
    Qué pasa cuando el ratón se detiene en esta esquina de una pantalla. No pasa nada sobre una
    app a pantalla completa ni con un botón del ratón pulsado
  $options:
  - none: Nothing
  - start: Start menu
  - search: Search
  - control: Control Center
  - notifications: Notifications
  - desktop: Show the desktop
  - taskview: Task View
  - lock: Lock the screen
  $options:pt-BR:
  - none: Nada
  - start: Menu Iniciar
  - search: Busca
  - control: Central de Controle
  - notifications: Notificações
  - desktop: Mostrar a área de trabalho
  - taskview: Visão de Tarefas
  - lock: Bloquear a tela
  $options:es-ES:
  - none: Nada
  - start: Menú Inicio
  - search: Búsqueda
  - control: Centro de control
  - notifications: Notificaciones
  - desktop: Mostrar el escritorio
  - taskview: Vista de tareas
  - lock: Bloquear la pantalla
- cornerTopRight: none
  $name: Top right corner
  $name:pt-BR: Canto superior direito
  $name:es-ES: Esquina superior derecha
  $options:
  - none: Nothing
  - start: Start menu
  - search: Search
  - control: Control Center
  - notifications: Notifications
  - desktop: Show the desktop
  - taskview: Task View
  - lock: Lock the screen
  $options:pt-BR:
  - none: Nada
  - start: Menu Iniciar
  - search: Busca
  - control: Central de Controle
  - notifications: Notificações
  - desktop: Mostrar a área de trabalho
  - taskview: Visão de Tarefas
  - lock: Bloquear a tela
  $options:es-ES:
  - none: Nada
  - start: Menú Inicio
  - search: Búsqueda
  - control: Centro de control
  - notifications: Notificaciones
  - desktop: Mostrar el escritorio
  - taskview: Vista de tareas
  - lock: Bloquear la pantalla
- cornerBottomLeft: none
  $name: Bottom left corner
  $name:pt-BR: Canto inferior esquerdo
  $name:es-ES: Esquina inferior izquierda
  $options:
  - none: Nothing
  - start: Start menu
  - search: Search
  - control: Control Center
  - notifications: Notifications
  - desktop: Show the desktop
  - taskview: Task View
  - lock: Lock the screen
  $options:pt-BR:
  - none: Nada
  - start: Menu Iniciar
  - search: Busca
  - control: Central de Controle
  - notifications: Notificações
  - desktop: Mostrar a área de trabalho
  - taskview: Visão de Tarefas
  - lock: Bloquear a tela
  $options:es-ES:
  - none: Nada
  - start: Menú Inicio
  - search: Búsqueda
  - control: Centro de control
  - notifications: Notificaciones
  - desktop: Mostrar el escritorio
  - taskview: Vista de tareas
  - lock: Bloquear la pantalla
- cornerBottomRight: none
  $name: Bottom right corner
  $name:pt-BR: Canto inferior direito
  $name:es-ES: Esquina inferior derecha
  $options:
  - none: Nothing
  - start: Start menu
  - search: Search
  - control: Control Center
  - notifications: Notifications
  - desktop: Show the desktop
  - taskview: Task View
  - lock: Lock the screen
  $options:pt-BR:
  - none: Nada
  - start: Menu Iniciar
  - search: Busca
  - control: Central de Controle
  - notifications: Notificações
  - desktop: Mostrar a área de trabalho
  - taskview: Visão de Tarefas
  - lock: Bloquear a tela
  $options:es-ES:
  - none: Nada
  - start: Menú Inicio
  - search: Búsqueda
  - control: Centro de control
  - notifications: Notificaciones
  - desktop: Mostrar el escritorio
  - taskview: Vista de tareas
  - lock: Bloquear la pantalla
- widgetWeather: true
  $name: Weather widget
  $name:pt-BR: Widget de clima
  $name:es-ES: Widget del tiempo
- weatherLocation: ""
  $name: Weather city
  $name:pt-BR: Cidade do clima
  $name:es-ES: Ciudad del tiempo
  $description: >-
    Empty finds where you are: the Windows location, when it is on, or your internet
    address. Type a city name to pin it
  $description:pt-BR: >-
    Vazio descobre onde você está: a localização do Windows, quando ligada, ou o seu
    endereço de internet. Informe o nome de uma cidade para fixá-la
  $description:es-ES: >-
    Vacío averigua dónde estás: la ubicación de Windows, si está activada, o tu dirección de
    internet. Escribe el nombre de una ciudad para fijarla
- widgetCalendar: true
  $name: Calendar widget
  $name:pt-BR: Widget de calendário
  $name:es-ES: Widget de calendario
- windowButtons: true
  $name: Colored window buttons
  $name:pt-BR: Botões coloridos nas janelas
  $name:es-ES: Botones de colores en las ventanas
- buttonsSide: right
  $name: Side of the window buttons
  $name:pt-BR: Lado dos botões das janelas
  $name:es-ES: Lado de los botones de las ventanas
  $description: Right looks the same in every app. Left, as on macOS, moves them in ordinary windows, File Explorer and MacUI's own windows; apps that draw their own title bar (Chrome, Edge, VS Code, Office) keep them on the right
  $description:pt-BR: À direita fica igual em todos os apps. À esquerda, como no macOS, muda nas janelas comuns, no Explorador e nas janelas do MacUI; os apps que desenham a própria barra (Chrome, Edge, VS Code, Office) continuam à direita
  $description:es-ES: A la derecha se ve igual en todas las apps. A la izquierda, como en macOS, cambia en las ventanas comunes, el Explorador y las ventanas de MacUI; las apps que dibujan su propia barra (Chrome, Edge, VS Code, Office) los mantienen a la derecha
  $options:
  - right: Right, the same in every app
  - left: Left, as on macOS
  $options:pt-BR:
  - right: Direita, igual em todos os apps
  - left: Esquerda, como no macOS
  $options:es-ES:
  - right: Derecha, igual en todas las apps
  - left: Izquierda, como en macOS
- appButtons: true
  $name: Colored buttons in apps with their own title bar
  $name:pt-BR: Botões coloridos em apps com barra própria
  $name:es-ES: Botones de colores en las apps con barra propia
  $description: Chrome, Edge, Claude, VS Code and similar apps. Their buttons are always on the right
  $description:pt-BR: Chrome, Edge, Claude, VS Code e semelhantes. Neles os botões ficam sempre à direita
  $description:es-ES: Chrome, Edge, Claude, VS Code y similares. En ellas los botones quedan siempre a la derecha
- appButtonsExclude: [""]
  $name: Apps with their own title bar that keep the original buttons
  $name:pt-BR: Apps com barra própria que mantêm os botões originais
  $name:es-ES: Apps con barra propia que conservan los botones originales
  $description: "Executable name. Example: chrome.exe"
  $description:pt-BR: "Nome do executável. Exemplo: chrome.exe"
  $description:es-ES: "Nombre del ejecutable. Ejemplo: chrome.exe"
- showTitle: true
  $name: Show window titles
  $name:pt-BR: Mostrar o título das janelas
  $name:es-ES: Mostrar el título de las ventanas
- lightColor: F6F7FA
  $name: Title bar color (light)
  $name:pt-BR: Cor da barra de título (claro)
  $name:es-ES: Color de la barra de título (claro)
  $description: Hexadecimal RRGGBB
  $description:pt-BR: Hexadecimal RRGGBB
  $description:es-ES: Hexadecimal RRGGBB
- darkColor: 2B2D32
  $name: Title bar color (dark)
  $name:pt-BR: Cor da barra de título (escuro)
  $name:es-ES: Color de la barra de título (oscuro)
  $description: Hexadecimal RRGGBB
  $description:pt-BR: Hexadecimal RRGGBB
  $description:es-ES: Hexadecimal RRGGBB
- contextMenus: true
  $name: macOS-style context menus
  $name:pt-BR: Menus de contexto no estilo macOS
  $name:es-ES: Menús contextuales al estilo de macOS
- explorer: true
  $name: Finder-style File Explorer
  $name:pt-BR: Explorador de Arquivos no estilo Finder
  $name:es-ES: Explorador de archivos al estilo del Finder
- blueFolders: true
  $name: Blue folders in File Explorer
  $name:pt-BR: Pastas azuis no Explorador
  $name:es-ES: Carpetas azules en el Explorador
- quickLook: true
  $name: Preview files with the Space bar
  $name:pt-BR: Prévia de arquivos com a barra de espaço
  $name:es-ES: Vista previa de archivos con la barra espaciadora
  $description: >-
    In File Explorer, Space shows the selected picture, PDF or text file, and Space or Esc closes
    the preview. Space keeps its usual job while you type
  $description:pt-BR: >-
    No Explorador de Arquivos, Espaço mostra a imagem, o PDF ou o texto selecionado, e Espaço ou
    Esc fecha a prévia. Enquanto você digita, o Espaço continua escrevendo
  $description:es-ES: >-
    En el Explorador de archivos, Espacio muestra la imagen, el PDF o el texto seleccionado, y
    Espacio o Esc cierra la vista previa. Mientras escribes, Espacio sigue escribiendo
- aboutModel: ""
  $name: "About: computer model"
  $name:pt-BR: "Sobre: modelo do computador"
  $name:es-ES: "Acerca de: modelo del equipo"
  $description: When empty, uses the model reported by the manufacturer
  $description:pt-BR: Vazio usa o modelo informado pelo fabricante
  $description:es-ES: Vacío usa el modelo que informa el fabricante
- aboutVersion: ""
  $name: "About: version"
  $name:pt-BR: "Sobre: versão"
  $name:es-ES: "Acerca de: versión"
  $description: When empty, shows the actual Windows version
  $description:pt-BR: Vazio mostra a versão real do Windows
  $description:es-ES: Vacío muestra la versión real de Windows
- aboutTagline: ""
  $name: "About: tagline"
  $name:pt-BR: "Sobre: legenda"
  $name:es-ES: "Acerca de: lema"
  $description: "Leave blank for “Windows 11, macOS style”"
  $description:pt-BR: "Deixe em branco para “Windows 11 no estilo macOS”"
  $description:es-ES: "Déjalo en blanco para “Windows 11 al estilo de macOS”"
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

// O Windhawk inclui windows.h antes do mod, o que gera um aviso inofensivo aqui.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#include <winsock2.h>
#pragma clang diagnostic pop
#include <ws2ipdef.h>

#include <windows.h>
#include <windowsx.h>

#include <appmodel.h>
#include <audiopolicy.h>
#include <bluetoothapis.h>
#include <cfgmgr32.h>
#include <commctrl.h>
#include <d2d1_3.h>
#include <d3d11.h>
#include <dispatcherqueue.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi1_3.h>
#include <endpointvolume.h>
#include <exdisp.h>
#include <iphlpapi.h>
#include <mmdeviceapi.h>
#include <dbt.h>
#include <netlistmgr.h>
#include <powrprof.h>
#include <propsys.h>
#include <propvarutil.h>
#include <shellapi.h>
#include <shldisp.h>
#include <shlguid.h>
#include <shlobj.h>
#include <sddl.h>
#include <shcore.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <structuredquerycondition.h>
#include <tlogstg.h>
#include <uiautomation.h>
#include <uxtheme.h>
#include <wbemidl.h>
#include <wincodec.h>
#include <windows.ui.composition.interop.h>
#include <winioctl.h>
#include <wlanapi.h>
#include <wtsapi32.h>
#ifdef _WIN64
#include <ocidl.h>
#include <xamlom.h>
#endif
#undef GetCurrentTime  // colide com um método dos cabeçalhos do XAML

#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Data.Pdf.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Geolocation.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.h>
#ifdef _WIN64
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace wuc = winrt::Windows::UI::Composition;
namespace wucd = winrt::Windows::UI::Composition::Desktop;
using winrt::com_ptr;
using Rect = D2D1_RECT_F;

// As duas interfaces abaixo não existem nos headers do mingw-w64.
struct ICompDesktopInterop : IUnknown {
    virtual HRESULT __stdcall CreateDesktopWindowTarget(HWND, BOOL, void**) = 0;
    virtual HRESULT __stdcall EnsureOnThread(DWORD) = 0;
};
__CRT_UUID_DECL(ICompDesktopInterop, 0x29E691FA, 0x4567, 0x4DCA, 0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07)

struct IShareInterop : IUnknown {  // IDataTransferManagerInterop
    virtual HRESULT __stdcall GetForWindow(HWND, REFIID, void**) = 0;
    virtual HRESULT __stdcall ShowShareUIForWindow(HWND) = 0;
};
__CRT_UUID_DECL(IShareInterop, 0x3A3DCD6C, 0x3EAB, 0x43DC, 0xBC, 0xDE, 0x45, 0x67, 0x1C, 0xE8, 0x00, 0xC8)

struct ICompSurfaceInterop : IUnknown {
    virtual HRESULT __stdcall BeginDraw(const RECT*, REFIID, void**, POINT*) = 0;
    virtual HRESULT __stdcall EndDraw() = 0;
    virtual HRESULT __stdcall Resize(SIZE) = 0;
    virtual HRESULT __stdcall Scroll(const RECT*, const RECT*, int, int) = 0;
    virtual HRESULT __stdcall ResumeDraw() = 0;
    virtual HRESULT __stdcall SuspendDraw() = 0;
};
__CRT_UUID_DECL(ICompSurfaceInterop, 0xFD04E6E3, 0xFE0C, 0x4C3C, 0xAB, 0x19, 0xA0, 0x76, 0x01, 0xA5, 0x76, 0xEE)

// Interfaces do Windows sem header público.
struct IRadioManager_ : IUnknown {
    virtual HRESULT __stdcall IsRMSupported(DWORD*) = 0;
    virtual HRESULT __stdcall GetUIRadioInstances(IUnknown**) = 0;
    virtual HRESULT __stdcall GetSystemRadioState(int* enabled, int*, int*) = 0;
    virtual HRESULT __stdcall SetSystemRadioState(int enabled) = 0;
};
__CRT_UUID_DECL(IRadioManager_, 0xDB3AFBFB, 0x08E6, 0x46C6, 0xAA, 0x70, 0xBF, 0x9A, 0x34, 0xC3, 0x0A, 0xB7)
static const CLSID kRadioManager = {0x581333F6, 0x28DB, 0x41BE, {0xBC, 0x7A, 0xFF, 0x20, 0x1F, 0x12, 0xF3, 0xF6}};

struct IQuietHours : IUnknown {
    virtual HRESULT __stdcall get_UserSelectedProfile(PWSTR*) = 0;
    virtual HRESULT __stdcall put_UserSelectedProfile(PCWSTR) = 0;
};
__CRT_UUID_DECL(IQuietHours, 0x6BFF4732, 0x81EC, 0x4FFB, 0xAE, 0x67, 0xB6, 0xC1, 0xBC, 0x29, 0x63, 0x1F)
static const CLSID kQuietHours = {0xF53321FA, 0x34F8, 0x4B7F, {0xB9, 0xA3, 0x36, 0x18, 0x77, 0xCB, 0x94, 0xCF}};

// Interpretador das buscas do Windows (structuredquery.h, ausente neste SDK).
struct IQuerySolution_ : IUnknown {
    virtual HRESULT WINAPI MakeNot() = 0;
    virtual HRESULT WINAPI MakeAndOr() = 0;
    virtual HRESULT WINAPI MakeLeaf() = 0;
    virtual HRESULT WINAPI Resolve(ICondition*, int, const SYSTEMTIME*, ICondition**) = 0;
    virtual HRESULT WINAPI GetQuery(ICondition**, IUnknown**) = 0;
};
struct IQueryParser_ : IUnknown {
    virtual HRESULT WINAPI Parse(PCWSTR, IEnumUnknown*, IQuerySolution_**) = 0;
};
struct IQueryParserManager_ : IUnknown {
    virtual HRESULT WINAPI CreateLoadedParser(PCWSTR, LANGID, REFIID, void**) = 0;
    virtual HRESULT WINAPI InitializeOptions(BOOL, BOOL, IQueryParser_*) = 0;
};
__CRT_UUID_DECL(IQueryParser_, 0x2EBDEE67, 0x3505, 0x43F8, 0x99, 0x46, 0xEA, 0x44, 0xAB, 0xC8, 0xE5, 0xB0)
__CRT_UUID_DECL(IQueryParserManager_, 0xA879E3C4, 0xAF77, 0x44FB, 0x8F, 0x37, 0xEB, 0xD1, 0x48, 0x7C, 0xF9, 0x20)
static const CLSID kQueryParserManager = {0x5088B39A, 0x29B4, 0x4D9D, {0x82, 0x45, 0x4E, 0xE2, 0x89, 0x22, 0x2F, 0x66}};

struct IPolicyConfig_ : IUnknown {
    virtual HRESULT __stdcall r1() = 0;
    virtual HRESULT __stdcall r2() = 0;
    virtual HRESULT __stdcall r3() = 0;
    virtual HRESULT __stdcall r4() = 0;
    virtual HRESULT __stdcall r5() = 0;
    virtual HRESULT __stdcall r6() = 0;
    virtual HRESULT __stdcall r7() = 0;
    virtual HRESULT __stdcall r8() = 0;
    virtual HRESULT __stdcall r9() = 0;
    virtual HRESULT __stdcall r10() = 0;
    virtual HRESULT __stdcall SetDefaultEndpoint(PCWSTR id, ERole role) = 0;
};
__CRT_UUID_DECL(IPolicyConfig_, 0xF8679F50, 0x850A, 0x41CF, 0x9C, 0x72, 0x43, 0x0F, 0x29, 0x02, 0x90, 0xC8)
static const CLSID kPolicyConfig = {0x870AF99C, 0x171D, 0x4F9E, {0xAF, 0x0D, 0xE6, 0x3D, 0xF4, 0x0C, 0x2B, 0xC9}};

// secext.h puxa headers que conflitam com wlanapi.h.
extern "C" BOOLEAN WINAPI GetUserNameExW(int format, LPWSTR name, PULONG size);

static const PROPERTYKEY kPropAumid = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
static const PROPERTYKEY kPropTarget = {{0xB9B4B3FC, 0x2B51, 0x4A42, {0xB5, 0xD8, 0x32, 0x41, 0x46, 0xAF, 0xCF, 0x25}}, 2};
static const PROPERTYKEY kPropArgs = {{0x436F2667, 0x14E2, 0x4FEB, {0xB3, 0x0A, 0x14, 0x6C, 0x53, 0xB5, 0xB6, 0x74}}, 100};
static const PROPERTYKEY kPropDeviceName = {{0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 14};

////////////////////////////////////////////////////////////////////////////////
// Parte 1: código comum aos dois lados do mod
//
// O mod tem dois lados. A interface (barra, Dock, Iniciar, Central de Controle)
// roda em um processo windhawk.exe dedicado: veja `namespace Ui`. A moldura das
// janelas, os menus e o Explorador são alterados dentro de cada app: veja
// `namespace Win`.

HINSTANCE g_inst;
std::wstring g_fontText, g_fontIcon = L"Segoe Fluent Icons";

static std::wstring Lower(std::wstring s) {
    CharLowerBuffW(s.data(), (DWORD)s.size());
    return s;
}

static std::wstring StrSetting(PCWSTR name) {
    PCWSTR p = Wh_GetStringSetting(name);
    std::wstring s = p ? p : L"";
    Wh_FreeStringSetting(p);
    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Idiomas da interface
//
// O português e o inglês vão escritos em cada chamada: Tr(L"português", L"English"). Os
// outros idiomas são tabelas que partem do texto em inglês. Sem a tradução, sai o inglês.
//
// Para acrescentar um idioma: copie as duas tabelas do espanhol, traduza a segunda coluna e
// ponha uma linha em kLanguages. Fora daqui, faltam as opções do mod (as linhas "$name:es-ES"
// e irmãs, no começo do arquivo), as mensagens do install.ps1 e o README. O
// tests\verificar.ps1 acusa o que ficou sem tradução.
//
// {0} e {1} marcam onde entram os números: cada idioma põe as palavras na sua ordem.

struct Translation {
    PCWSTR en, text;
    PCWSTR pt;  // só quando o mesmo inglês pede duas traduções: o texto em português do lugar
};

static const Translation kSpanish[] = {
    // Região e datas. "es" também é o idioma pedido aos serviços de clima.
    {L"en", L"es"},
    {L"en-US", L"es-ES"},
    {L"SMTWTFS", L"DLMXJVS"},  // iniciais dos dias, a partir de domingo
    {L"dddd", L"dddd"},
    {L"ddd", L"ddd"},
    {L"ddd d MMM", L"ddd d MMM"},
    {L"d MMMM", L"d 'de' MMMM"},
    {L"MMMM", L"MMMM"},
    {L"MMMM yyyy", L"MMMM 'de' yyyy"},

    // Barra de menus e menu do sistema
    {L"File", L"Archivo"},
    {L"Edit", L"Edición"},
    {L"View", L"Ver"},
    {L"Go", L"Ir"},
    {L"Window", L"Ventana"},
    {L"Help", L"Ayuda"},
    {L"About Windows", L"Acerca de Windows"},
    {L"System Settings…", L"Ajustes del Sistema…"},
    {L"Recent Items", L"Elementos recientes"},
    {L"Show Taskbar", L"Mostrar barra de tareas"},
    {L"Force Quit…", L"Forzar salida…"},
    {L"Sleep", L"Suspender"},
    {L"Restart…", L"Reiniciar…"},
    {L"Shut Down…", L"Apagar…"},
    {L"Lock Screen", L"Bloquear pantalla"},
    {L"Lock Screen", L"Pantalla de bloqueo", L"Tela de Bloqueio"},
    {L"Sign Out…", L"Cerrar sesión…"},
    {L" available…", L" disponible…"},
    {L"Settings…", L"Ajustes…"},
    {L"Hide ", L"Ocultar "},
    {L"Hide Others", L"Ocultar otros"},
    {L"Show Desktop", L"Mostrar escritorio"},
    {L"Quit ", L"Salir de "},
    {L"New File Explorer Window", L"Nueva ventana del Explorador"},
    {L"Open Desktop", L"Abrir escritorio"},
    {L"New", L"Nuevo"},
    {L"New Tab", L"Nueva pestaña"},
    {L"Open…", L"Abrir…"},
    {L"Save", L"Guardar"},
    {L"Save As…", L"Guardar como…"},
    {L"Print…", L"Imprimir…"},
    {L"Close Tab", L"Cerrar pestaña"},
    {L"Close Window", L"Cerrar ventana"},
    {L"Undo", L"Deshacer"},
    {L"Redo", L"Rehacer"},
    {L"Cut", L"Cortar"},
    {L"Copy", L"Copiar"},
    {L"Paste", L"Pegar"},
    {L"Select All", L"Seleccionar todo"},
    {L"Find…", L"Buscar…"},
    {L"Emoji & Symbols", L"Emojis y símbolos"},
    {L"Reload", L"Recargar"},
    {L"Zoom In", L"Acercar"},
    {L"Zoom Out", L"Alejar"},
    {L"Actual Size", L"Tamaño real"},
    {L"Full Screen", L"Pantalla completa"},
    {L"Home", L"Inicio"},
    {L"Desktop", L"Escritorio"},
    {L"Documents", L"Documentos"},
    {L"Downloads", L"Descargas"},
    {L"Pictures", L"Imágenes"},
    {L"Music", L"Música"},
    {L"Videos", L"Vídeos"},
    {L"This PC", L"Este equipo"},
    {L"Network", L"Red"},
    {L"Applications", L"Aplicaciones"},
    {L"Recycle Bin", L"Papelera"},
    {L"Minimize", L"Minimizar"},
    {L"Move to Left Side", L"Mover a la izquierda"},
    {L"Move to Right Side", L"Mover a la derecha"},
    {L"Task View", L"Vista de tareas"},
    {L"Search", L"Buscar"},
    {L"App Help", L"Ayuda de la app"},
    {L"Get Windows Help", L"Obtener ayuda de Windows"},
    {L"File Explorer", L"Explorador"},
    {L"Windows 11, macOS style", L"Windows 11 al estilo de macOS"},

    // Sobre o Windows
    {L"Version ", L"Versión "},
    {L" (Build ", L" (compilación "},
    {L"Processor:", L"Procesador:"},
    {L"Memory:", L"Memoria:"},
    {L"Graphics:", L"Gráficos:"},
    {L"Storage:", L"Almacenamiento:"},
    {L"{0} SSD", L"SSD de {0}"},
    {L"{0} Hard Drive", L"Disco de {0}"},
    {L"Software Update…", L"Actualización de software…"},
    {L"System Report…", L"Informe del sistema…"},

    // Dock
    {L"Start", L"Inicio"},
    {L"Power User Menu", L"Menú de usuario avanzado"},
    {L"Open", L"Abrir"},
    {L"Empty Recycle Bin…", L"Vaciar la papelera…"},
    {L"Open Another Window", L"Abrir otra ventana"},
    {L"Keep in Dock", L"Mantener en el Dock"},
    {L"Hide", L"Ocultar"},
    {L"Quit", L"Salir"},
    {L"Remove", L"Quitar"},
    {L"Minimized", L"Minimizada"},
    {L"{0} more in the icon menu (right-click)", L"{0} más en el menú del icono (clic derecho)"},
    {L"This cannot go to the Recycle Bin", L"Esto no puede ir a la papelera"},
    {L"Move to Recycle Bin", L"Mover a la papelera"},
    {L" cannot open this", L" no abre esto"},
    {L"Open with ", L"Abrir con "},

    // Clima
    {L"Sunny", L"Soleado"},
    {L"Clear Sky", L"Cielo despejado"},
    {L"Mostly Clear", L"Poco nuboso"},
    {L"Partly Cloudy", L"Parcialmente nublado"},
    {L"Cloudy", L"Nublado"},
    {L"Fog", L"Niebla"},
    {L"Drizzle", L"Llovizna"},
    {L"Rain", L"Lluvia"},
    {L"Snow", L"Nieve"},
    {L"Rain Showers", L"Chubascos"},
    {L"Thunderstorm", L"Tormenta"},
    {L"Locating…", L"Ubicando…"},
    {L"Weather", L"Tiempo"},
    {L"No forecast right now", L"Sin previsión por ahora"},
    {L"H ", L"Máx. "},
    {L"  L ", L"  Mín. "},
    {L"Today", L"Hoy"},
    {L"Open the Weather app…", L"Abrir la app Tiempo…"},

    // Central de Controle
    {L"Unavailable", L"No disponible"},
    {L"Off", L"Desactivado"},
    {L"Not Connected", L"Sin conexión"},
    {L"On", L"Activado"},
    {L"Airplane Mode", L"Modo avión"},
    {L"Do Not Disturb", L"No molestar"},
    {L"Dark", L"Modo"},  // "Modo / oscuro", em duas linhas
    {L"Mode", L"oscuro"},
    {L"Screen", L"Captura"},  // "Captura / de pantalla", em duas linhas
    {L"Capture", L"de pantalla"},
    {L"Display", L"Pantalla"},
    {L"Sound", L"Sonido"},
    {L"Nothing Playing", L"No suena nada"},
    {L"Project", L"Proyectar"},
    {L"Cast", L"Transmitir"},
    {L"Access", L"Acceso"},
    {L"Settings", L"Ajustes"},
    {L"Show Notifications…", L"Mostrar notificaciones…"},

    // Wi-Fi e Bluetooth
    {L"Enter the network password", L"Escribe la contraseña de la red"},
    {L"Connecting…", L"Conectando…"},
    {L"Couldn't connect. Check the password.", L"No se conectó. Revisa la contraseña."},
    {L"Windows didn't accept the connection.", L"Windows no aceptó la conexión."},
    {L"At least 8 characters", L"Mínimo 8 caracteres"},
    {L"Cancel", L"Cancelar"},
    {L"Connect", L"Conectar"},
    {L"Windows keeps the password to reconnect.", L"Windows guarda la contraseña para reconectar."},
    {L"Network Settings…", L"Ajustes de red…"},
    {L"Networks", L"Redes"},
    {L"No Wi-Fi adapter", L"Ningún adaptador Wi-Fi"},
    {L"Wi-Fi is off", L"El Wi-Fi está desactivado"},
    {L"Turn on location to see networks", L"Activa la ubicación para ver las redes"},
    {L"Looking for networks…", L"Buscando redes…"},
    {L"Devices", L"Dispositivos"},
    {L"No paired devices", L"Ningún dispositivo emparejado"},
    {L"Looking for devices…", L"Buscando dispositivos…"},
    {L"Bluetooth is off", L"El Bluetooth está desactivado"},
    {L"No Bluetooth adapter", L"Ningún adaptador Bluetooth"},
    {L"Bluetooth Settings…", L"Ajustes de Bluetooth…"},

    // Som e bateria
    {L"System Sounds", L"Sonidos del sistema"},
    {L"Apps", L"Aplicaciones"},
    {L"Output", L"Salida"},
    {L"No audio output", L"Ninguna salida de audio"},
    {L"Sound Settings…", L"Ajustes de sonido…"},
    {L"Battery", L"Batería"},
    {L"Power source: ", L"Fuente de energía: "},
    {L"Power Adapter", L"Adaptador"},
    {L"Fully charged", L"Carga completa"},
    {L"Charging", L"Cargando"},
    {L"Plugged in, not charging", L"Conectada, sin cargar"},
    {L"Calculating time remaining…", L"Calculando el tiempo restante…"},
    {L"{0} h {1} min remaining", L"Quedan {0} h {1} min"},
    {L"Battery Settings…", L"Ajustes de batería…"},

    // Ilha, avisos e alertas
    {L"Low battery", L"Batería baja"},
    {L"Plug in the charger", L"Conecta el cargador"},
    {L"USB drive", L"Unidad USB"},
    {L"Drive ", L"Unidad "},
    {L": connected", L": conectada"},
    {L"Sound output", L"Salida de sonido"},
    {L"Wi-Fi connected", L"Wi-Fi conectado"},
    {L"Wi-Fi disconnected", L"Wi-Fi desconectado"},
    {L"Bluetooth device", L"Dispositivo Bluetooth"},
    {L"Connected", L"Conectado"},
    {L"Disconnected", L"Desconectado"},
    {L"Charger connected", L"Cargador conectado"},
    {L"On battery power", L"Usando la batería"},
    {L"Now Playing", L"Sonando ahora"},
    {L" notifications", L" notificaciones"},
    {L"Notification", L"Notificación"},
    {L"New notification", L"Nueva notificación"},
    {L"{0} more in the notification center", L"{0} más en el centro de notificaciones"},
    {L"Muted", L"Silencio"},
    {L"No access to notifications", L"Sin acceso a las notificaciones"},
    {L"Windows does not let MacUI read them. Windows notifications work as before. The permission is in Settings > Privacy & security > Notifications.",
     L"Windows no deja que MacUI las lea. Los avisos de Windows siguen como antes. El permiso está en Configuración > Privacidad y seguridad > Notificaciones."},
    {L"Open Settings", L"Abrir Ajustes"},
    {L"Close", L"Cerrar"},
    {L"Notifications in the island", L"Notificaciones en la isla"},
    {L"To show them here, MacUI will read the app, title and text of your Windows notifications. Nothing is stored or leaves the computer. You can change this in the mod settings.",
     L"Para mostrarlas aquí, MacUI leerá la app, el título y el texto de tus notificaciones de Windows. No se guarda nada ni sale del equipo. Puedes cambiarlo en las opciones del mod."},
    {L"Turn On", L"Activar"},
    {L"Not Now", L"Ahora no"},
    {L"The files were not moved to the Recycle Bin", L"Los archivos no fueron a la papelera"},
    {L"Windows could not recover them later, so MacUI left them alone.", L"Windows no podría recuperarlos después, así que MacUI no los tocó."},
    {L"Are you sure you want to restart your computer now?", L"¿Seguro que quieres reiniciar el equipo ahora?"},
    {L"Open apps will be closed. Save your documents before continuing.", L"Las apps abiertas se cerrarán. Guarda tus documentos antes de continuar."},
    {L"Restart", L"Reiniciar"},
    {L"Are you sure you want to shut down your computer now?", L"¿Seguro que quieres apagar el equipo ahora?"},
    {L"Shut Down", L"Apagar"},
    {L"Are you sure you want to sign out?", L"¿Seguro que quieres cerrar la sesión?"},
    {L"Sign Out", L"Cerrar sesión"},

    // Iniciar e busca
    {L"Run as Administrator", L"Ejecutar como administrador"},
    {L"Keep in Start", L"Mantener en Inicio"},
    {L"Move to Front", L"Mover al principio"},
    {L"Uninstall…", L"Desinstalar…"},
    {L"The file could not be opened.", L"No se pudo abrir el archivo."},
    {L"Open With…", L"Abrir con…"},
    {L"Copy as Path", L"Copiar como ruta"},
    {L"Share…", L"Compartir…"},
    {L"Compress to ZIP", L"Comprimir en ZIP"},
    {L"Show in File Explorer", L"Mostrar en el Explorador"},
    {L"Properties", L"Propiedades"},
    {L"Remove from Recent", L"Quitar de recientes"},
    {L"Lock", L"Bloquear"},
    {L"Top Hit", L"Mejor resultado"},
    {L"Apps & Settings", L"Apps y ajustes"},
    {L"Files", L"Archivos"},
    {L"Recent", L"Recientes"},
    {L"Search apps, settings and files", L"Buscar apps, ajustes y archivos"},
    {L"All Apps", L"Todas las apps"},
    {L"Pinned", L"Fijadas"},
    {L"Account Settings…", L"Ajustes de la cuenta…"},
    {L"{0}{1} ago", L"Hace {0}{1}"},
    {L"Now", L"Ahora"},
    {L"Yesterday", L"Ayer"},
    {L" days", L" días"},
    {L"Conversion", L"Conversión"},
    {L"Calculation", L"Cálculo"},
    {L"Folder", L"Carpeta"},
    {L"Search the web for “", L"Buscar “"},
    {L"”", L"” en la Web"},

    // Unidades que a busca converte (as que se escrevem com palavras)
    {L"in", L"pulg"},
    {L"ft", L"pies"},
    {L"yd", L"yardas"},
    {L"ft²", L"pies²"},
    {L"kn", L"nudos"},
    {L"days", L"días"},
    {L"weeks", L"semanas"},

    // Páginas das Configurações do Windows
    {L"Network & Internet", L"Red e Internet"},
    {L"Displays", L"Pantallas"},
    {L"Night Light", L"Luz nocturna"},
    {L"Notifications", L"Notificaciones"},
    {L"Power & Battery", L"Energía y batería"},
    {L"Storage", L"Almacenamiento"},
    {L"Multitasking", L"Multitarea"},
    {L"Clipboard", L"Portapapeles"},
    {L"System Information", L"Información del sistema"},
    {L"Background", L"Fondo"},
    {L"Colors & Theme", L"Colores y tema"},
    {L"Fonts", L"Fuentes"},
    {L"Installed Apps", L"Aplicaciones instaladas"},
    {L"Default Apps", L"Aplicaciones predeterminadas"},
    {L"Startup Apps", L"Aplicaciones de inicio"},
    {L"Accounts", L"Cuentas"},
    {L"Sign-in Options", L"Opciones de inicio de sesión"},
    {L"Date & Time", L"Fecha y hora"},
    {L"Language & Region", L"Idioma y región"},
    {L"Mouse", L"Ratón"},
    {L"Touchpad", L"Panel táctil"},
    {L"Keyboard", L"Teclado"},
    {L"Printers", L"Impresoras"},
    {L"Accessibility", L"Accesibilidad"},
    {L"Privacy & Security", L"Privacidad y seguridad"},
    {L"Windows Security", L"Seguridad de Windows"},
    {L"Control Panel", L"Panel de control"},

    // Explorador e prévia
    {L"Search Results", L"Resultados de la búsqueda"},
    {L" of ", L" de "},
    {L" selected", L" seleccionado"},
    {L" selected", L" seleccionados", L" selecionados"},
    {L"No items", L"Ningún elemento"},
    {L" item", L" elemento"},
    {L" items", L" elementos"},
    {L"Go to folder…", L"Ir a la carpeta…"},
    {L"Name", L"Nombre"},
    {L"Date Modified", L"Fecha de modificación"},
    {L"Type", L"Tipo"},
    {L"Size", L"Tamaño"},
    {L"None", L"Ninguno"},
    {L"Ascending", L"Ascendente"},
    {L"Descending", L"Descendente"},
    {L"Group By", L"Agrupar por"},
    {L"New Folder\tCtrl+Shift+N", L"Nueva carpeta\tCtrl+Mayús+N"},
    {L"New Tab\tCtrl+T", L"Nueva pestaña\tCtrl+T"},
    {L"New Window\tCtrl+N", L"Nueva ventana\tCtrl+N"},
    {L"Cut\tCtrl+X", L"Cortar\tCtrl+X"},
    {L"Copy\tCtrl+C", L"Copiar\tCtrl+C"},
    {L"Paste\tCtrl+V", L"Pegar\tCtrl+V"},
    {L"Rename\tF2", L"Cambiar nombre\tF2"},
    {L"Delete\tDel", L"Eliminar\tSupr"},
    {L"Select All\tCtrl+A", L"Seleccionar todo\tCtrl+A"},
    {L"Go to Folder…\tCtrl+L", L"Ir a la carpeta…\tCtrl+L"},
    {L"Show Preview\tAlt+P", L"Mostrar vista previa\tAlt+P"},
    {L"Show Hidden Items", L"Mostrar elementos ocultos"},
    {L"Show Extensions", L"Mostrar extensiones"},
    {L"Properties\tAlt+Enter", L"Propiedades\tAlt+Intro"},
    {L"File Explorer Options…", L"Opciones del Explorador…"},
    {L"Copy Path", L"Copiar ruta"},
    {L"Back", L"Atrás"},
    {L"Forward", L"Adelante"},
    {L"Show the path", L"Mostrar la ruta"},
    {L"Icons", L"Iconos"},
    {L"List", L"Lista"},
    {L"Columns", L"Columnas"},
    {L"Gallery", L"Galería"},
    {L"Sort and group", L"Ordenar y agrupar"},
    {L"New folder", L"Nueva carpeta"},
    {L"Share", L"Compartir"},
    {L"More actions", L"Más acciones"},
    {L"New tab", L"Nueva pestaña"},
    {L"Locations", L"Ubicaciones"},
    {L"Favorites", L"Favoritos"},
    {L"Image too large to preview", L"Imagen demasiado grande para la vista previa"},
    {L"PDF with no pages", L"PDF sin páginas"},
    {L"This is not a text file", L"Este archivo no es de texto"},
    {L"The file could not be read", L"No se pudo leer el archivo"},
    {L"Only in the cloud: open it to download", L"Solo está en la nube: ábrelo para descargarlo"},
    {L"File too large to preview", L"Archivo demasiado grande para la vista previa"},
    {L"The preview could not be shown", L"No se pudo mostrar la vista previa"},
    {L"Page ", L"Página "},
    {L"Loading…", L"Cargando…"},
};

// Palavras que também acham cada página das Configurações na busca, sem acentos.
static const Translation kSpanishSearch[] = {
    {L"ms-settings:network-wifi", L"red inalambrica"},
    {L"ms-settings:bluetooth", L"dispositivos auriculares emparejar"},
    {L"ms-settings:network-status", L"red conexion"},
    {L"ms-settings:network-vpn", L"red privada"},
    {L"ms-settings:display", L"monitor resolucion escala brillo pantalla"},
    {L"ms-settings:nightlight", L"noche color azul luz"},
    {L"ms-settings:sound", L"audio volumen microfono altavoz salida entrada"},
    {L"ms-settings:notifications", L"avisos no molestar concentracion"},
    {L"ms-settings:powersleep", L"suspender reposo ahorro energia bateria"},
    {L"ms-settings:storagesense", L"disco espacio limpieza"},
    {L"ms-settings:multitasking", L"ventanas"},
    {L"ms-settings:clipboard", L"copiar pegar historial"},
    {L"ms-settings:about", L"acerca equipo ordenador version"},
    {L"ms-settings:personalization-background", L"fondo de pantalla imagen escritorio"},
    {L"ms-settings:personalization-colors", L"modo oscuro claro enfasis apariencia"},
    {L"ms-settings:lockscreen", L"bloquear bloqueo"},
    {L"ms-settings:fonts", L"letra tipografia"},
    {L"ms-settings:appsfeatures", L"desinstalar quitar programas"},
    {L"ms-settings:defaultapps", L"navegador abrir con predeterminadas"},
    {L"ms-settings:startupapps", L"arranque inicio"},
    {L"ms-settings:yourinfo", L"usuario perfil foto"},
    {L"ms-settings:signinoptions", L"contrasena pin huella"},
    {L"ms-settings:dateandtime", L"reloj hora zona horaria"},
    {L"ms-settings:regionlanguage", L"teclado traducir"},
    {L"ms-settings:mousetouchpad", L"raton puntero cursor desplazamiento"},
    {L"ms-settings:devices-touchpad", L"gestos panel tactil"},
    {L"ms-settings:typing", L"escritura"},
    {L"ms-settings:printers", L"imprimir escaner"},
    {L"ms-settings:easeofaccess", L"lupa narrador contraste"},
    {L"ms-settings:privacy", L"camara ubicacion permisos"},
    {L"ms-settings:windowsupdate", L"actualizacion actualizar"},
    {L"windowsdefender:", L"antivirus cortafuegos virus proteccion"},
    {L"shell:ControlPanelFolder", L"configuracion clasica"},
};

struct Language {
    WORD id;  // PRIMARYLANGID: vale para todas as variantes do idioma
    const Translation* texts;
    size_t textCount;
    const Translation* search;
    size_t searchCount;
};

static const Language kLanguages[] = {
    {LANG_SPANISH, kSpanish, std::size(kSpanish), kSpanishSearch, std::size(kSpanishSearch)},
};

// Idioma da interface: o do Windows quando o mod o tem, inglês nos demais.
static const bool g_portuguese = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;

static const Language* FindLanguage() {
    for (const Language& l : kLanguages)
        if (l.id == PRIMARYLANGID(GetUserDefaultUILanguage()))
            return &l;
    return nullptr;
}

// Nulo em português e em inglês.
static const Language* const g_language = FindLanguage();

static PCWSTR Tr(PCWSTR pt, PCWSTR en) {
    if (g_portuguese)
        return pt;
    if (!g_language)
        return en;
    PCWSTR found = en;
    for (size_t i = 0; i < g_language->textCount; i++) {
        const Translation& t = g_language->texts[i];
        if (wcscmp(t.en, en))
            continue;
        if (!t.pt)
            found = t.text;
        else if (!wcscmp(t.pt, pt))
            return t.text;
    }
    return found;
}

// As palavras a mais, no idioma da interface, que acham a página das Configurações `uri`.
static PCWSTR SearchWords(PCWSTR uri) {
    if (g_language)
        for (size_t i = 0; i < g_language->searchCount; i++)
            if (!wcscmp(g_language->search[i].en, uri))
                return g_language->search[i].text;
    return L"";
}

// `text` com `a` no lugar de {0} e `b` no de {1}.
static std::wstring FillIn(PCWSTR text, const std::wstring& a, const std::wstring& b = L"") {
    std::wstring out;
    for (PCWSTR p = text; *p; p++) {
        if (p[0] == L'{' && (p[1] == L'0' || p[1] == L'1') && p[2] == L'}') {
            out += p[1] == L'0' ? a : b;
            p += 2;
        } else {
            out += *p;
        }
    }
    return out;
}

////////////////////////////////////////////////////////////////////////////////
// Ocultar o aviso do Windows (experimental, desligado por padrão)
//
// A DLL dentro do ShellExperienceHost só esconde um aviso enquanto a interface confirma, a
// cada meio segundo, que a ilha o está mostrando. Atravessam só resumos dos textos. Em
// qualquer dúvida (interface fechada ou travada, outra versão, sem permissão, tela cheia,
// aviso com botões ou campos) o aviso do Windows aparece como sempre.

namespace Veil {

constexpr DWORD kMagic = 0x4D55564C, kYes = 0x4D555953, kProtocol = 1;
constexpr DWORD kMax = 24;
constexpr ULONGLONG kTry = 2000, kRenew = 500;  // quanto insiste, e de quanto em quanto renova
constexpr UINT kAnswerMs = 150;                 // interface que não responde nisso está travada

struct Ask {
    DWORD magic, protocol, count, reserved;
    uint64_t build, hash[kMax];
};
static_assert(sizeof(Ask) == 24 + kMax * 8);  // igual em 32 e 64 bits

// Resumo de um texto, sem contar espaços nem marcas de direção. 0: não há texto.
static uint64_t Hash(std::wstring_view s) {
    uint64_t h = 14695981039346656037ull;
    bool any = false;
    for (wchar_t c : s) {
        if (iswspace(c) || c < 32 || (c >= 0x200B && c <= 0x200F) || (c >= 0x202A && c <= 0x202E) || (c >= 0x2066 && c <= 0x2069))
            continue;
        h = (h ^ (uint16_t)c) * 1099511628211ull;
        any = true;
    }
    return any ? h : 0;
}

// Um botão com letras é uma ação; os de fechar e de opções têm só o desenho (área privada).
static bool Named(std::wstring_view s) {
    return std::any_of(s.begin(), s.end(), [](wchar_t c) { return !iswspace(c) && (c < 0xE000 || c > 0xF8FF); });
}

enum class Role { Other, Text, Button, Input, Collapsed };
struct Part {
    Role role = Role::Other;
    std::wstring text;
};

// Percorre a árvore de um aviso e junta os resumos dos textos. `actions`: há botões com
// nome, campos ou progresso, que só o aviso do Windows atende (ou a árvore é grande demais
// para se ter certeza).
template <class Node, class Look, class Kids>
static void Read(const Node& n, const Look& look, const Kids& kids, std::vector<uint64_t>& out, bool& actions, bool button = false, int depth = 0) {
    if (depth > 64 || out.size() >= kMax) {
        actions = true;
        return;
    }
    Part p = look(n);
    if (p.role == Role::Collapsed)
        return;
    button |= p.role == Role::Button;
    actions |= p.role == Role::Input || (button && Named(p.text));
    if (p.role == Role::Text && !button)
        if (uint64_t h = Hash(p.text))
            out.push_back(h);
    for (auto& k : kids(n))
        Read(k, look, kids, out, actions, button, depth + 1);
}

// O que a DLL faz com um aviso a cada volta do relógio dela.
struct Lease {
    enum Act { Keep, Hide, Show };
    std::vector<uint64_t> texts;
    bool hidden = false, done = false;  // `done`: deste conteúdo não se esconde mais
    ULONGLONG since = 0, asked = 0;

    template <class Confirm>
    Act Step(const std::vector<uint64_t>& now, bool actions, ULONGLONG t, const Confirm& confirm) {
        if (now != texts) {  // o Windows reaproveita a mesma caixa para o aviso seguinte
            texts = now;
            since = t;
            done = false;
            if (hidden) {
                hidden = false;
                return Show;
            }
        }
        if (actions || texts.empty()) {
            done |= actions;
            if (hidden) {
                hidden = false;
                return Show;
            }
            return Keep;
        }
        if (hidden) {
            if (t - asked < kRenew)
                return Keep;
            asked = t;
            if (confirm(texts))
                return Keep;
            hidden = false;  // voltou a aparecer: não some de novo
            done = true;
            return Show;
        }
        if (done || t - since > kTry) {
            done = true;
            return Keep;
        }
        if (!confirm(texts))
            return Keep;
        hidden = true;
        asked = t;
        return Hide;
    }
};

static uint64_t Build() {
    return Hash(WH_MOD_VERSION);
}

// Pergunta à interface se a ilha está mostrando um aviso com estes textos.
static bool Confirm(const std::vector<uint64_t>& texts) {
    HWND w = FindWindowW(L"MacUI.Control", nullptr);
    if (!w || texts.empty() || texts.size() > kMax)
        return false;
    Ask a{kMagic, kProtocol, (DWORD)texts.size(), 0, Build(), {}};
    std::copy(texts.begin(), texts.end(), a.hash);
    COPYDATASTRUCT cd{kMagic, sizeof a, &a};
    DWORD_PTR answer = 0;
    return SendMessageTimeoutW(w, WM_COPYDATA, 0, (LPARAM)&cd, SMTO_ABORTIFHUNG | SMTO_BLOCK, kAnswerMs, &answer) && answer == kYes;
}

}  // namespace Veil

static DWORD RegDword(PCWSTR key, PCWSTR name, DWORD def) {
    DWORD v = def, cb = sizeof v;
    RegGetValueW(HKEY_CURRENT_USER, key, name, RRF_RT_REG_DWORD, nullptr, &v, &cb);
    return v;
}

constexpr PCWSTR kPersonalize = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

static bool SystemDark() {
    return !RegDword(kPersonalize, L"SystemUsesLightTheme", 1);
}
static bool AppsDark() {
    return !RegDword(kPersonalize, L"AppsUseLightTheme", 1);
}

static std::wstring ClassOf(HWND h) {
    WCHAR c[128]{};
    GetClassNameW(h, c, 128);
    return c;
}

static D2D1_COLOR_F C(UINT32 rgb, float a = 1) {
    return {(rgb >> 16 & 255) / 255.f, (rgb >> 8 & 255) / 255.f, (rgb & 255) / 255.f, a};
}
constexpr UINT32 kMacBlue = 0x0A7AFF;

// Brilho relativo de uma cor, como no cálculo de contraste da WCAG.
static float Luminance(UINT32 rgb) {
    auto part = [](UINT32 v) {
        const float c = (v & 255) / 255.f;
        return c <= .04045f ? c / 12.92f : powf((c + .055f) / 1.055f, 2.4f);
    };
    return .2126f * part(rgb >> 16) + .7152f * part(rgb >> 8) + .0722f * part(rgb);
}

// `a` misturada com `b`: 0 é `a`, 1 é `b`.
static UINT32 Blend(UINT32 a, UINT32 b, float t) {
    UINT32 out = 0;
    for (int i = 0; i < 24; i += 8)
        out |= (UINT32)((a >> i & 255) * (1 - t) + (b >> i & 255) * t + .5f) << i;
    return out;
}

// Clara demais, o texto branco some sobre a cor; escura demais, ela some no vidro escuro. O tom
// é escurecido ou clareado até o brilho ficar entre os dois limites; o azul do MacUI já fica.
static UINT32 ReadableAccent(UINT32 rgb) {
    const float now = Luminance(rgb);
    if (now >= .16f && now <= .22f)
        return rgb;
    const bool darken = now > .22f;
    const UINT32 to = darken ? 0x000000 : 0xFFFFFF;
    float low = 0, high = 1;
    for (int i = 0; i < 16; i++) {
        const float mid = (low + high) / 2;
        ((Luminance(Blend(rgb, to, mid)) > .19f) == darken ? low : high) = mid;
    }
    return Blend(rgb, to, high);
}

// Com um tema de contraste do Windows ligado, o vidro vira um fundo opaco e as cores são as
// do sistema, escolhidas por quem montou o tema.
struct Contrast {
    std::atomic<bool> on;
    std::atomic<UINT32> window, text, gray, highlight, highlightText, link;
} g_hc;

static bool ContrastOn() {
    HIGHCONTRASTW hc{sizeof hc};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof hc, &hc, 0) && (hc.dwFlags & HCF_HIGHCONTRASTON);
}

static UINT32 SysRgb(int index) {
    const COLORREF c = GetSysColor(index);  // 0x00BBGGRR
    return (c & 0xFF) << 16 | (c & 0xFF00) | (c >> 16 & 0xFF);
}

// Lê o estado e as cores; devolve se algo mudou.
static bool LoadContrast() {
    const bool on = ContrastOn();
    bool changed = g_hc.on.exchange(on) != on;
    std::atomic<UINT32>* to[] = {&g_hc.window, &g_hc.text, &g_hc.gray, &g_hc.highlight, &g_hc.highlightText, &g_hc.link};
    const int from[] = {COLOR_WINDOW, COLOR_WINDOWTEXT, COLOR_GRAYTEXT, COLOR_HIGHLIGHT, COLOR_HIGHLIGHTTEXT, COLOR_HOTLIGHT};
    for (int i = 0; i < 6; i++) {
        const UINT32 now = on ? SysRgb(from[i]) : 0;
        changed |= to[i]->exchange(now) != now;
    }
    return changed;
}

// A cor dos controles ligados e do que está selecionado: o azul do MacUI ou, pela opção
// `accentColor`, a cor de destaque do Windows.
std::atomic<UINT32> g_accent{kMacBlue};
std::atomic<bool> g_accentWindows;
static UINT32 AccentColor() { return g_hc.on ? g_hc.highlight.load() : g_accent.load(); }
// A mesma cor mais clara, para um link sobre vidro escuro.
static UINT32 AccentLink() {
    if (g_hc.on)
        return g_hc.link;
    const UINT32 c = g_accent;
    return c == kMacBlue ? 0x4A9EFF : Blend(c, 0xFFFFFF, .26f);
}

// O que vai sobre a cor de destaque.
static D2D1_COLOR_F OnAccent(float a = 1) { return g_hc.on ? C(g_hc.highlightText) : C(0xFFFFFF, a); }
// Uma cor desenhada à mão: com contraste, passa a ser a do texto, ou a do fundo.
static D2D1_COLOR_F Ink(D2D1_COLOR_F c) { return g_hc.on ? C(g_hc.text) : c; }
static D2D1_COLOR_F Ground(D2D1_COLOR_F c) { return g_hc.on ? C(g_hc.window) : c; }

static void LoadAccent() {
    DWORD v = 0, size = sizeof v;  // 0xAABBGGRR
    if (!g_accentWindows || RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", RRF_RT_REG_DWORD, nullptr, &v, &size)) {
        g_accent = kMacBlue;
        return;
    }
    g_accent = ReadableAccent((v & 0xFF) << 16 | (v & 0xFF00) | (v >> 16 & 0xFF));
}

static void ReadAccentOption() {
    g_accentWindows = StrSetting(L"accentColor") == L"windows";
    LoadAccent();
}

static bool Inside(const Rect& r, float x, float y) {
    return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
}

struct Canvas;

struct Gfx {
    wuc::Compositor comp{nullptr};
    com_ptr<ID3D11Device> d3d;
    com_ptr<ID2D1Factory1> d2d;
    com_ptr<ID2D1Device> dev;
    com_ptr<IDWriteFactory> dw;
    com_ptr<ID2D1DCRenderTarget> rt;
    wuc::CompositionGraphicsDevice gd{nullptr};
    std::map<std::tuple<int, int, bool>, com_ptr<IDWriteTextFormat>> fmt;
    int serial = 0;

    // Sem composição, só desenha em DCs. É o modo usado dentro do Explorador.
    void Init(const std::wstring& font, bool composition) {
        static int count = 0;
        serial = ++count;
        D2D1_FACTORY_OPTIONS o{};
        winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), &o, d2d.put_void()));
        winrt::check_hresult(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)dw.put()));
        com_ptr<IDWriteFontCollection> fonts;
        dw->GetSystemFontCollection(fonts.put(), FALSE);
        const std::wstring wanted[] = {font, L"SF Pro Text", L"SF Pro Display", L"SF Pro", L"Inter", L"Segoe UI Variable Text", L"Segoe UI"};
        for (auto& f : wanted) {
            UINT32 i;
            BOOL ok = FALSE;
            if (!f.empty() && fonts && SUCCEEDED(fonts->FindFamilyName(f.c_str(), &i, &ok)) && ok) {
                g_fontText = f;
                break;
            }
        }
        if (!composition)
            return;
        comp = wuc::Compositor();
        const D3D_DRIVER_TYPE kinds[] = {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP};
        HRESULT hr = E_FAIL;
        for (auto k : kinds) {
            hr = D3D11CreateDevice(nullptr, k, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                                   D3D11_SDK_VERSION, d3d.put(), nullptr, nullptr);
            if (SUCCEEDED(hr))
                break;
        }
        winrt::check_hresult(hr);
        winrt::check_hresult(d2d->CreateDevice(d3d.as<IDXGIDevice>().get(), dev.put()));
        auto ci = comp.as<ABI::Windows::UI::Composition::ICompositorInterop>();
        winrt::check_hresult(ci->CreateGraphicsDevice(
            dev.get(), reinterpret_cast<ABI::Windows::UI::Composition::ICompositionGraphicsDevice**>(winrt::put_abi(gd))));
    }

    IDWriteTextFormat* Format(float size, int weight, bool icon) {
        auto& f = fmt[{(int)(size * 100 + .5f), weight, icon}];
        if (!f) {
            dw->CreateTextFormat(icon ? g_fontIcon.c_str() : g_fontText.c_str(), nullptr, (DWRITE_FONT_WEIGHT)weight,
                                 DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, Tr(L"pt-BR", L"en-US"), f.put());
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            com_ptr<IDWriteInlineObject> sign;
            dw->CreateEllipsisTrimmingSign(f.get(), sign.put());
            f->SetTrimming(&tr, sign.get());
        }
        return f.get();
    }

    void DrawOn(HDC dc, int w, int h, float scale, const std::function<void(Canvas&)>& f);
};
// Sem destrutor: quando um app termina, o Direct2D pode já ter sido encerrado. Quem libera
// é DestroyUi, na interface, ou Uninit, no Explorador.
std::unique_ptr<Gfx>& G = *new std::unique_ptr<Gfx>;

// COM durante a vida de uma thread. Declare antes de qualquer com_ptr.
struct ComThread {
    ComThread() { CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE); }
    ~ComThread() { CoUninitialize(); }
    ComThread(const ComThread&) = delete;
};

static float TextWidth(const std::wstring& s, float size, int weight = 400) {
    com_ptr<IDWriteTextLayout> l;
    if (FAILED(G->dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), G->Format(size, weight, false), 4000, 100, l.put())))
        return 0;
    DWRITE_TEXT_METRICS m{};
    l->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

// Contexto de desenho em unidades independentes de DPI.
struct Canvas {
    ID2D1DeviceContext* dc;

    com_ptr<ID2D1SolidColorBrush> Brush(D2D1_COLOR_F c) {
        com_ptr<ID2D1SolidColorBrush> b;
        dc->CreateSolidColorBrush(c, b.put());
        return b;
    }
    com_ptr<ID2D1LinearGradientBrush> Gradient(D2D1_POINT_2F a, D2D1_POINT_2F b, std::vector<D2D1_GRADIENT_STOP> st) {
        com_ptr<ID2D1GradientStopCollection> c;
        com_ptr<ID2D1LinearGradientBrush> g;
        dc->CreateGradientStopCollection(st.data(), (UINT32)st.size(), c.put());
        dc->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties(a, b), c.get(), g.put());
        return g;
    }
    void Text(const std::wstring& s, Rect r, float size, D2D1_COLOR_F c, int weight = 400,
              DWRITE_TEXT_ALIGNMENT h = DWRITE_TEXT_ALIGNMENT_LEADING, bool icon = false) {
        auto f = G->Format(size, weight, icon);
        f->SetTextAlignment(h);
        f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        dc->DrawText(s.c_str(), (UINT32)s.size(), f, r, Brush(c).get());
    }
    void Center(const std::wstring& s, Rect r, float size, D2D1_COLOR_F c, int weight = 400) {
        Text(s, r, size, c, weight, DWRITE_TEXT_ALIGNMENT_CENTER);
    }
    void Right(const std::wstring& s, Rect r, float size, D2D1_COLOR_F c, int weight = 400) {
        Text(s, r, size, c, weight, DWRITE_TEXT_ALIGNMENT_TRAILING);
    }
    // Texto em várias linhas, a partir do topo da área. Devolve a altura usada.
    float Wrap(const std::wstring& s, Rect r, float size, D2D1_COLOR_F c, int weight = 400, bool center = true) {
        com_ptr<IDWriteTextLayout> l;
        if (FAILED(G->dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), G->Format(size, weight, false), r.right - r.left, r.bottom - r.top, l.put())))
            return 0;
        l->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        l->SetTextAlignment(center ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
        l->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        if (dc)
            dc->DrawTextLayout({r.left, r.top}, l.get(), Brush(c).get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        DWRITE_TEXT_METRICS m{};
        l->GetMetrics(&m);
        return m.height;
    }
    void Icon(PCWSTR s, Rect r, float size, D2D1_COLOR_F c) { Text(s, r, size, c, 400, DWRITE_TEXT_ALIGNMENT_CENTER, true); }
    void Fill(Rect r, float rad, D2D1_COLOR_F c) { dc->FillRoundedRectangle({r, rad, rad}, Brush(c).get()); }
    void Stroke(Rect r, float rad, D2D1_COLOR_F c, float w = 1) { dc->DrawRoundedRectangle({r, rad, rad}, Brush(c).get(), w); }
    void Dot(float x, float y, float r, D2D1_COLOR_F c) { dc->FillEllipse({{x, y}, r, r}, Brush(c).get()); }
    void HLine(float x0, float x1, float y, D2D1_COLOR_F c) { dc->FillRectangle({x0, y, x1, y + 1}, Brush(c).get()); }
    // Um bloco ou botão. Com contraste não há tons: ele é o fundo com um contorno, que é o do
    // destaque, e mais grosso, no que está sob o mouse ou escolhido.
    void Plate(Rect r, float rad, D2D1_COLOR_F fill, bool hot = false) {
        if (!g_hc.on)
            return Fill(r, rad, fill);
        const float w = hot ? 2.f : 1.f, o = w / 2;
        Stroke({r.left + o, r.top + o, r.right - o, r.bottom - o}, std::max(0.f, rad - o), C(hot ? g_hc.highlight : g_hc.text), w);
    }
    // Sem o vidro, o contorno que separa do fundo um menu, uma prévia ou uma janela.
    void Edge(float w, float h) {
        if (g_hc.on)
            Stroke({.5f, .5f, w - .5f, h - .5f}, 8, C(g_hc.text));
    }
    // O mesmo para um botão redondo; `on`: preenchido com o destaque.
    void Disc(float x, float y, float r, D2D1_COLOR_F fill, bool on = false) {
        if (!g_hc.on)
            return Dot(x, y, r, fill);
        Dot(x, y, r, C(on ? g_hc.highlight : g_hc.window));
        if (!on)
            dc->DrawEllipse({{x, y}, r - .5f, r - .5f}, Brush(C(g_hc.text)).get(), 1);
    }
    void Line(float x0, float y0, float x1, float y1, D2D1_COLOR_F c, float w) {
        com_ptr<ID2D1StrokeStyle> st;
        G->d2d->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND), nullptr, 0, st.put());
        dc->DrawLine({x0, y0}, {x1, y1}, Brush(c).get(), w, st.get());
    }
    // Arco que começa no topo e segue no sentido horário. part vai de 0 a 1.
    void Arc(float x, float y, float r, float part, D2D1_COLOR_F c, float w) {
        if (part <= 0)
            return;
        if (part >= .999f) {
            dc->DrawEllipse({{x, y}, r, r}, Brush(c).get(), w);
            return;
        }
        float a = part * 6.2831853f;
        com_ptr<ID2D1StrokeStyle> st;
        G->d2d->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND), nullptr, 0, st.put());
        auto g = Path([&](ID2D1GeometrySink* s) {
            s->BeginFigure({x, y - r}, D2D1_FIGURE_BEGIN_HOLLOW);
            s->AddArc({{x + r * std::sin(a), y - r * std::cos(a)}, {r, r}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE, part > .5f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL});
            s->EndFigure(D2D1_FIGURE_END_OPEN);
        });
        dc->DrawGeometry(g.get(), Brush(c).get(), w, st.get());
    }
    void Clip(Rect r, float rad, const std::function<void()>& f) {
        com_ptr<ID2D1RoundedRectangleGeometry> geo;
        G->d2d->CreateRoundedRectangleGeometry({r, rad, rad}, geo.put());
        dc->PushLayer(D2D1::LayerParameters(r, geo.get()), nullptr);
        f();
        dc->PopLayer();
    }
    // Polígono ou curva fechada a partir de uma função que preenche o sink.
    com_ptr<ID2D1PathGeometry> Path(const std::function<void(ID2D1GeometrySink*)>& f) {
        com_ptr<ID2D1PathGeometry> g;
        com_ptr<ID2D1GeometrySink> s;
        G->d2d->CreatePathGeometry(g.put());
        g->Open(s.put());
        f(s.get());
        s->Close();
        return g;
    }
};

void Gfx::DrawOn(HDC dc, int w, int h, float scale, const std::function<void(Canvas&)>& f) {
    if (!rt) {
        auto p = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
        winrt::check_hresult(d2d->CreateDCRenderTarget(&p, rt.put()));
        rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    }
    RECT r{0, 0, w, h};
    winrt::check_hresult(rt->BindDC(dc, &r));
    auto c2 = rt.as<ID2D1DeviceContext>();
    c2->BeginDraw();
    c2->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale));
    Canvas c{c2.get()};
    f(c);
    if (FAILED(c2->EndDraw()))
        rt = nullptr;
}

// Em que lugar, da esquerda para a direita, fica cada botão (0 fechar, 1 minimizar, 2
// maximizar). À direita a ordem é a do Windows, com o fechar no canto.
static int LightSlot(int i, bool right) {
    return right ? (i + 2) % 3 : i;
}
static int LightAt(int slot, bool right) {
    return right ? (slot + 1) % 3 : slot;
}

// `x`: o centro do botão mais à esquerda.
static void DrawTrafficLights(Canvas& c, float x, float y, bool active, int hover, int pressed, bool dark, bool zoom, bool zoomed, bool right) {
    const UINT32 col[] = {0xFF5F57, 0xFEBC2E, 0x28C840};
    for (int i = 0; i < 3; i++) {
        float cx = x + LightSlot(i, right) * 20.f;
        bool on = (active || hover >= 0) && (i < 2 || zoom);
        if (g_hc.on) {  // sem as três cores: o contorno, e o sinal sempre à vista
            c.Disc(cx, y, 6.25f, {}, on && hover == i);
            if (!on)
                c.Arc(cx, y, 5.75f, 1, C(g_hc.gray), 1.2f);
        } else {
            c.Dot(cx, y, 6.25f, on ? C(col[i]) : dark ? C(0x5A5D64) : C(0xCDD0D6));
            if (on && pressed == i)
                c.Dot(cx, y, 6.25f, C(0x000000, .22f));
        }
        if (!on || (hover < 0 && !g_hc.on))
            continue;
        auto g = !g_hc.on ? C(0x000000, .58f) : C(hover == i ? g_hc.highlightText : g_hc.text);
        if (i == 0) {
            c.Line(cx - 2.3f, y - 2.3f, cx + 2.3f, y + 2.3f, g, 1.25f);
            c.Line(cx - 2.3f, y + 2.3f, cx + 2.3f, y - 2.3f, g, 1.25f);
        } else {
            c.Line(cx - 3, y, cx + 3, y, g, 1.25f);
            if (i == 2 && !zoomed)
                c.Line(cx, y - 3, cx, y + 3, g, 1.25f);
        }
    }
}

// Onde o cursor de um campo cai, para quem o desenha em uma camada própria.
struct Caret {
    Rect r{}, clip{};
    bool on = false;  // o piscar
};

// Campo de texto de uma linha.
struct TextField {
    std::wstring s;
    size_t caret = 0, anchor = 0;
    float scroll = 0;  // quanto o texto andou para a esquerda, para o cursor ficar à vista
    bool blink = true;

    // Posição vizinha: um caractere (emojis ocupam dois lugares) ou uma palavra.
    size_t Prev(size_t i, bool word) const {
        if (word) {
            while (i && !IsCharAlphaNumericW(s[i - 1]))
                i--;
            while (i && IsCharAlphaNumericW(s[i - 1]))
                i--;
            return i;
        }
        return i > 1 && IS_SURROGATE_PAIR(s[i - 2], s[i - 1]) ? i - 2 : i ? i - 1 : 0;
    }
    size_t Next(size_t i, bool word) const {
        if (word) {
            while (i < s.size() && IsCharAlphaNumericW(s[i]))
                i++;
            while (i < s.size() && !IsCharAlphaNumericW(s[i]))
                i++;
            return i;
        }
        return i + 1 < s.size() && IS_SURROGATE_PAIR(s[i], s[i + 1]) ? i + 2 : std::min(i + 1, s.size());
    }

    void Set(std::wstring t) {
        s = std::move(t);
        caret = anchor = s.size();
    }
    void Erase() {
        size_t a = std::min(caret, anchor), b = std::max(caret, anchor);
        s.erase(a, b - a);
        caret = anchor = a;
    }
    void Insert(const std::wstring& t) {
        Erase();
        s.insert(caret, t);
        caret = anchor = caret + t.size();
    }
    std::wstring Selected() const { return s.substr(std::min(caret, anchor), std::max(caret, anchor) - std::min(caret, anchor)); }
    void Copy() const {
        // Sem uma janela dona, o Windows pode recusar o texto depois de esvaziar a área.
        HWND owner = GetFocus();
        if (!OpenClipboard(owner ? owner : GetActiveWindow()))
            return;
        auto t = Selected();
        size_t bytes = (t.size() + 1) * sizeof(WCHAR);
        if (HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
            memcpy(GlobalLock(g), t.c_str(), bytes);
            GlobalUnlock(g);
            EmptyClipboard();
            if (!SetClipboardData(CF_UNICODETEXT, g))
                GlobalFree(g);
        }
        CloseClipboard();
    }
    // Devolve verdadeiro quando a tecla foi usada.
    bool Key(UINT m, WPARAM w) {
        blink = true;
        bool ctrl = GetKeyState(VK_CONTROL) < 0, shift = GetKeyState(VK_SHIFT) < 0;
        if (m == WM_CHAR) {
            if (w < 32 || w == 127)
                return false;
            Insert(std::wstring(1, (WCHAR)w));
            return true;
        }
        if (m != WM_KEYDOWN)
            return false;
        auto move = [&](size_t to) {
            caret = to;
            if (!shift)
                anchor = to;
        };
        switch (w) {
            case VK_BACK:
                if (caret == anchor)
                    anchor = Prev(caret, ctrl);
                Erase();
                return true;
            case VK_DELETE:
                if (caret == anchor)
                    anchor = Next(caret, ctrl);
                Erase();
                return true;
            case VK_LEFT:
                if (s.empty())
                    return false;
                move(caret != anchor && !shift && !ctrl ? std::min(caret, anchor) : Prev(caret, ctrl));
                return true;
            case VK_RIGHT:
                if (s.empty())
                    return false;
                move(caret != anchor && !shift && !ctrl ? std::max(caret, anchor) : Next(caret, ctrl));
                return true;
            case VK_HOME:
                move(0);
                return true;
            case VK_END:
                move(s.size());
                return true;
            case 'A':
                if (!ctrl)
                    return false;
                anchor = 0;
                caret = s.size();
                return true;
            case 'C':
            case 'X':
                if (!ctrl || caret == anchor)
                    return false;
                Copy();
                if (w == 'X')
                    Erase();
                return true;
            case 'V':
                if (!ctrl)
                    return false;
                if (OpenClipboard(nullptr)) {
                    std::wstring t;
                    if (HANDLE g = GetClipboardData(CF_UNICODETEXT))
                        if (auto* p = (PCWSTR)GlobalLock(g)) {
                            t = p;
                            GlobalUnlock(g);
                        }
                    CloseClipboard();
                    std::erase_if(t, [](WCHAR c) { return c < 32; });
                    Insert(t.substr(0, 300));
                }
                return true;
        }
        return false;
    }
    // Com `apart`, o cursor não entra no desenho: fica descrito ali.
    void Draw(Canvas& c, Rect r, float size, PCWSTR hint, bool focused, D2D1_COLOR_F ink, D2D1_COLOR_F dim, Caret* apart = nullptr) {
        if (s.empty())
            c.Text(hint, {r.left + 3, r.top, r.right, r.bottom}, size, dim);
        // Um texto maior que o campo rola para manter o cursor à vista.
        float w = r.right - r.left - 2, full = TextWidth(s, size), at = TextWidth(s.substr(0, caret), size);
        scroll = std::clamp(scroll, std::max(0.f, at - w), at);
        scroll = std::min(scroll, std::max(0.f, full - w));
        float x0 = r.left - scroll, x = x0 + at, ax = x0 + TextWidth(s.substr(0, anchor), size);
        float cy = (r.top + r.bottom) / 2, hh = size * .72f;
        c.dc->PushAxisAlignedClip(r, D2D1_ANTIALIAS_MODE_ALIASED);
        const Rect chosen{std::min(ax, x), cy - hh, std::max(ax, x), cy + hh};
        if (ax != x)
            c.Fill(chosen, 3, C(AccentColor(), g_hc.on ? 1.f : .35f));
        c.Text(s, {x0, r.top, x0 + full + 8, r.bottom}, size, ink);
        if (g_hc.on && ax != x) {  // o trecho selecionado, na cor que vai sobre o destaque
            c.dc->PushAxisAlignedClip(chosen, D2D1_ANTIALIAS_MODE_ALIASED);
            c.Text(s, {x0, r.top, x0 + full + 8, r.bottom}, size, OnAccent());
            c.dc->PopAxisAlignedClip();
        }
        if (focused && apart)
            *apart = {{x, cy - hh, x + 1.6f, cy + hh}, r, blink};
        else if (focused && blink)
            c.dc->FillRectangle({x, cy - hh, x + 1.6f, cy + hh}, c.Brush(C(AccentColor())).get());
        c.dc->PopAxisAlignedClip();
    }
};

////////////////////////////////////////////////////////////////////////////////
// Parte 2: interface, no processo dedicado

namespace Ui {

struct Settings {
    std::wstring appearance, wallpaper, font, dockMode, city;
    std::wstring corner[4];  // a ação de cada canto ativo; vazio, nenhuma
    std::wstring aboutModel, aboutVersion, aboutTagline;
    bool hideTaskbar, menuBar, batteryPct, updateCheck, dock, indicators, startMenu, osd, island, islandAlways;
    bool islandBluetooth, islandPower, islandConnections, brightnessIndicator, hideContent, hideToast;
    std::wstring notes;  // "invite", "on" ou "off"
    int invite;          // o que a pessoa fez com o convite (não é uma opção)
    bool runningApps, taskbarPins, previews, badges, weather, calendar;
    bool buttonsLeft;                 // fechar, minimizar e maximizar à esquerda
    bool barAllScreens, dockFollows;  // com mais de um monitor
    int barHeight, iconSize, magnification;
    std::vector<std::wstring> dockApps;
} S;

struct Theme {
    bool dark = false;    // o vidro é escuro (com contraste: o fundo do tema é escuro)
    bool system = false;  // o modo do Windows
    winrt::Windows::UI::Color bar, dock, menu, about, panel, widget;
    D2D1_COLOR_F text, dim, hover, line;
    D2D1_COLOR_F gray;  // o que está desligado ou não pode ser clicado
    D2D1_COLOR_F tile, tileHot, off, edge;  // blocos e bordas dos painéis
} T;

enum { WM_APP_STOP = WM_APP + 1, WM_APP_REBUILD, WM_APP_APPBAR, WM_APP_RUN, WM_APP_WEATHER, WM_APP_REFRESH, WM_APP_TRASH, WM_APP_SYS, WM_APP_HOTKEY, WM_APP_ICONS, WM_APP_DONE, WM_APP_BIN, WM_APP_BINS,
       WM_APP_ISLAND, WM_APP_SOUND, WM_APP_NET, WM_APP_BLUETOOTH, WM_APP_RADIO, WM_APP_MEDIA,  // os cinco últimos: avisos do Windows
       WM_APP_NEWS,     // o que outra thread descobriu para a ilha
       WM_APP_FRAME };  // um quadro novo, enquanto o Dock se amplia ou o Iniciar rola
enum { TIMER_STATUS = 1, TIMER_WINDOWS, TIMER_SLIDE, TIMER_GUARD, TIMER_REBUILD, TIMER_OSD, TIMER_SYS, TIMER_CLOCK, TIMER_NET, TIMER_RECHECK,
       TIMER_ISLAND, TIMER_ISLAND_HOVER, TIMER_ISLAND_SHAPE, TIMER_NOTICE,
       TIMER_NOTE, TIMER_NOTE_AGAIN, TIMER_NOTE_WIPE, TIMER_INVITE, TIMER_APPS, TIMER_BIN,
       TIMER_PEEK, TIMER_PEEK_CLOSE, TIMER_PEEK_ASK, TIMER_BADGE, TIMER_EDGE, TIMER_CORNER, TIMER_FLIGHT };

// O temporizador lento só garante o que os avisos e os ganchos não cobrem: um aviso
// perdido, a barra de tarefas que volta sem avisar, a Lixeira e o modo por horário. A 5 s,
// ele acorda o processo 12 vezes por minuto, contra 30 antes, e o pior caso para consertar
// um aviso perdido passa de 2 s para 5 s. A Lixeira continua a cada 15 s.
constexpr UINT kGuardMs = 5000;

HANDLE g_thread;
HWND g_ctl;              // janela de controle, oculta
HWND g_fg;               // última janela em primeiro plano que não é nossa
RECT g_mon;              // monitor principal, em pixels (os outros: veja g_screens)
float g_scale = 1;       // DPI do monitor principal / 96
UINT g_msgTaskbarCreated;
bool g_showTaskbar;      // o usuário pediu para ver a barra de tarefas
bool g_fullscreen;
bool g_locked;     // a sessão está bloqueada
bool g_screenOff;  // a tela apagou
std::atomic<bool> g_stopping;
std::mutex g_taskbarLock;  // impede ocultar a barra depois de já tê-la restaurado
bool g_flyoutOpen;         // o Iniciar ou outro painel do Windows ocuparia o lugar do Dock
bool g_refreshPending;     // já há uma atualização do Dock agendada
bool g_appsPending;        // a primeira leitura da lista de apps ainda não chegou

static void LoadSettings() {
    S.appearance = StrSetting(L"appearance");
    S.wallpaper = StrSetting(L"wallpaper");
    S.font = StrSetting(L"font");
    S.dockMode = StrSetting(L"dockBehavior");
    S.city = StrSetting(L"weatherLocation");
    if (S.city.empty()) {
        // Quem já tinha escolhido outra cidade na versão anterior continua com ela.
        std::wstring old = StrSetting(L"weatherCity");
        if (old != L"Rio de Janeiro")
            S.city = old;
    }
    S.aboutModel = StrSetting(L"aboutModel");
    S.aboutVersion = StrSetting(L"aboutVersion");
    S.aboutTagline = StrSetting(L"aboutTagline");
    if (S.aboutTagline.empty())
        S.aboutTagline = Tr(L"Windows 11 no estilo macOS", L"Windows 11, macOS style");
    static const PCWSTR corners[] = {L"cornerTopLeft", L"cornerTopRight", L"cornerBottomLeft", L"cornerBottomRight"};
    for (int i = 0; i < 4; i++) {
        S.corner[i] = StrSetting(corners[i]);
        bool known = false;
        for (PCWSTR a : {L"start", L"search", L"control", L"notifications", L"desktop", L"taskview", L"lock"})
            known |= S.corner[i] == a;
        if (!known)
            S.corner[i].clear();
    }
    ReadAccentOption();
    S.startMenu = Wh_GetIntSetting(L"startMenu");
    S.osd = Wh_GetIntSetting(L"volumeIndicator");
    S.island = Wh_GetIntSetting(L"island");
    S.islandAlways = Wh_GetIntSetting(L"islandAlways");
    S.islandBluetooth = Wh_GetIntSetting(L"islandBluetooth");
    S.islandPower = Wh_GetIntSetting(L"islandPower");
    S.islandConnections = Wh_GetIntSetting(L"islandConnections");
    S.notes = StrSetting(L"islandNotifications");
    if (S.notes != L"on" && S.notes != L"off")
        S.notes = L"invite";
    S.invite = Wh_GetIntValue(L"noteInvite", 0);
    S.hideContent = Wh_GetIntSetting(L"islandHideContent");
    S.hideToast = Wh_GetIntSetting(L"islandHideWindowsToast");
    S.brightnessIndicator = Wh_GetIntSetting(L"brightnessIndicator");
    S.hideTaskbar = Wh_GetIntSetting(L"hideTaskbar");
    S.menuBar = Wh_GetIntSetting(L"menuBar");
    S.barAllScreens = Wh_GetIntSetting(L"menuBarAllScreens");
    S.batteryPct = Wh_GetIntSetting(L"batteryPercentage");
    S.updateCheck = Wh_GetIntSetting(L"updateCheck");
    S.dock = Wh_GetIntSetting(L"dock");
    S.dockFollows = Wh_GetIntSetting(L"dockFollowsMouse");
    S.indicators = Wh_GetIntSetting(L"dockIndicators");
    S.runningApps = Wh_GetIntSetting(L"dockRunningApps");
    S.taskbarPins = Wh_GetIntSetting(L"dockTaskbarPins");
    S.previews = Wh_GetIntSetting(L"dockPreviews");
    S.buttonsLeft = StrSetting(L"buttonsSide") == L"left";
    S.badges = Wh_GetIntSetting(L"dockBadges");
    S.weather = Wh_GetIntSetting(L"widgetWeather");
    S.calendar = Wh_GetIntSetting(L"widgetCalendar");
    S.barHeight = std::clamp(Wh_GetIntSetting(L"menuBarHeight"), 24, 60);
    S.iconSize = std::clamp(Wh_GetIntSetting(L"dockSize"), 24, 128);
    S.magnification = std::clamp(Wh_GetIntSetting(L"dockMagnification"), 100, 250);
    S.dockApps.clear();
    for (int i = 0; i < 100; i++) {
        PCWSTR p = Wh_GetStringSetting(L"dockExtraApps[%d]", i);
        std::wstring s = p ? p : L"";
        Wh_FreeStringSetting(p);
        if (s.empty())
            break;
        S.dockApps.push_back(s);
    }
}

static std::wstring RegStringLM(PCWSTR key, PCWSTR name) {
    WCHAR b[512]{};
    DWORD cb = sizeof b;
    RegGetValueW(HKEY_LOCAL_MACHINE, key, name, RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY, nullptr, b, &cb);
    return b;
}

static winrt::Windows::UI::Color Opaque(UINT32 rgb) {
    return {255, (uint8_t)(rgb >> 16), (uint8_t)(rgb >> 8), (uint8_t)rgb};
}

static void LoadTheme() {
    T.system = SystemDark();
    LoadAccent();
    LoadContrast();
    if (g_hc.on) {
        // Um fundo opaco no lugar do vidro. Não há tons: o texto secundário é o texto, e o que
        // seria um bloco mais claro vira contorno (veja Canvas::Plate).
        const UINT32 back = g_hc.window;
        T.dark = Luminance(back) < .18f;
        T.bar = T.dock = T.menu = T.about = T.panel = T.widget = Opaque(back);
        T.text = T.dim = T.line = T.edge = C(g_hc.text);
        T.gray = C(g_hc.gray);
        T.hover = T.tile = T.tileHot = T.off = C(back, 0);
        return;
    }
    T.dark = T.system;
    if (T.dark) {
        T.bar = {150, 20, 22, 28};
        T.dock = {120, 38, 42, 52};
        T.menu = {205, 38, 40, 47};
        T.about = {225, 34, 36, 43};
        T.panel = {188, 30, 32, 39};
        T.widget = {120, 28, 34, 46};
        T.text = C(0xFFFFFF, .95f);
        T.dim = C(0xFFFFFF, .55f);
        T.hover = C(0xFFFFFF, .14f);
        T.line = C(0xFFFFFF, .13f);
        T.tile = C(0xFFFFFF, .08f);
        T.tileHot = C(0xFFFFFF, .15f);
        T.off = C(0xFFFFFF, .17f);
        T.edge = C(0xFFFFFF, .20f);
    } else {
        T.bar = {165, 240, 246, 252};
        T.dock = {72, 218, 230, 250};
        T.menu = {200, 246, 248, 252};
        T.about = {215, 240, 241, 248};
        T.panel = {178, 236, 240, 247};
        T.widget = {95, 84, 122, 154};
        T.text = C(0x10131A, .95f);
        T.dim = C(0x10131A, .55f);
        T.hover = C(0x1C3A5E, .12f);
        T.line = C(0x000000, .10f);
        T.tile = C(0xFFFFFF, .58f);
        T.tileHot = C(0xFFFFFF, .85f);
        T.off = C(0x10131A, .11f);
        T.edge = C(0xFFFFFF, .75f);
    }
    T.gray = T.dim;
}

////////////////////////////////////////////////////////////////////////////////
// Gráficos

struct Surface {
    wuc::CompositionDrawingSurface s{nullptr};
    int w = 0, h = 0;

    void Draw(int pw, int ph, float scale, const std::function<void(Canvas&)>& f) {
        pw = std::max(pw, 1);
        ph = std::max(ph, 1);
        if (!s) {
            s = G->gd.CreateDrawingSurface({(float)pw, (float)ph}, winrt::Windows::Graphics::DirectX::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                                           winrt::Windows::Graphics::DirectX::DirectXAlphaMode::Premultiplied);
        } else if (pw != w || ph != h) {
            winrt::check_hresult(s.as<ICompSurfaceInterop>()->Resize({pw, ph}));
        }
        w = pw;
        h = ph;
        auto in = s.as<ICompSurfaceInterop>();
        com_ptr<ID2D1DeviceContext> dc;
        POINT off{};
        winrt::check_hresult(in->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &off));
        dc->SetDpi(96, 96);
        dc->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale) * D2D1::Matrix3x2F::Translation((float)off.x, (float)off.y));
        dc->Clear(D2D1::ColorF(0, 0));
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        Canvas c{dc.get()};
        f(c);
        winrt::check_hresult(in->EndDraw());
    }
};

// Janela cujo conteúdo é composto por vidro (desfoque + cor) e uma superfície.
struct GlassWin {
    HWND hwnd{};
    int w = 0, h = 0;
    wucd::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr}, glass{nullptr};
    wuc::SpriteVisual back{nullptr}, tint{nullptr}, content{nullptr};
    wuc::CompositionRoundedRectangleGeometry geo{nullptr};
    Surface surf;

    void Attach(HWND wnd, bool topmost = true) {
        hwnd = wnd;
        BOOL on = TRUE;
        DwmSetWindowAttribute(hwnd, 17 /*DWMWA_USE_HOSTBACKDROPBRUSH*/, &on, sizeof on);
        auto& c = G->comp;
        winrt::check_hresult(c.as<ICompDesktopInterop>()->CreateDesktopWindowTarget(hwnd, topmost, winrt::put_abi(target)));
        root = c.CreateContainerVisual();
        glass = c.CreateContainerVisual();
        back = c.CreateSpriteVisual();
        tint = c.CreateSpriteVisual();
        content = c.CreateSpriteVisual();
        geo = c.CreateRoundedRectangleGeometry();
        back.Brush(c.CreateHostBackdropBrush());
        glass.Clip(c.CreateGeometricClip(geo));
        glass.Children().InsertAtTop(back);
        glass.Children().InsertAtTop(tint);
        root.Children().InsertAtTop(glass);
        root.Children().InsertAtTop(content);
        target.Root(root);
    }
    void SetTint(winrt::Windows::UI::Color c) { tint.Brush(G->comp.CreateColorBrush(c)); }
    void SetGlass(float x, float y, float gw, float gh, float r) {
        glass.Offset({x, y, 0});
        glass.Size({gw, gh});
        back.Size({gw, gh});
        tint.Size({gw, gh});
        geo.Size({gw, gh});
        geo.CornerRadius({r, r});
    }
    void Paint(int pw, int ph, const std::function<void(Canvas&)>& f, float scale = 0) {
        w = pw;
        h = ph;
        surf.Draw(pw, ph, scale > 0 ? scale : g_scale, f);
        content.Size({(float)pw, (float)ph});
        if (!content.Brush())  // a superfície é sempre a mesma: só o desenho muda
            content.Brush(G->comp.CreateSurfaceBrush(surf.s));
    }
    void Destroy() {
        if (target)
            target.Close();
        HWND h2 = hwnd;
        *this = GlassWin();
        if (h2)
            DestroyWindow(h2);
    }
};

static void OnGraphicsError(PCWSTR where, HRESULT hr) {
    Wh_Log(L"%s: %08X", where, hr);
    // Dispositivo de vídeo perdido (atualização de driver, troca de GPU etc.).
    if (g_ctl)
        SetTimer(g_ctl, TIMER_REBUILD, 1500, nullptr);
}

template <LRESULT (*Proc)(HWND, UINT, WPARAM, LPARAM)>
static LRESULT CALLBACK SafeProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    try {
        return Proc(h, m, w, l);
    } catch (const winrt::hresult_error& e) {
        OnGraphicsError(L"WndProc", e.code());
    } catch (...) {
        Wh_Log(L"Exceção na mensagem %u", m);
    }
    return DefWindowProcW(h, m, w, l);
}

static HWND MakeWindow(PCWSTR cls, WNDPROC proc, DWORD ex, DWORD style, RECT r, HWND owner = nullptr) {
    WNDCLASSEXW wc{sizeof wc};
    wc.lpfnWndProc = proc;
    wc.hInstance = g_inst;
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.style = CS_DBLCLKS;
    RegisterClassExW(&wc);
    return CreateWindowExW(ex, cls, L"", style, r.left, r.top, r.right - r.left, r.bottom - r.top, owner, nullptr, g_inst, nullptr);
}

constexpr DWORD kOverlayEx = WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE;

////////////////////////////////////////////////////////////////////////////////
// Vários monitores
//
// Há uma barra em cada tela e um Dock só, que vai para a tela em cuja borda de baixo o mouse
// parar. Menus, painéis e alertas abrem na tela onde a pessoa está agindo. Os widgets, a ilha
// e o indicador de volume ficam na principal: `g_mon` e `g_scale` são as medidas dela.

struct Screen {
    RECT mon{};
    float scale = 1;
    std::wstring name;  // o do Windows, para reconhecer a tela depois de remontar a interface
};

std::vector<Screen> g_screens(1);  // a primeira é a principal
Screen g_at;                       // onde a pessoa está agindo
std::map<std::wstring, HWND> g_covering;  // pelo nome da tela: o app em tela cheia nela
bool g_focusFull;                  // o app em foco está em tela cheia

static bool SameScreen(const Screen& a, const Screen& b) { return a.name == b.name; }

// A tela do ponto ou, fora de todas, a mais próxima.
static size_t ScreenIndexAt(POINT p) {
    size_t best = 0;
    long long nearest = -1;
    for (size_t i = 0; i < g_screens.size(); i++) {
        const RECT& r = g_screens[i].mon;
        const long long dx = p.x < r.left ? r.left - p.x : p.x >= r.right ? p.x - r.right + 1 : 0;
        const long long dy = p.y < r.top ? r.top - p.y : p.y >= r.bottom ? p.y - r.bottom + 1 : 0;
        if (nearest < 0 || dx * dx + dy * dy < nearest) {
            nearest = dx * dx + dy * dy;
            best = i;
        }
    }
    return best;
}

static const Screen& ScreenAt(POINT p) { return g_screens[ScreenIndexAt(p)]; }

static const Screen& MouseScreen() {
    POINT p{};
    return GetCursorPos(&p) ? ScreenAt(p) : g_screens[0];
}

static bool Covered(const Screen& s) { return g_covering.count(s.name) != 0; }

// Nada do que o MacUI desenha está à vista: dá para parar de ler o que só se mostra.
static bool AllCovered() {
    for (auto& s : g_screens)
        if (!Covered(s))
            return false;
    return true;
}

static BOOL CALLBACK AddScreen(HMONITOR m, HDC, LPRECT, LPARAM list) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    if (GetMonitorInfoW(m, &mi) && !(mi.dwFlags & MONITORINFOF_PRIMARY)) {
        UINT dpi = 96, dpiY = 96;
        if (FAILED(GetDpiForMonitor(m, MDT_EFFECTIVE_DPI, &dpi, &dpiY)) || !dpi)
            dpi = 96;
        ((std::vector<Screen>*)list)->push_back({mi.rcMonitor, dpi / 96.f, mi.szDevice});
    }
    return TRUE;
}

// As telas ligadas agora, com a principal primeiro. `taskbar`: a barra de tarefas, que fica nela.
static std::vector<Screen> ListScreens(HWND taskbar) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
    // O DPI do sistema não muda até o próximo logon: o da barra de tarefas é o de agora.
    const UINT dpi = taskbar ? GetDpiForWindow(taskbar) : GetDpiForSystem();
    std::vector<Screen> out{{mi.rcMonitor, dpi / 96.f, mi.szDevice}};
    EnumDisplayMonitors(nullptr, nullptr, AddScreen, (LPARAM)&out);
    return out;
}

// O Windows mudou a escala de uma tela sem mudar a resolução: a interface é refeita.
static void DpiChanged(const Screen& s, WPARAM w) {
    if (HIWORD(w) != (UINT)(s.scale * 96 + .5f))
        SetTimer(g_ctl, TIMER_REBUILD, 800, nullptr);
}

////////////////////////////////////////////////////////////////////////////////
// Ações do sistema

static void SendChord(std::initializer_list<WORD> keys) {
    std::vector<INPUT> in;
    auto add = [&](WORD k, bool up) {
        INPUT i{INPUT_KEYBOARD};
        i.ki.wVk = k;
        i.ki.wScan = (WORD)MapVirtualKeyW(k, MAPVK_VK_TO_VSC);
        bool ext = k == VK_LWIN || k == VK_LEFT || k == VK_RIGHT || k == VK_UP || k == VK_DOWN || k == VK_DELETE;
        i.ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) | (ext ? KEYEVENTF_EXTENDEDKEY : 0);
        in.push_back(i);
    };
    for (WORD k : keys)
        add(k, false);
    for (auto it = keys.end(); it != keys.begin();)
        add(*--it, true);
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

// O windhawk.exe, onde a interface roda, é de 32 bits. Dali, um atalho com %ProgramFiles%
// (o do Office, por exemplo) aponta para "Program Files (x86)" e não abre. Em um Windows de
// 64 bits, quem abre é o Explorador, como no Iniciar do próprio Windows.
static bool g_wow64 = [] {
    BOOL w = FALSE;
    return IsWow64Process(GetCurrentProcess(), &w) && w;
}();

static bool ExplorerOpen(const std::wstring& what, const std::wstring& args, const std::wstring& verb) {
    com_ptr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(windows.put()))))
        return false;
    VARIANT where{}, none{};
    where.vt = VT_I4;
    where.lVal = CSIDL_DESKTOP;
    long hwnd = 0;
    com_ptr<IDispatch> desktop, background, application;
    if (windows->FindWindowSW(&where, &none, SWC_DESKTOP, &hwnd, SWFO_NEEDDISPATCH, desktop.put()) != S_OK || !desktop)
        return false;
    com_ptr<IServiceProvider> services;
    com_ptr<IShellBrowser> browser;
    com_ptr<IShellView> view;
    com_ptr<IShellFolderViewDual> folder;
    com_ptr<IShellDispatch2> shell;
    if (FAILED(desktop->QueryInterface(IID_PPV_ARGS(services.put()))) ||
        FAILED(services->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(browser.put()))) ||
        FAILED(browser->QueryActiveShellView(view.put())) ||
        FAILED(view->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(background.put()))) ||
        FAILED(background->QueryInterface(IID_PPV_ARGS(folder.put()))) || FAILED(folder->get_Application(application.put())) ||
        !application || FAILED(application->QueryInterface(IID_PPV_ARGS(shell.put()))))
        return false;
    CoAllowSetForegroundWindow(shell.get(), nullptr);  // o app aberto vem para a frente
    auto text = [](const std::wstring& s) {
        VARIANT v{};
        if (!s.empty()) {
            v.vt = VT_BSTR;
            v.bstrVal = SysAllocString(s.c_str());
        }
        return v;
    };
    VARIANT a = text(args), dir{}, operation = text(verb), show{};
    show.vt = VT_I4;
    show.lVal = SW_SHOWNORMAL;
    BSTR file = SysAllocString(what.c_str());
    const HRESULT hr = shell->ShellExecute(file, a, dir, operation, show);
    SysFreeString(file);
    VariantClear(&a);
    VariantClear(&operation);
    return hr == S_OK;
}

static bool (*g_explorerOpen)(const std::wstring&, const std::wstring&, const std::wstring&) = ExplorerOpen;

static void Open(const std::wstring& what, PCWSTR args = nullptr, PCWSTR verb = nullptr) {
    // Em uma thread própria, porque o shell pode demorar ou exibir diálogos.
    std::thread([what, a = std::wstring(args ? args : L""), v = std::wstring(verb ? verb : L"")] {
        ComThread com;
        if (g_wow64 && g_explorerOpen(what, a, v))
            return;
        // Sem o Explorador (reiniciando, por exemplo), ou em um Windows de 32 bits.
        SHELLEXECUTEINFOW x{sizeof x};
        x.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
        x.lpFile = what.c_str();
        x.lpParameters = a.empty() ? nullptr : a.c_str();
        x.lpVerb = v.empty() ? nullptr : v.c_str();
        x.nShow = SW_SHOWNORMAL;
        if (!ShellExecuteExW(&x))
            Wh_Log(L"ShellExecuteEx falhou (%u): %s", GetLastError(), what.c_str());
    }).detach();
}

static bool EnablePrivilege(PCWSTR name) {
    HANDLE tok;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &tok))
        return false;
    TOKEN_PRIVILEGES tp{1};
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    bool ok = LookupPrivilegeValueW(nullptr, name, &tp.Privileges[0].Luid) &&
              AdjustTokenPrivileges(tok, FALSE, &tp, 0, nullptr, nullptr) && GetLastError() == ERROR_SUCCESS;
    CloseHandle(tok);
    return ok;
}

static void PowerOff(UINT how) {
    std::thread([how] {
        // Sem EWX_FORCE: os apps ainda podem pedir para salvar documentos.
        if (EnablePrivilege(SE_SHUTDOWN_NAME))
            ExitWindowsEx(how, SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_FLAG_PLANNED);
    }).detach();
}

static void Suspend() {
    std::thread([] {
        EnablePrivilege(SE_SHUTDOWN_NAME);
        SetSuspendState(FALSE, FALSE, FALSE);
    }).detach();
}

static void ConfirmPower(bool restart);
static void ConfirmSignOut();

static HWND TaskbarWindow() {
    return FindWindowW(L"Shell_TrayWnd", nullptr);
}

static void ShowTaskbars(bool show) {
    if (HWND t = TaskbarWindow())
        ShowWindowAsync(t, show ? SW_SHOWNA : SW_HIDE);
    for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, L"Shell_SecondaryTrayWnd", nullptr));)
        ShowWindowAsync(h, show ? SW_SHOWNA : SW_HIDE);
}

static UINT TaskbarState() {
    APPBARDATA d{sizeof d};
    return (UINT)SHAppBarMessage(ABM_GETSTATE, &d);
}

static void SetTaskbarState(UINT st) {
    APPBARDATA d{sizeof d};
    d.hWnd = TaskbarWindow();
    d.lParam = st;
    SHAppBarMessage(ABM_SETSTATE, &d);
}

static bool TaskbarHiddenByUs() {
    return S.hideTaskbar && !g_showTaskbar;
}

// O Explorer reexibe a barra algumas vezes logo após entrar no modo de ocultação
// automática. Esta thread evita que ela pisque enquanto a interface é criada.
static void GuardTaskbar() {
    std::thread([] {
        for (int i = 0; i < 500; i++) {
            {
                std::lock_guard lock(g_taskbarLock);
                if (g_stopping || !TaskbarHiddenByUs())
                    return;
                if (HWND t = TaskbarWindow(); t && IsWindowVisible(t))
                    ShowTaskbars(false);
            }
            Sleep(5);
        }
    }).detach();
}

int g_taskbarState = -1;

// Os valores originais ficam no armazenamento do mod. Se o processo morrer sem
// restaurar, a próxima execução ainda sabe para onde voltar.
static void ApplySystemChanges() {
    if (S.hideTaskbar && !g_appsPending) {  // na partida, só quando o Dock puder entrar
        if (!Wh_GetIntValue(L"savedTaskbar", 0)) {
            Wh_SetIntValue(L"taskbarState", (int)TaskbarState());
            Wh_SetIntValue(L"savedTaskbar", 1);
        }
        g_taskbarState = Wh_GetIntValue(L"taskbarState", 0);
        SetTaskbarState(g_showTaskbar ? ABS_ALWAYSONTOP : ABS_AUTOHIDE);
        ShowTaskbars(g_showTaskbar);
        GuardTaskbar();
    }
}

static void BroadcastTheme() {
    // Espera a resposta de cada janela, então pode demorar.
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG | SMTO_NOTIMEOUTIFNOTHUNG, 200, nullptr);
}

static void SetThemeValues(DWORD apps, DWORD sys) {
    RegSetKeyValueW(HKEY_CURRENT_USER, kPersonalize, L"AppsUseLightTheme", REG_DWORD, &apps, 4);
    RegSetKeyValueW(HKEY_CURRENT_USER, kPersonalize, L"SystemUsesLightTheme", REG_DWORD, &sys, 4);
}

std::mutex g_lookLock;

// Além do armazenamento do mod, que o Windhawk pode apagar ao remover o mod.
struct {
    int theme = -1;  // apps | sistema << 1
    std::wstring wallpaper;
    bool hasWallpaper = false;
} g_saved;

static std::wstring BloomPath(bool dark) {
    WCHAR win[MAX_PATH];
    GetWindowsDirectoryW(win, MAX_PATH);
    return std::wstring(win) + (dark ? L"\\Web\\Wallpaper\\Windows\\img19.jpg" : L"\\Web\\Wallpaper\\Windows\\img0.jpg");
}

static int DayKey(const SYSTEMTIME& t) { return t.wYear * 10000 + t.wMonth * 100 + t.wDay; }

// Nascer e pôr do sol de hoje, em minutos do dia, como o serviço de clima informou por último
// para a cidade das opções: "data nascer pôr;…=cidade". Só com o widget de clima ligado.
static bool SunToday(const SYSTEMTIME& t, int& rise, int& set) {
    if (!S.weather)
        return false;
    WCHAR b[512]{};
    Wh_GetStringValue(L"sunTimes", b, 512);
    std::wstring s = b;
    size_t eq = s.find(L'=');
    if (eq == s.npos || s.substr(eq + 1) != S.city)
        return false;
    for (size_t i = 0; i < eq; i = std::min(s.find(L';', i), eq) + 1) {
        int day = 0, from = 0, to = 0;
        if (swscanf(s.c_str() + i, L"%d %d %d", &day, &from, &to) == 3 && day == DayKey(t) && from >= 0 && from < 1440 && to > from && to <= 2880) {
            rise = from;
            set = to;
            return true;
        }
    }
    return false;
}

// Sem a informação do sol, o dia vai das 6h às 18h.
static bool DayTime() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    int now = t.wHour * 60 + t.wMinute, rise = 6 * 60, set = 18 * 60;
    SunToday(t, rise, set);
    return now >= rise && now < set;
}

// -1 quando o mod deve apenas acompanhar o Windows.
static int WantedDark() {
    if (S.appearance == L"dark")
        return 1;
    if (S.appearance == L"light")
        return 0;
    return S.appearance == L"schedule" ? !DayTime() : -1;
}

static void ApplyLookWorker(int dark, std::wstring wp) {
    std::lock_guard lock(g_lookLock);
    // Com um tema de contraste, o modo e o papel de parede são os dele: nada é trocado.
    if (g_stopping || ContrastOn())
        return;
    bool changed = false;
    if (dark >= 0) {
        DWORD a = !AppsDark(), s = !SystemDark();
        if (!Wh_GetIntValue(L"savedTheme", 0)) {
            Wh_SetIntValue(L"themeApps", (int)a);
            Wh_SetIntValue(L"themeSystem", (int)s);
            Wh_SetIntValue(L"savedTheme", 1);
        }
        g_saved.theme = Wh_GetIntValue(L"themeApps", (int)a) | Wh_GetIntValue(L"themeSystem", (int)s) << 1;
        if ((int)a == dark || (int)s == dark) {
            SetThemeValues(!dark, !dark);
            changed = true;
        }
    }
    if (wp == L"bloom")
        wp = BloomPath(SystemDark());
    // Apresentação de slides, cor sólida e Spotlight (tipo != 0) não são tocados.
    bool picture = RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Wallpapers", L"BackgroundType", 0) == 0;
    if (!wp.empty() && picture && PathFileExistsW(wp.c_str())) {
        WCHAR cur[MAX_PATH]{};
        SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, cur, 0);
        if (!Wh_GetIntValue(L"savedWallpaper", 0)) {
            Wh_SetStringValue(L"wallpaper", cur);
            Wh_SetIntValue(L"savedWallpaper", 1);
        }
        if (!g_saved.hasWallpaper) {
            WCHAR old[MAX_PATH]{};
            Wh_GetStringValue(L"wallpaper", old, MAX_PATH);
            g_saved.wallpaper = old;
            g_saved.hasWallpaper = true;
        }
        if (_wcsicmp(cur, wp.c_str()))
            // Sem SPIF_SENDCHANGE: o aviso faria todos os apps se redesenharem outra vez.
            SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, (void*)wp.c_str(), SPIF_UPDATEINIFILE);
    }
    if (changed)
        BroadcastTheme();
}

static void ApplyLook() {
    std::thread(ApplyLookWorker, WantedDark(), S.wallpaper).detach();
}

static void ApplyTheme();

// Alterna o tema do Windows inteiro, a pedido do usuário.
static void ToggleDark() {
    bool dark = !SystemDark();
    SetThemeValues(!dark, !dark);
    ApplyTheme();  // a nossa interface muda na hora; os apps e o papel de parede, em seguida
    std::thread([wp = S.wallpaper] {
        BroadcastTheme();
        ApplyLookWorker(-1, wp);
    }).detach();
}

static void RestoreTaskbar() {
    if (g_taskbarState >= 0 || Wh_GetIntValue(L"savedTaskbar", 0)) {
        SetTaskbarState((UINT)(g_taskbarState >= 0 ? g_taskbarState : Wh_GetIntValue(L"taskbarState", 0)));
        g_taskbarState = -1;
        ShowTaskbars(true);
        Wh_SetIntValue(L"savedTaskbar", 0);
    }
}

static void RestoreLook() {
    std::lock_guard lock(g_lookLock);
    bool theme = g_saved.theme >= 0 || Wh_GetIntValue(L"savedTheme", 0);
    if (theme) {
        int v = g_saved.theme >= 0 ? g_saved.theme : Wh_GetIntValue(L"themeApps", 1) | Wh_GetIntValue(L"themeSystem", 1) << 1;
        SetThemeValues(v & 1, v >> 1 & 1);
        Wh_SetIntValue(L"savedTheme", 0);
        g_saved.theme = -1;
    }
    if (g_saved.hasWallpaper || Wh_GetIntValue(L"savedWallpaper", 0)) {
        WCHAR old[MAX_PATH]{};
        if (g_saved.hasWallpaper)
            wcscpy_s(old, g_saved.wallpaper.c_str());
        else
            Wh_GetStringValue(L"wallpaper", old, MAX_PATH);
        SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, old, SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
        Wh_SetIntValue(L"savedWallpaper", 0);
        g_saved.hasWallpaper = false;
    }
    // Por último: neste ponto, tudo já foi gravado.
    if (theme)
        BroadcastTheme();
}

static LONG WINAPI CrashFilter(EXCEPTION_POINTERS*) {
    RestoreTaskbar();
    return EXCEPTION_CONTINUE_SEARCH;
}

////////////////////////////////////////////////////////////////////////////////
// Apps e janelas

struct IconImage {
    int w = 0, h = 0;
    std::vector<UINT32> px;
    RECT box{};              // área com pixels visíveis
    bool fullBleed = false;  // o ícone já é um bloco cheio
    com_ptr<ID2D1Bitmap> bmp;
    int serial = 0;          // dispositivo ao qual `bmp` pertence
};

struct App {
    std::wstring key, name, parse, aumid;
    std::wstring file;                       // programa, quando o ícone deve vir dele
    std::wstring target;                     // programa que recebe um arquivo solto no Dock
    std::shared_ptr<IconImage> icon, small;  // 256 e 128 pixels
    std::wstring find;                       // nome normalizado para a busca
    bool asked = false;                      // o ícone de 128 pixels já foi pedido
    enum : char { NotAsked, Asked, NoIcon } dockIcon = NotAsked;  // o de 256, do Dock
};
using AppPtr = std::shared_ptr<App>;

struct AppDb {
    std::map<std::wstring, AppPtr> byAumid, byExe;
} Db;

static std::wstring PropStr(IShellItem2* it, const PROPERTYKEY& k) {
    PWSTR p = nullptr;
    std::wstring s;
    if (SUCCEEDED(it->GetString(k, &p)) && p)
        s = p;
    CoTaskMemFree(p);
    return s;
}

// O windhawk.exe é de 32 bits. Nele, a pasta de apps devolve um ícone genérico para
// os programas de 64 bits: o ícone precisa vir do próprio arquivo.
static std::wstring IconFile(const std::wstring& target) {
    static const auto env = [](PCWSTR n) {
        WCHAR b[MAX_PATH]{};
        GetEnvironmentVariableW(n, b, MAX_PATH);
        return std::wstring(b);
    };
    static const std::wstring x64 = env(L"ProgramW6432"), sys = env(L"windir") + L"\\System32\\", native = env(L"windir") + L"\\Sysnative\\";
    if (x64.empty() || target.empty())
        return L"";
    auto under = [&](const std::wstring& dir) { return target.size() > dir.size() && !_wcsnicmp(target.c_str(), dir.c_str(), dir.size()); };
    if (under(x64 + L"\\") && PathFileExistsW(target.c_str()))
        return target;
    if (under(sys) && !PathFileExistsW(target.c_str()))
        if (std::wstring q = native + target.substr(sys.size()); PathFileExistsW(q.c_str()))
            return q;
    return L"";
}

static AppPtr AppFromItem(IShellItem2* it, std::wstring aumid) {
    auto a = std::make_shared<App>();
    PWSTR n = nullptr;
    if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &n)) && n)
        a->name = n;
    CoTaskMemFree(n);
    a->aumid = aumid;
    a->key = Lower(aumid);
    a->parse = L"shell:AppsFolder\\" + aumid;
    if (a->key == L"microsoft.windows.explorer")
        a->name = Tr(L"Explorador", L"File Explorer");
    if (PropStr(it, kPropArgs).empty()) {  // com argumentos, o atalho tem ícone próprio
        a->target = PropStr(it, kPropTarget);
        a->file = IconFile(a->target);
    }
    return a;
}

static AppDb ReadApps() {
    AppDb Db;
    com_ptr<IShellItem> folder;
    com_ptr<IEnumShellItems> en;
    if (FAILED(SHGetKnownFolderItem(FOLDERID_AppsFolder, KF_FLAG_DEFAULT, nullptr, IID_PPV_ARGS(folder.put()))) ||
        FAILED(folder->BindToHandler(nullptr, BHID_EnumItems, IID_PPV_ARGS(en.put()))))
        return Db;
    com_ptr<IShellItem> it;
    while (en->Next(1, it.put(), nullptr) == S_OK) {
        if (auto i2 = it.try_as<IShellItem2>()) {
            std::wstring aumid = PropStr(i2.get(), kPropAumid);
            if (!aumid.empty()) {
                auto a = AppFromItem(i2.get(), aumid);
                Db.byAumid[a->key] = a;
                std::wstring exe = Lower(PropStr(i2.get(), kPropTarget));
                // Atalhos com argumentos (PWAs, por exemplo) não representam o exe.
                if (exe.ends_with(L".exe") && PropStr(i2.get(), kPropArgs).empty())
                    Db.byExe.try_emplace(exe, a);
            }
        }
        it = nullptr;
    }
    Wh_Log(L"%d apps", (int)Db.byAumid.size());
    return Db;
}

// Junta uma leitura nova à atual. Os apps que continuam instalados mantêm o objeto, com
// os ícones já carregados. Devolve falso quando nada mudou.
static bool MergeApps(AppDb now) {
    if (now.byAumid.empty())  // a leitura falhou
        return false;
    auto gone = [&](const AppPtr& a) { return !a->aumid.empty() && !now.byAumid.contains(a->key); };
    size_t removed = std::erase_if(Db.byAumid, [&](auto& i) { return gone(i.second); });
    std::erase_if(Db.byExe, [&](auto& i) { return gone(i.second); });
    bool added = false;
    for (auto& i : now.byAumid)
        added |= Db.byAumid.insert(i).second;
    for (auto& i : now.byExe) {
        auto& a = Db.byExe[i.first];
        if (!a || a->aumid.empty())
            a = Db.byAumid[i.second->key];
    }
    return added || removed;
}

static AppPtr FindAumid(const std::wstring& aumid) {
    auto i = Db.byAumid.find(Lower(aumid));
    return i == Db.byAumid.end() ? nullptr : i->second;
}

static AppPtr AppFromExe(const std::wstring& path) {
    std::wstring low = Lower(path);
    if (auto i = Db.byExe.find(low); i != Db.byExe.end())
        return i->second;
    if (!PathFileExistsW(path.c_str()))
        return nullptr;
    auto a = std::make_shared<App>();
    a->key = low;
    a->parse = path;
    a->target = path;
    a->name = PathFindFileNameW(path.c_str());
    if (a->name.size() > 4)
        a->name.resize(a->name.size() - 4);
    com_ptr<IShellItem2> it;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(it.put())))) {
        static const PROPERTYKEY desc = {{0x0CEF7D53, 0xFA64, 0x11D1, {0xA2, 0x03, 0x00, 0x00, 0xF8, 0x1F, 0xED, 0xEE}}, 3};
        std::wstring d = PropStr(it.get(), desc);
        if (!d.empty())
            a->name = d;
    }
    Db.byExe[low] = a;
    return a;
}

static std::wstring ProcessPath(DWORD pid, std::wstring* aumid = nullptr) {
    std::wstring s;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR b[1024];
        DWORD n = 1024;
        if (QueryFullProcessImageNameW(p, 0, b, &n))
            s = b;
        UINT32 c = 1024;
        if (aumid && GetApplicationUserModelId(p, &c, b) == ERROR_SUCCESS)
            *aumid = b;
        CloseHandle(p);
    }
    return s;
}

static bool IsDesktop(HWND h) {
    auto c = ClassOf(h);
    return !h || c == L"Progman" || c == L"WorkerW";
}

static AppPtr IdentifyWindow(HWND h, DWORD pid) {
    com_ptr<IPropertyStore> ps;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(ps.put())))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        AppPtr a;
        if (SUCCEEDED(ps->GetValue(kPropAumid, &v)) && v.vt == VT_LPWSTR)
            a = FindAumid(v.pwszVal);
        PropVariantClear(&v);
        if (a)
            return a;
    }
    std::wstring aumid, path = ProcessPath(pid, &aumid);
    if (!aumid.empty())
        if (auto a = FindAumid(aumid))
            return a;
    if (path.empty())
        return nullptr;
    if (!_wcsicmp(PathFindFileNameW(path.c_str()), L"explorer.exe"))
        if (auto a = FindAumid(L"Microsoft.Windows.Explorer"))
            return a;
    return AppFromExe(path);
}

struct Resolved {
    DWORD pid = 0;
    AppPtr app;
    ULONGLONG since = 0;
    bool settled = false;
};
std::map<HWND, Resolved> g_resolved;  // só a thread da interface usa

// Descobrir o app de uma janela consulta o shell e abre o processo dela. A resposta só muda
// nos primeiros segundos da janela, enquanto o app ainda pode definir a própria identidade.
static AppPtr ResolveWindow(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    auto& r = g_resolved[h];
    if (r.settled && r.pid == pid)
        return r.app;
    ULONGLONG now = GetTickCount64();
    if (r.pid != pid)
        r = {pid, nullptr, now};
    r.app = IdentifyWindow(h, pid);
    r.settled = r.app && now - r.since > 5000;
    return r.app;
}

static bool IsCloaked(HWND h) {
    DWORD c = 0;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &c, sizeof c);
    return c != 0;
}

static bool IsAppWindow(HWND h) {
    if (!IsWindowVisible(h))
        return false;
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW)
        return false;
    if (!(ex & WS_EX_APPWINDOW) && (GetWindow(h, GW_OWNER) || (ex & WS_EX_NOACTIVATE)))
        return false;
    if (!GetWindowTextLengthW(h) || IsCloaked(h))
        return false;
    DWORD pid;
    GetWindowThreadProcessId(h, &pid);
    // CoreWindow no nível superior é sempre do shell (Iniciar, busca, notificações).
    return pid != GetCurrentProcessId() && !IsDesktop(h) && ClassOf(h) != L"Windows.UI.Core.CoreWindow";
}

static std::wstring TitleOf(HWND h) {
    WCHAR b[256]{};
    InternalGetWindowText(h, b, 256);
    return b;
}

static void ActivateWindow(HWND h) {
    if (IsIconic(h))
        ShowWindowAsync(h, SW_RESTORE);
    SetForegroundWindow(h);
}

static std::shared_ptr<IconImage> LoadIconImage(const std::wstring& parse, int size = 256, bool thumb = false) {
    // Para apps empacotados, SIIGBF_ICONONLY devolve um ícone genérico em
    // processos de 32 bits, como o windhawk.exe. SIIGBF_SCALEUP não tem o problema.
    bool packaged = parse.find(L'!') != parse.npos;
    com_ptr<IShellItemImageFactory> f;
    HBITMAP bmp = nullptr;
    if (FAILED(SHCreateItemFromParsingName(parse.c_str(), nullptr, IID_PPV_ARGS(f.put()))) ||
        FAILED(f->GetImage({size, size}, thumb || packaged ? (SIIGBF)0x100 : SIIGBF_ICONONLY, &bmp)))
        return nullptr;
    BITMAP bm{};
    GetObjectW(bmp, sizeof bm, &bm);
    auto r = std::make_shared<IconImage>();
    r->w = bm.bmWidth;
    r->h = bm.bmHeight;
    r->px.resize((size_t)r->w * r->h);
    BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), r->w, -r->h, 1, 32, BI_RGB}};
    HDC dc = GetDC(nullptr);
    GetDIBits(dc, bmp, 0, (UINT)r->h, r->px.data(), &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    DeleteObject(bmp);

    RECT b{r->w, r->h, 0, 0};
    size_t solid = 0;
    for (int y = 0; y < r->h; y++)
        for (int x = 0; x < r->w; x++) {
            UINT a = r->px[(size_t)y * r->w + x] >> 24;
            if (a > 24) {
                b.left = std::min<LONG>(b.left, x);
                b.top = std::min<LONG>(b.top, y);
                b.right = std::max<LONG>(b.right, x + 1);
                b.bottom = std::max<LONG>(b.bottom, y + 1);
            }
            solid += a > 230;
        }
    if (b.right <= b.left)
        return nullptr;
    r->box = b;
    double area = double(b.right - b.left) * (b.bottom - b.top);
    double ratio = double(b.right - b.left) / (b.bottom - b.top);
    r->fullBleed = solid / area > .93 && ratio > .95 && ratio < 1.05;
    return r;
}

static std::shared_ptr<IconImage> LoadAppIcon(const App& a, int size) {
    auto r = a.file.empty() ? nullptr : LoadIconImage(a.file, size);
    return r ? r : LoadIconImage(a.parse, size);
}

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

////////////////////////////////////////////////////////////////////////////////
// Menus suspensos

struct MenuItem {
    std::wstring text, accel;
    std::function<void()> act;
    bool enabled = true, checked = false;
    bool Sep() const { return text.empty(); }
};
using Menu = std::vector<MenuItem>;

struct Popup {
    GlassWin win;
    Menu items;
    int hot = -1;
    int id = -1;
    RECT rc{};
    HHOOK mouse{}, key{};
    ULONGLONG closedAt = 0;
    int closedId = -1;
    Screen at;  // a tela em que o menu está
} P;

std::vector<std::function<void()>> g_queue;

static void RunLater(std::function<void()> f) {
    g_queue.push_back(std::move(f));
    PostMessageW(g_ctl, WM_APP_RUN, 0, 0);
}

constexpr float kMenuRow = 26, kMenuSep = 11, kMenuPad = 6;

static void PaintBar();
static void UpdateDockVisibility();
static void IslandYield(bool volumeToo);
static void PeekClose();

static void ClosePopup() {
    if (!P.win.hwnd)
        return;
    if (P.mouse)
        UnhookWindowsHookEx(P.mouse);
    if (P.key)
        UnhookWindowsHookEx(P.key);
    P.mouse = P.key = nullptr;
    P.closedId = P.id;
    P.closedAt = GetTickCount64();
    P.id = P.hot = -1;
    P.win.Destroy();
    P.items.clear();
    PaintBar();
    UpdateDockVisibility();
}

static void PaintPopup() {
    float w = (P.rc.right - P.rc.left) / P.at.scale, h = (P.rc.bottom - P.rc.top) / P.at.scale;
    P.win.Paint(P.rc.right - P.rc.left, P.rc.bottom - P.rc.top, [&](Canvas& c) {
        float y = kMenuPad;
        for (int i = 0; i < (int)P.items.size(); i++) {
            auto& m = P.items[i];
            if (m.Sep()) {
                c.dc->FillRectangle({16, y + kMenuSep / 2, w - 16, y + kMenuSep / 2 + 1}, c.Brush(T.line).get());
                y += kMenuSep;
                continue;
            }
            bool hot = i == P.hot && m.enabled;
            if (hot)
                c.Fill({kMenuPad, y, w - kMenuPad, y + kMenuRow}, 6, C(AccentColor(), g_hc.on ? 1.f : .92f));
            auto col = hot ? OnAccent() : m.enabled ? T.text : T.gray;
            if (m.checked)
                c.Icon(L"\uE73E", {kMenuPad + 2, y, kMenuPad + 20, y + kMenuRow}, 10, col);
            c.Text(m.text, {kMenuPad + 21, y, w - 18, y + kMenuRow - 1}, 13.5f, col);
            if (!m.accel.empty())
                c.Text(m.accel, {20, y, w - kMenuPad - 11, y + kMenuRow - 1}, 12.5f, hot ? OnAccent(.85f) : m.enabled ? T.dim : T.gray, 400, DWRITE_TEXT_ALIGNMENT_TRAILING);
            y += kMenuRow;
        }
        c.Edge(w, h);
    }, P.at.scale);
}

static int PopupHit(int py) {
    float y = kMenuPad, v = py / P.at.scale;
    for (int i = 0; i < (int)P.items.size(); i++) {
        float h = P.items[i].Sep() ? kMenuSep : kMenuRow;
        if (v >= y && v < y + h)
            return P.items[i].Sep() || !P.items[i].enabled ? -1 : i;
        y += h;
    }
    return -1;
}

static void PopupInvoke(int i) {
    if (i < 0 || i >= (int)P.items.size() || !P.items[i].enabled)
        return;
    auto act = P.items[i].act;
    ClosePopup();
    if (act)
        RunLater(act);
}

static LRESULT PopupProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            int i = PopupHit(GET_Y_LPARAM(l));
            if (i != P.hot) {
                P.hot = i;
                PaintPopup();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (P.hot != -1) {
                P.hot = -1;
                PaintPopup();
            }
            return 0;
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
            PopupInvoke(PopupHit(GET_Y_LPARAM(l)));
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static LRESULT CALLBACK PopupMouseHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && (w == WM_LBUTTONDOWN || w == WM_RBUTTONDOWN || w == WM_MBUTTONDOWN)) {
        auto* e = (MSLLHOOKSTRUCT*)l;
        if (P.win.hwnd && !PtInRect(&P.rc, e->pt))
            RunLater(ClosePopup);
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static LRESULT CALLBACK PopupKeyHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && P.win.hwnd && (w == WM_KEYDOWN || w == WM_SYSKEYDOWN)) {
        DWORD vk = ((KBDLLHOOKSTRUCT*)l)->vkCode;
        if (vk == VK_ESCAPE) {
            RunLater(ClosePopup);
            return 1;
        }
        if (vk == VK_RETURN) {
            RunLater([i = P.hot] { i < 0 ? ClosePopup() : PopupInvoke(i); });
            return 1;
        }
        if (vk == VK_DOWN || vk == VK_UP) {
            RunLater([d = vk == VK_DOWN ? 1 : -1] {
                int n = (int)P.items.size();
                if (!P.win.hwnd || !n)
                    return;
                int i = P.hot < 0 && d < 0 ? 0 : P.hot;
                for (int k = 0; k < n; k++) {
                    i = ((i + d) % n + n) % n;
                    if (!P.items[i].Sep() && P.items[i].enabled)
                        break;
                }
                P.hot = i;
                PaintPopup();
            });
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

// Abre abaixo de (x, y) ou, com `above`, centralizado acima desse ponto.
static void OpenPopup(Menu items, int x, int y, int id, bool above) {
    ClosePopup();
    IslandYield(false);
    PeekClose();
    // Remove separadores repetidos ou nas pontas.
    for (size_t i = 0; i < items.size();) {
        if (items[i].Sep() && (i == 0 || i + 1 == items.size() || items[i - 1].Sep()))
            items.erase(items.begin() + i);
        else
            i++;
    }
    float w = 180, h = kMenuPad * 2;
    for (auto& m : items) {
        h += m.Sep() ? kMenuSep : kMenuRow;
        float tw = TextWidth(m.text, 13.5f) + 60 + (m.accel.empty() ? 0 : TextWidth(m.accel, 12.5f) + 24);
        w = std::max(w, std::min(tw, 380.f));
    }
    // O menu abre na tela do ponto, na escala dela; o que ele abrir, também.
    P.at = g_at = ScreenAt({x, y});
    const RECT mon = P.at.mon;
    int pw = (int)ceilf(w * P.at.scale), ph = (int)ceilf(h * P.at.scale), m = (int)(6 * P.at.scale);
    if (above) {
        x -= pw / 2;
        y -= ph;
    }
    x = std::clamp(x, (int)mon.left + m, std::max((int)mon.left + m, (int)mon.right - pw - m));
    y = std::clamp(y, (int)mon.top, std::max((int)mon.top, (int)mon.bottom - ph));
    P.rc = {x, y, x + pw, y + ph};
    P.items = std::move(items);
    P.id = id;
    HWND wnd = MakeWindow(L"MacUI.Menu", SafeProc<PopupProc>, kOverlayEx, WS_POPUP, P.rc);
    DWORD round = 2 /*DWMWCP_ROUND*/;
    DwmSetWindowAttribute(wnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
    P.win.Attach(wnd);
    P.win.SetTint(T.menu);
    P.win.SetGlass(0, 0, (float)pw, (float)ph, 0);
    PaintPopup();
    SetWindowPos(wnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    P.mouse = SetWindowsHookExW(WH_MOUSE_LL, PopupMouseHook, g_inst, 0);
    P.key = SetWindowsHookExW(WH_KEYBOARD_LL, PopupKeyHook, g_inst, 0);
    PaintBar();
}

// O clique que fecha um menu não deve reabri-lo logo em seguida.
static bool JustClosed(int id) {
    return P.closedId == id && GetTickCount64() - P.closedAt < 250;
}

////////////////////////////////////////////////////////////////////////////////
// Janela "Sobre o Windows"

struct About {
    GlassWin win;
    int hot = -1;
    bool active = true;
    std::vector<std::pair<std::wstring, std::wstring>> rows;
    std::wstring model, version;
} A;
constexpr float kAboutW = 529, kAboutH = 470;

static std::wstring Replace(std::wstring s, std::wstring_view a, std::wstring_view b) {
    for (size_t i; (i = s.find(a)) != s.npos;)
        s.replace(i, a.size(), b);
    return s;
}

static std::wstring CpuName() {
    std::wstring s = RegStringLM(L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", L"ProcessorNameString");
    for (auto t : {L"(R)", L"(TM)", L" CPU", L" Processor"})
        s = Replace(s, t, L"");
    if (size_t i = s.find(L" @"); i != s.npos)
        s.resize(i);
    if (size_t i = s.find(L"Gen "); i != s.npos && i < 8)
        s.erase(0, i + 4);
    s = Replace(s, L"  ", L" ");
    StrTrimW(s.data(), L" ");
    return s.c_str();
}

static std::wstring GpuName() {
    com_ptr<IDXGIFactory1> f;
    std::wstring best;
    SIZE_T mem = 0;
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(f.put()))))
        return best;
    com_ptr<IDXGIAdapter1> a;
    for (UINT i = 0; f->EnumAdapters1(i, a.put()) == S_OK; i++) {
        DXGI_ADAPTER_DESC1 d;
        if (SUCCEEDED(a->GetDesc1(&d)) && !(d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) && (best.empty() || d.DedicatedVideoMemory > mem)) {
            best = d.Description;
            mem = d.DedicatedVideoMemory;
        }
        a = nullptr;
    }
    return Replace(Replace(Replace(best, L"(R)", L""), L"(TM)", L""), L" GPU", L"");
}

static std::wstring DiskName() {
    WCHAR win[MAX_PATH];
    GetWindowsDirectoryW(win, MAX_PATH);
    WCHAR vol[] = L"\\\\.\\C:";
    vol[4] = win[0];
    DWORD n;
    std::wstring r;
    HANDLE h = CreateFileW(vol, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return r;
    STORAGE_DEVICE_NUMBER num{};
    BOOL ok = DeviceIoControl(h, IOCTL_STORAGE_GET_DEVICE_NUMBER, nullptr, 0, &num, sizeof num, &n, nullptr);
    CloseHandle(h);
    if (!ok)
        return r;
    h = CreateFileW((L"\\\\.\\PhysicalDrive" + std::to_wstring(num.DeviceNumber)).c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return r;
    BYTE geo[256]{};
    if (DeviceIoControl(h, IOCTL_DISK_GET_DRIVE_GEOMETRY_EX, nullptr, 0, geo, sizeof geo, &n, nullptr)) {
        double gb = double(((DISK_GEOMETRY_EX*)geo)->DiskSize.QuadPart) / 1e9;
        STORAGE_PROPERTY_QUERY q{StorageDeviceSeekPenaltyProperty, PropertyStandardQuery};
        DEVICE_SEEK_PENALTY_DESCRIPTOR sp{};
        bool ssd = DeviceIoControl(h, IOCTL_STORAGE_QUERY_PROPERTY, &q, sizeof q, &sp, sizeof sp, &n, nullptr) && !sp.IncursSeekPenalty;
        WCHAR b[64];
        if (gb >= 950)
            swprintf_s(b, L"%.*f TB", fabs(gb / 1000 - round(gb / 1000)) < .06 ? 0 : 1, gb / 1000);
        else
            swprintf_s(b, L"%.0f GB", gb);
        r = FillIn(ssd ? Tr(L"SSD de {0}", L"{0} SSD") : Tr(L"Disco de {0}", L"{0} Hard Drive"), b);
    }
    CloseHandle(h);
    return r;
}

static std::wstring WindowsVersion() {
    PCWSTR k = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
    DWORD ubr = 0, cb = 4;
    RegGetValueW(HKEY_LOCAL_MACHINE, k, L"UBR", RRF_RT_REG_DWORD | RRF_SUBKEY_WOW6464KEY, nullptr, &ubr, &cb);
    return Tr(L"Versão ", L"Version ") + RegStringLM(k, L"DisplayVersion") + Tr(L" (Compilação ", L" (Build ") + RegStringLM(k, L"CurrentBuild") + L"." + std::to_wstring(ubr) + L")";
}

static void LoadAboutInfo() {
    PCWSTR bios = L"HARDWARE\\DESCRIPTION\\System\\BIOS";
    A.model = S.aboutModel;
    if (A.model.empty()) {
        std::wstring man = RegStringLM(bios, L"SystemManufacturer"), prod = RegStringLM(bios, L"SystemProductName");
        A.model = Lower(prod).starts_with(Lower(man)) ? prod : man + L" " + prod;
    }
    A.version = S.aboutVersion.empty() ? WindowsVersion() : S.aboutVersion;
    ULONGLONG kb = 0;
    GetPhysicallyInstalledSystemMemory(&kb);
    A.rows = {{Tr(L"Processador:", L"Processor:"), CpuName()},
              {Tr(L"Memória:", L"Memory:"), std::to_wstring((kb + (1 << 19)) >> 20) + L" GB RAM"},
              {Tr(L"Gráficos:", L"Graphics:"), GpuName()},
              {Tr(L"Armazenamento:", L"Storage:"), DiskName()}};
}

constexpr Rect kAboutBtn[2] = {{85, 418, 270, 445}, {280, 418, 443, 445}};

static void PaintAbout() {
    float s = GetDpiForWindow(A.win.hwnd) / 96.f;
    A.win.Paint((int)(kAboutW * s), (int)(kAboutH * s), [&](Canvas& c) {
        // Reflexos em tom pastel, como na referência.
        if (!T.dark && !g_hc.on) {
            auto g = c.Gradient({0, 40}, {kAboutW, kAboutH}, {{0, C(0xFFFFFF, .85f)}, {.22f, C(0xDDE3F4, .55f)}, {.45f, C(0xD9D3EC, .5f)}, {.62f, C(0xF3EFF3, .6f)}, {.8f, C(0xD6E4F3, .55f)}, {1, C(0xE0DCEE, .6f)}});
            c.dc->FillRectangle({0, 0, kAboutW, kAboutH}, g.get());
        }
        if (!g_hc.on)
            c.dc->FillRectangle({0, 0, kAboutW, 36}, c.Brush(T.dark ? C(0xFFFFFF, .05f) : C(0xFFFFFF, .55f)).get());
        c.dc->FillRectangle({0, 36, kAboutW, 37}, c.Brush(Ink(C(0x000000, .07f))).get());
        DrawTrafficLights(c, S.buttonsLeft ? 20 : kAboutW - 60, 18, A.active, A.hot >= 0 && A.hot < 3 ? A.hot : -1, -1, T.dark, false, false, !S.buttonsLeft);
        c.Center(Tr(L"Sobre o Windows", L"About Windows"), {80, 0, kAboutW - 80, 36}, 14, T.text, 600);

        float mid = kAboutW / 2;
        Rect logo{mid - 61, 66, mid + 61, 188};
        for (int i = 6; i > 0 && !g_hc.on; i--)
            c.Fill({logo.left - i, logo.top + 2.f, logo.right + i, logo.bottom + 2.f + i}, 22.f + i, C(0x3C4670, .018f));
        DrawPanes(c, logo, 5, 22, 3, [&](ID2D1Geometry* g, Rect p, int i) {
            if (g_hc.on)
                return c.dc->FillGeometry(g, c.Brush(T.text).get());
            auto b = c.Gradient({p.left, p.top}, {p.right, p.bottom}, {{0, C(0xFFFFFF, .95f)}, {.55f, C(i & 1 ? 0xE2E6F4 : 0xE9E9F5, .92f)}, {1, C(0xD3D8EA, .92f)}});
            c.dc->FillGeometry(g, b.get());
            c.dc->DrawGeometry(g, c.Brush(C(0xFFFFFF)).get(), 1.4f);
        });
        c.Center(L"Windows", {20, 200, kAboutW - 20, 232}, 24, T.text, 700);
        c.Center(A.model, {20, 229, kAboutW - 20, 253}, 17, T.text, 600);
        c.Center(A.version, {20, 254, kAboutW - 20, 275}, 14, T.text);
        c.Center(S.aboutTagline, {20, 275, kAboutW - 20, 296}, 14, T.text);
        float y = 312;
        for (auto& r : A.rows) {
            c.Text(r.first, {20, y, 183, y + 21}, 14, T.text, 600, DWRITE_TEXT_ALIGNMENT_TRAILING);
            c.Text(r.second, {191, y, kAboutW - 14, y + 21}, 14, T.text);
            y += 21.4f;
        }
        PCWSTR label[] = {Tr(L"Atualização de Software…", L"Software Update…"), Tr(L"Relatório do Sistema…", L"System Report…")};
        for (int i = 0; i < 2; i++) {
            Rect r = kAboutBtn[i];
            if (!g_hc.on)
                c.Fill({r.left, r.top + 1, r.right, r.bottom + 1}, 6, C(0x000000, .12f));
            c.Plate(r, 6, T.dark ? A.hot == 10 + i ? C(0x6B6F78) : C(0x5B5E66) : A.hot == 10 + i ? C(0xF2F4F8) : C(0xFFFFFF), A.hot == 10 + i);
            c.Center(label[i], r, 13.5f, T.text);
        }
        c.Edge(kAboutW, kAboutH);
    }, s);
}

static int AboutHit(HWND h, POINT p) {
    float s = GetDpiForWindow(h) / 96.f, x = p.x / s, y = p.y / s;
    const float first = S.buttonsLeft ? 10 : kAboutW - 70;
    if (y > 8 && y < 28 && x > first && x < first + 60)
        return LightAt(std::min(2, (int)((x - first) / 20)), !S.buttonsLeft);
    for (int i = 0; i < 2; i++) {
        auto& r = kAboutBtn[i];
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom)
            return 10 + i;
    }
    return -1;
}

static LRESULT AboutProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_NCCALCSIZE:
            if (w)
                return 0;
            break;
        case WM_NCHITTEST: {
            POINT p{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ScreenToClient(h, &p);
            return AboutHit(h, p) >= 0 ? HTCLIENT : p.y < 36 * (int)GetDpiForWindow(h) / 96 ? HTCAPTION : HTCLIENT;
        }
        case WM_NCACTIVATE:
            A.active = w;
            if (A.win.hwnd)
                PaintAbout();
            return TRUE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            int i = AboutHit(h, {GET_X_LPARAM(l), GET_Y_LPARAM(l)});
            if (i != A.hot) {
                A.hot = i;
                PaintAbout();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            A.hot = -1;
            PaintAbout();
            return 0;
        case WM_LBUTTONUP:
            switch (AboutHit(h, {GET_X_LPARAM(l), GET_Y_LPARAM(l)})) {
                case 0:
                    PostMessageW(h, WM_CLOSE, 0, 0);
                    break;
                case 1:
                    ShowWindow(h, SW_MINIMIZE);
                    break;
                case 10:
                    Open(L"ms-settings:windowsupdate");
                    break;
                case 11:
                    Open(L"msinfo32.exe");
                    break;
            }
            return 0;
        case WM_KEYDOWN:
            if (w == VK_ESCAPE)
                PostMessageW(h, WM_CLOSE, 0, 0);
            return 0;
        case WM_DPICHANGED: {
            RECT* r = (RECT*)l;
            SetWindowPos(h, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            A.win.SetGlass(0, 0, (float)(r->right - r->left), (float)(r->bottom - r->top), 0);
            PaintAbout();
            return 0;
        }
        case WM_CLOSE:
            A.win.Destroy();
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void OpenAbout() {
    if (A.win.hwnd) {
        ActivateWindow(A.win.hwnd);
        return;
    }
    LoadAboutInfo();
    const RECT mon = g_at.mon;
    int w = (int)(kAboutW * g_at.scale), h = (int)(kAboutH * g_at.scale);
    int x = (mon.left + mon.right - w) / 2, y = mon.top + (int)((mon.bottom - mon.top - h) * .4f);
    HWND wnd = MakeWindow(L"MacUI.About", SafeProc<AboutProc>, WS_EX_NOREDIRECTIONBITMAP | WS_EX_APPWINDOW,
                          WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, {x, y, x + w, y + h});
    SetWindowTextW(wnd, Tr(L"Sobre o Windows", L"About Windows"));
    A.win.Attach(wnd);
    A.win.SetTint(T.about);
    A.win.SetGlass(0, 0, (float)w, (float)h, 0);
    PaintAbout();
    SetWindowPos(wnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    ShowWindow(wnd, SW_SHOW);
    SetForegroundWindow(wnd);
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: o que mostrar e quando
//
// Só a decisão, sem janelas nem relógio: quem chama informa a hora, em milissegundos. Um
// aviso curto (o volume e, mais adiante, aparelhos, energia e notificações) cobre a
// atividade contínua, a música, e depois devolve o lugar a ela.

// Do menos para o mais importante: o mais importante passa à frente do que está à mostra.
enum class Notice { Device, Notification, Alert, User };

////////////////////////////////////////////////////////////////////////////////
// Notificações: o que vem do Windows e o que é novidade
//
// O texto das notificações é da pessoa. Ele só existe na memória, enquanto o aviso dura:
// nada aqui vai para disco nem para o registro do mod, e a memória é apagada ao soltar.

static void Wipe(std::wstring& s) {
    if (!s.empty())
        SecureZeroMemory(s.data(), s.size() * sizeof(wchar_t));
    s.clear();
}

// Uma notificação como a leitura a entrega. O conteúdo só vem para as que ainda não eram
// conhecidas, e nunca com a opção de escondê-lo ligada.
struct NoteItem {
    uint32_t id = 0;
    ULONGLONG age = 0;  // há quantos ms chegou
    std::wstring aumid, app, title, text;
    bool banner = true;  // a pessoa deixa este app mostrar aviso na tela
    std::vector<uint64_t> marks;  // resumos dos textos, o do título primeiro
    ~NoteItem() {
        Wipe(title);
        Wipe(text);
    }
};

struct NoteList {
    enum Access { Allowed, Denied, Failed } access = Failed;
    bool quiet = false;  // Não Perturbe, apresentação ou jogo: o Windows não mostraria o aviso
    std::vector<NoteItem> items;
};

// Uma notificação na ilha.
struct NoteCard {
    uint32_t id = 0;
    std::wstring aumid, app, title, text;
    std::vector<uint64_t> marks;
    AppPtr entry;  // o app instalado, pelo ícone e para abrir
    ~NoteCard() {
        Wipe(title);
        Wipe(text);
    }
};
using NoteCards = std::vector<std::shared_ptr<NoteCard>>;  // a mais nova primeiro

constexpr DWORD kNoteFresh = 30000;  // o que é mais antigo que isto já não é novidade
constexpr DWORD kNoteMax = 60000;    // sem nada novo, o aviso sai mesmo com o mouse em cima
constexpr DWORD kNoteTurn = 20000;   // depois disto, um aparelho à espera tem a vez
constexpr size_t kNoteRows = 3;

// Decide o que é novidade. Não lê o relógio nem o sistema: recebe tudo.
struct NoteRules {
    std::set<uint32_t> seen;  // as que já foram tratadas (só os números)
    bool baseline = true;     // a próxima leitura só anota o que já existe
    ULONGLONG quietUntil = 0;

    // Devolve as que vale a pena mostrar, da mais antiga à mais nova, e em `gone` as que
    // saíram da central do Windows.
    std::vector<NoteItem> Take(const NoteList& list, bool hidden, ULONGLONG t, std::vector<uint32_t>& gone) {
        std::vector<NoteItem> fresh;
        if (list.access != NoteList::Allowed) {
            if (list.access == NoteList::Denied)
                baseline = true;  // ao ser permitido, o que já existir não é notícia
            return fresh;
        }
        std::set<uint32_t> now;
        for (auto& i : list.items)
            now.insert(i.id);
        for (uint32_t id : seen)
            if (!now.contains(id))
                gone.push_back(id);
        const bool silent = baseline || hidden || list.quiet || t < quietUntil;
        for (auto& i : list.items)
            if (!silent && !seen.contains(i.id) && i.banner && i.age <= kNoteFresh)
                fresh.push_back(i);
        std::sort(fresh.begin(), fresh.end(), [](const NoteItem& a, const NoteItem& b) { return a.id < b.id; });
        seen = std::move(now);
        baseline = false;
        return fresh;
    }
};

// Uma linha do cartão com várias notificações. Com um app só, são as mais novas; com
// vários, a mais nova de cada um, e `same` diz quantas ele tem.
struct NoteRow {
    std::shared_ptr<NoteCard> card;
    int same = 1;
};

static std::wstring NoteApp(const NoteCard& c) { return c.aumid.empty() ? c.app : c.aumid; }

static bool OneApp(const NoteCards& cards) {
    return std::all_of(cards.begin(), cards.end(), [&](auto& c) { return NoteApp(*c) == NoteApp(*cards.front()); });
}

static std::vector<NoteRow> NoteRows(const NoteCards& cards) {
    std::vector<NoteRow> rows;
    const bool one = !cards.empty() && OneApp(cards);
    for (auto& c : cards) {
        auto i = std::find_if(rows.begin(), rows.end(), [&](const NoteRow& r) { return NoteApp(*r.card) == NoteApp(*c); });
        if (!one && i != rows.end())
            i->same++;
        else if (rows.size() < kNoteRows)
            rows.push_back({c, 1});
    }
    return rows;
}

// Quantas não têm linha nem contam em uma.
static int NoteMore(const NoteCards& cards, const std::vector<NoteRow>& rows) {
    int n = (int)cards.size();
    for (auto& r : rows)
        n -= r.same;
    return n;
}

struct IslandEvent {
    Notice kind = Notice::User;
    std::wstring group;  // os do mesmo grupo (um app, o controle de volume) viram um só
    std::wstring title, text;
    DWORD ms = 4000;  // quanto fica à mostra
    int count = 1;    // quantos avisos se juntaram neste
    ULONGLONG at = 0;  // quando chegou
    // Os avisos do sistema. Sem ícone, é o indicador com a barra: volume ou brilho.
    PCWSTR glyph = nullptr;
    int level = -1;             // bateria, de 0 a 100: desenha o anel
    bool dim = false;           // o que se desligou
    bool warn = false;          // bateria fraca
    std::wstring about;         // de que aparelho ou unidade fala
    std::function<void()> act;  // o que o botão do aviso faz
    // Notificações: vários avisos viram um cartão só, e nenhum se perde no caminho.
    NoteCards cards;
    // Uma pergunta, com dois botões: o que o aviso faz e o que a recusa faz.
    PCWSTR ok = nullptr, no = nullptr;
    std::function<void()> refuse;
    ULONGLONG shownAt = 0;  // quando ganhou a última novidade à mostra
    ULONGLONG since = 0;    // desde quando está à mostra sem parar
    bool turn = false;      // um aparelho que já esperou: a notificação não passa à frente
};

enum class IslandView { Hidden, Idle, Compact, Event, Card };

constexpr DWORD kPausedLinger = 30000;  // a música pausada ainda fica um tempo à mão
constexpr DWORD kGoneLinger = 700;      // um app que troca de faixa some por um instante
constexpr DWORD kStaleNotice = 60000;   // o que esperou demais já não diz nada
constexpr DWORD kAfterHover = 1500;     // depois que o mouse sai de um aviso
constexpr DWORD kResume = 1500;         // o mínimo que um aviso interrompido volta a ficar
constexpr size_t kMaxWaiting = 16;

struct IslandQueue {
    std::optional<IslandEvent> now;   // o aviso à mostra
    std::deque<IslandEvent> waiting;  // na ordem em que vão aparecer
    ULONGLONG until = 0;              // quando o aviso à mostra sai
    bool hover = false;               // o mouse está sobre a ilha: o aviso não vence
    bool expanded = false;            // o cartão da mídia está aberto
    // A atividade contínua.
    bool media = false, playing = false, played = false;
    ULONGLONG pausedAt = 0, goneAt = 0;

    void Publish(IslandEvent e, ULONGLONG t) {
        e.at = t;
        auto same = [&](const IslandEvent& o) { return !e.group.empty() && o.kind == e.kind && o.group == e.group; };
        if (now && same(*now)) {
            Join(e, *now);
            e.since = now->since;
            // Notificações uma atrás da outra não podem segurar para sempre um aparelho.
            if (e.kind == Notice::Notification && t >= e.since + kNoteTurn) {
                auto d = std::find_if(waiting.begin(), waiting.end(), [](const IslandEvent& o) { return o.kind == Notice::Device; });
                if (d != waiting.end()) {
                    IslandEvent device = std::move(*d);
                    waiting.erase(d);
                    device.turn = true;
                    now.reset();
                    e.since = 0;
                    Wait(std::move(e), true);
                    return Show(std::move(device), t);
                }
            }
            Show(std::move(e), t);
            return;
        }
        for (auto& w : waiting)
            if (same(w)) {
                Join(e, w);
                w = std::move(e);
                return;
            }
        // Com o cartão aberto a pessoa está usando os controles: só o urgente o cobre.
        if (expanded && e.kind < Notice::Alert)
            return Wait(std::move(e), false);
        if (!now)
            return Show(std::move(e), t);
        // Volume e brilho são um indicador só: a última ação da pessoa é a que vale.
        if (e.kind == Notice::User && now->kind == Notice::User)
            return Show(std::move(e), t);
        if (e.kind <= now->kind || (e.kind == Notice::Notification && now->turn))
            return Wait(std::move(e), false);
        // O interrompido volta depois, pelo tempo que faltava. Uma ação da pessoa já passou.
        if (now->kind != Notice::User && until >= t + 500) {
            IslandEvent back = std::move(*now);
            back.ms = std::max((DWORD)(until - t), kResume);
            back.at = t;
            Wait(std::move(back), true);
        }
        Show(std::move(e), t);
    }

    // Tira o que venceu e traz o próximo.
    void Advance(ULONGLONG t) {
        if (now && ((!hover && t >= until) || (now->kind == Notice::Notification && t >= now->shownAt + kNoteMax)))
            now.reset();
        while (!now && !waiting.empty() && !(expanded && waiting.front().kind < Notice::Alert)) {
            IslandEvent e = std::move(waiting.front());
            waiting.pop_front();
            if (e.kind == Notice::Alert || t - e.at <= kStaleNotice) {
                e.since = 0;
                Show(std::move(e), t);
            }
        }
        if (goneAt && t - goneAt >= kGoneLinger) {
            goneAt = 0;
            played = expanded = false;
        }
    }

    // Há uma sessão de mídia (`has`) e ela está tocando (`play`).
    void Media(bool has, bool play, ULONGLONG t) {
        if (!has) {
            if (media) {
                if (MediaVisible(t))
                    goneAt = t;
                else  // já não aparecia: não volta por um instante só porque o app fechou
                    played = expanded = false;
                if (playing)
                    pausedAt = t;
                media = playing = false;
            }
            return;
        }
        if (playing && !play)
            pausedAt = t;
        media = true;
        goneAt = 0;
        playing = play;
        played |= play;
    }

    // Só aparece a música que se ouviu: a tocando, ou pausada há pouco.
    bool MediaVisible(ULONGLONG t) const {
        if (media)
            return playing || (played && t - pausedAt < kPausedLinger);
        return goneAt && played && t - goneAt < kGoneLinger;
    }

    void Hover(bool on, ULONGLONG t) {
        if (hover && !on && now)
            until = std::max(until, t + kAfterHover);
        hover = on;
    }

    void Expand(bool on, ULONGLONG t) {
        expanded = on && (media || goneAt);
        Advance(t);
    }

    // O aviso de um grupo, à mostra ou na espera.
    IslandEvent* Find(const std::wstring& group) {
        if (now && now->group == group)
            return &*now;
        for (auto& w : waiting)
            if (w.group == group)
                return &w;
        return nullptr;
    }

    // Retira os avisos que deixaram de valer. Devolve se algum saiu.
    bool Remove(const std::function<bool(const IslandEvent&)>& which, ULONGLONG t) {
        size_t before = waiting.size();
        std::erase_if(waiting, which);
        bool removed = waiting.size() != before;
        if (now && which(*now)) {
            now.reset();
            removed = true;
        }
        if (removed)
            Advance(t);
        return removed;
    }

    // Tira do cartão as notificações que saíram (dispensadas aqui ou na central do Windows).
    bool DropCards(const std::function<bool(const NoteCard&)>& which, ULONGLONG t) {
        bool dropped = false;
        auto clean = [&](IslandEvent& e) {
            dropped |= std::erase_if(e.cards, [&](auto& c) { return which(*c); }) > 0;
        };
        if (now && !now->cards.empty()) {
            clean(*now);
            if (now->cards.empty())
                now.reset(), hover = false;
        }
        for (auto& w : waiting)
            clean(w);
        std::erase_if(waiting, [](const IslandEvent& e) { return e.group == L"note" && e.cards.empty(); });
        if (dropped)
            Advance(t);
        return dropped;
    }

    // O aviso à mostra ganhou algo para ler: fica pelo menos até `t`.
    void Keep(const IslandEvent* e, ULONGLONG t) {
        if (now && e == &*now)
            until = std::max(until, t);
    }

    // Fecha o aviso à mostra sem esperar.
    void Dismiss(ULONGLONG t) {
        now.reset();
        hover = false;
        Advance(t);
    }

    IslandView View(ULONGLONG t, bool always) const {
        if (now)
            return IslandView::Event;
        if (expanded && (media || goneAt))
            return IslandView::Card;
        if (MediaVisible(t))
            return IslandView::Compact;
        return always ? IslandView::Idle : IslandView::Hidden;
    }

    // Quando algo muda sozinho, ou 0 se nada vai mudar.
    ULONGLONG Due(ULONGLONG t) const {
        ULONGLONG due = 0;
        auto at = [&](ULONGLONG v) {
            if (v > t && (!due || v < due))
                due = v;
        };
        if (now && !hover)
            at(std::max(until, t + 1));
        if (now && now->kind == Notice::Notification)
            at(std::max(now->shownAt + kNoteMax, t + 1));
        if (media && !playing && played)
            at(pausedAt + kPausedLinger);
        if (goneAt)
            at(goneAt + kGoneLinger);
        return due;
    }

private:
    // As notificações que chegam se somam às que já estavam, na frente delas.
    static void Join(IslandEvent& fresh, const IslandEvent& old) {
        fresh.count += old.count;
        fresh.cards.insert(fresh.cards.end(), old.cards.begin(), old.cards.end());
    }
    void Show(IslandEvent e, ULONGLONG t) {
        until = t + e.ms;
        e.shownAt = t;
        if (!e.since)
            e.since = t ? t : 1;
        now = std::move(e);
    }
    // Por importância e, entre os iguais, na ordem de chegada. `first`: à frente dos iguais.
    void Wait(IslandEvent e, bool first) {
        auto i = std::find_if(waiting.begin(), waiting.end(), [&](const IslandEvent& o) { return first ? o.kind <= e.kind : o.kind < e.kind; });
        waiting.insert(i, std::move(e));
        if (waiting.size() > kMaxWaiting) {  // sai o mais antigo dos menos importantes
            Notice low = waiting.back().kind;
            waiting.erase(std::find_if(waiting.begin(), waiting.end(), [&](const IslandEvent& o) { return o.kind == low; }));
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: o que vale a pena avisar
//
// Aparelhos, energia, rede, brilho e unidades mandam observações, muitas vezes repetidas
// ou fora de ordem. Aqui se decide o que é uma mudança que a pessoa precisa ver. Como a
// fila, não tem janelas nem relógio: quem chama informa a hora, em milissegundos.

constexpr DWORD kStartQuiet = 5000;    // na partida, o que se descobre não é mudança
constexpr DWORD kWakeQuiet = 10000;    // nem logo depois de acordar
constexpr DWORD kWakeLink = 20000;     // o Wi-Fi demora mais a voltar
constexpr DWORD kReturn = 30000;       // quem estava antes do repouso pode voltar sem aviso
constexpr DWORD kBtHold = 4000;        // uma desconexão espera: reconectar na hora não é notícia
constexpr DWORD kPlugHold = 8000;      // um carregador com mau contato avisa uma vez
constexpr DWORD kOutputSettle = 1500;  // a saída de som pode trocar duas vezes seguidas
constexpr DWORD kOutputBt = 3000;      // com um fone no meio, o aviso dele vem primeiro
constexpr DWORD kOutputMerge = 12000;  // saída e aparelho mudando juntos são um aviso só
constexpr DWORD kLinkUp = 2000, kLinkDown = 6000;  // trocar de ponto de acesso não é notícia
constexpr DWORD kPowerSettle = 3000;   // ao trocar de fonte, o brilho muda sozinho
constexpr DWORD kBatteryAsk[] = {800, 1500, 2500, 2500};  // a carga pode demorar a chegar

// Uma notícia da vigia dos aparelhos Bluetooth, que tem uma lista clássica e outra de
// baixa energia.
struct BtSignal {
    enum Kind { Added, Updated, Removed, Listed, Reset };  // Listed: a lista inicial acabou
    Kind kind = Added;
    bool le = false;
    std::wstring id;
    std::optional<bool> on, paired;
    std::optional<GUID> container;  // o mesmo nas duas listas, para o mesmo aparelho
    std::wstring name;
    PCWSTR glyph = nullptr;
};

struct WifiLink {
    bool connected = false;
    std::wstring name;
};
struct AudioEnd {
    std::wstring id, name;
    GUID container{};  // o mesmo do aparelho Bluetooth, quando a saída é um fone
    PCWSTR glyph = L"\uE7F5";
};

static std::wstring GuidText(const GUID& g) {
    WCHAR b[40]{};
    if (!IsEqualGUID(g, GUID{}))
        StringFromGUID2(g, b, 40);
    return b;
}

// Só abre a pasta no Explorador: nada do que a unidade trouxer é executado.
static void OpenDrive(wchar_t letter) {
    WCHAR windows[MAX_PATH]{};
    GetWindowsDirectoryW(windows, MAX_PATH);
    const wchar_t root[] = {letter, L':', L'\\', 0};
    Open(std::wstring(windows) + L"\\explorer.exe", root);
}

struct NoticeRules {
    // O que sai: avisos novos, avisos que deixaram de valer e perguntas pela bateria.
    std::vector<IslandEvent> out;
    std::vector<std::pair<std::wstring, std::wstring>> retract;  // grupo (começo) e, se houver, de quem
    struct Ask {
        std::wstring group;
        ULONGLONG at;
        size_t step;
    };
    std::vector<Ask> asks;
    bool readLink = false;  // hora de reler o Wi-Fi
    // As opções.
    bool showBt = true, showPower = true, showOther = true;

    bool asleep = false;  // suspenso ou com a tela apagada
    ULONGLONG quietUntil = 0, woke = 0;
    bool Quiet(ULONGLONG t) const { return asleep || t < quietUntil; }
    bool Back(ULONGLONG t) const { return woke && t < woke + kReturn; }

    void Start(ULONGLONG t) { quietUntil = t + kStartQuiet; }

    void Sleep() {
        if (!asleep)
            sleptWith = output.id;
        asleep = true;
        for (auto& [key, d] : devs) {
            d.sleeping |= d.shown;
            if (d.offAt)
                d.shown = false, d.offAt = 0;
        }
        outNext.reset();
        linkNext.reset();
        plugHold = 0;
        asks.clear();
    }

    void Wake(ULONGLONG t) {
        asleep = false;
        woke = t;
        quietUntil = t + kWakeQuiet;
        linkQuiet = linkRead = t + kWakeLink;
        adopt = true;
    }

    // --- Bluetooth -----------------------------------------------------------------
    // O mesmo fone aparece nas duas listas. Vale o aparelho: conectado em qualquer uma.
    struct End {
        std::wstring key, name;
        bool on = false, paired = false, le = false;
        PCWSTR glyph = nullptr;
        GUID container{};
    };
    struct Dev {
        bool shown = false;     // o que a pessoa já sabe
        bool sleeping = false;  // estava conectado antes do repouso
        ULONGLONG offAt = 0;    // uma desconexão esperando confirmação
        ULONGLONG changed = 0;
        std::wstring name;
        PCWSTR glyph = nullptr;
        GUID container{};
    };
    std::map<std::wstring, End> ends;
    std::map<std::wstring, Dev> devs;
    bool listed[2]{};
    bool radio = true;

    void Bluetooth(const BtSignal& s, ULONGLONG t) {
        if (s.kind == BtSignal::Listed) {
            listed[s.le] = true;
            return;
        }
        if (s.kind == BtSignal::Reset) {  // a vigia recomeçou: a lista nova não é notícia
            listed[s.le] = false;
            std::erase_if(ends, [&](auto& e) { return e.second.le == s.le; });
            return;
        }
        std::wstring id = (s.le ? L"L" : L"C") + s.id;
        if (s.kind != BtSignal::Added && !ends.contains(id))
            return;
        End& e = ends[id];
        e.le = s.le;
        if (s.on)
            e.on = *s.on;
        if (s.paired)
            e.paired = *s.paired;
        if (s.container)
            e.container = *s.container;
        if (!s.name.empty())
            e.name = s.name;
        if (s.glyph)
            e.glyph = s.glyph;
        if (s.kind == BtSignal::Removed)
            e.on = e.paired = false;
        std::wstring before = e.key;
        e.key = GuidText(e.container);
        if (e.key.empty())
            e.key = id;
        std::wstring key = e.key;
        Dev& d = devs[key];
        d.container = e.container;
        // Vale o nome e o ícone da lista clássica; a outra completa o que faltar.
        if (d.name.empty() || !e.le)
            d.name = e.name;
        if (e.glyph && (!d.glyph || !wcscmp(d.glyph, L"\uE702") || (!e.le && wcscmp(e.glyph, L"\uE702"))))
            d.glyph = e.glyph;
        if (s.kind == BtSignal::Removed)
            ends.erase(id);
        if (!before.empty() && before != key)
            Union(before, t, true);
        Union(key, t, !listed[s.le]);
    }

    void Radio(bool on) {
        radio = on;
        if (on)
            return;
        for (auto& [key, d] : devs)
            if (d.offAt)
                d.shown = false, d.offAt = 0;
        Retract(L"bt:");  // desligar o rádio não é uma fila de despedidas
    }

    // --- Energia e brilho ----------------------------------------------------------
    bool powerSeen = false, plugged = false, told = false, low20 = false, low10 = false;
    int battery = -1, bright = -1;
    ULONGLONG plugHold = 0, powerAt = 0, brightAt = 0;

    void Power(int level, bool ac, ULONGLONG t) {
        bool changed = powerSeen && ac != plugged;
        plugged = ac;
        battery = level;
        if (changed) {
            powerAt = t;
            if (brightAt && t - brightAt < 1500)  // o brilho mudou por causa da troca
                Retract(L"brightness");
        }
        if (!powerSeen) {
            powerSeen = true;
            told = ac;
            low20 = !ac && level >= 0 && level <= 20;
            low10 = !ac && level >= 0 && level <= 10;
            return;
        }
        if (level < 0)  // sem bateria, não há o que dizer
            return;
        // Cada limite avisa uma vez por descarga. Volta a valer com a carga acima dele.
        if (level > 25 || (ac && level > 20))
            low20 = false;
        if (level > 15 || (ac && level > 10))
            low10 = false;
        if (ac)
            Retract(L"low");
        if (Quiet(t)) {  // um limite cruzado agora avisa depois do silêncio
            told = ac;
            plugHold = 0;
            return;
        }
        bool low = false;
        if (!ac && level <= 10 && !low10)
            low = low10 = low20 = true;
        else if (!ac && level <= 20 && !low20)
            low = low20 = true;
        if (low) {
            Retract(L"power");
            if (showPower) {
                IslandEvent e;
                e.kind = Notice::Alert;
                e.group = L"low";
                e.title = Tr(L"Bateria fraca", L"Low battery");
                e.text = Tr(L"Ligue o carregador", L"Plug in the charger");
                e.glyph = L"\uE7BA";
                e.level = level;
                e.warn = true;
                e.ms = 8000;
                out.push_back(std::move(e));
            }
            told = ac;
        }
        if (changed) {
            if (t >= plugHold && ac != told)
                Plug();
            plugHold = t + kPlugHold;
        }
    }

    // O brilho guardado pelo Windows mudou. Devolve se foi a pessoa que mudou.
    bool Brightness(int level, bool ac, ULONGLONG t) {
        bool first = bright < 0, same = level == bright;
        bright = level;
        if (first || same)
            return false;
        if (ac != plugged)  // a fonte está trocando e o aviso dela ainda não chegou
            powerAt = t;
        if (Quiet(t) || (powerAt && t < powerAt + kPowerSettle))
            return false;
        brightAt = t;
        return true;
    }

    // --- Saída de som --------------------------------------------------------------
    AudioEnd output;
    std::optional<AudioEnd> outNext;
    ULONGLONG outAt = 0, outSeen = 0;  // quando avisar e quando a troca aconteceu
    std::wstring sleptWith;
    bool haveOutput = false;

    void Output(const AudioEnd& o, ULONGLONG t) {
        if (o.id.empty())
            return;
        if (!haveOutput || o.id == output.id) {
            haveOutput = true;
            output = o;
            outNext.reset();
            return;
        }
        if (outNext && outNext->id == o.id)
            return;
        outNext = o;
        outSeen = t;
        outAt = t + (KnownBt(o.container) || KnownBt(output.container) ? kOutputBt : kOutputSettle);
    }

    // --- Wi-Fi ---------------------------------------------------------------------
    WifiLink link;
    std::optional<WifiLink> linkNext;
    ULONGLONG linkAt = 0, linkQuiet = 0, linkRead = 0;
    bool haveLink = false, adopt = false;

    void Link(const WifiLink& l, ULONGLONG t) {
        if (!haveLink) {
            haveLink = true;
            link = l;
            return;
        }
        if (asleep)
            return;
        if (t < linkQuiet) {  // voltando do repouso: a rede ainda está se ajeitando
            if (l.connected)
                link = l, adopt = false;
            linkNext.reset();
            return;
        }
        if (adopt || t < quietUntil) {
            adopt = false;
            link = l;
            linkNext.reset();
            return;
        }
        if (l.connected == link.connected && (!l.connected || l.name.empty() || l.name == link.name)) {
            linkNext.reset();
            return;
        }
        if (linkNext && linkNext->connected == l.connected && linkNext->name == l.name)
            return;
        linkNext = l;
        linkAt = t + (l.connected ? kLinkUp : kLinkDown);
    }

    // --- Unidades removíveis -------------------------------------------------------
    struct Drive {
        bool gone = false, slept = false;
    };
    std::map<wchar_t, Drive> drives;

    void DriveIn(wchar_t letter, const std::wstring& label, ULONGLONG t) {
        auto i = drives.find(letter);
        bool back = i != drives.end() && (!i->second.gone || (i->second.slept && Back(t)));
        drives[letter] = {};
        if (back || Quiet(t) || !showOther)
            return;
        IslandEvent e;
        e.kind = Notice::Device;
        e.group = L"usb";
        e.title = label.empty() ? std::wstring(Tr(L"Unidade USB", L"USB drive")) : label;
        e.text = std::wstring(Tr(L"Unidade ", L"Drive ")) + letter + Tr(L": conectada", L": connected");
        e.glyph = L"\uE88E";
        e.about = letter;
        e.ms = 6000;
        e.act = [letter] { OpenDrive(letter); };
        out.push_back(std::move(e));
    }

    void DriveOut(wchar_t letter, ULONGLONG t) {
        if (Quiet(t))
            drives[letter] = {true, true};
        else
            drives.erase(letter);
        Retract(L"usb", std::wstring(1, letter));
    }

    // --- O que vence com o tempo ---------------------------------------------------
    void Advance(ULONGLONG t) {
        for (auto& [key, d] : devs) {
            if (!d.offAt || t < d.offAt + kBtHold)
                continue;
            d.offAt = 0;
            d.shown = false;
            if (!Quiet(t) && radio)
                Device(key, d, false, t);
        }
        if (plugHold && t >= plugHold) {
            plugHold = 0;
            if (plugged != told && !Quiet(t) && battery >= 0)
                Plug();
        }
        if (outNext && t >= outAt) {
            AudioEnd before = std::move(output);
            output = std::move(*outNext);
            outNext.reset();
            bool silent = Quiet(t) || (output.id == sleptWith && Back(t));
            if (!silent && showOther && !(showBt && (RecentBt(output.container, outSeen) || RecentBt(before.container, outSeen)))) {
                IslandEvent e;
                e.kind = Notice::Device;
                e.group = L"output";
                e.title = Tr(L"Saída de som", L"Sound output");
                e.text = output.name;
                e.glyph = output.glyph;
                e.about = GuidText(output.container) + GuidText(before.container);
                out.push_back(std::move(e));
            }
        }
        if (linkNext && t >= linkAt) {
            WifiLink before = std::move(link);
            link = std::move(*linkNext);
            linkNext.reset();
            if (!Quiet(t) && showOther) {
                IslandEvent e;
                e.kind = Notice::Device;
                e.group = L"wifi";
                e.title = link.connected ? Tr(L"Wi-Fi conectado", L"Wi-Fi connected") : Tr(L"Wi-Fi desconectado", L"Wi-Fi disconnected");
                e.text = link.connected ? link.name : before.name;
                e.glyph = link.connected ? L"\uE701" : L"\uEB5E";
                e.dim = !link.connected;
                out.push_back(std::move(e));
            }
        }
        if (linkRead && t >= linkRead) {
            linkRead = 0;
            readLink = true;
        }
    }

    // As perguntas pela bateria que venceram, já remarcadas.
    std::vector<std::wstring> DueAsks(ULONGLONG t) {
        std::vector<std::wstring> due;
        for (auto& a : asks)
            if (t >= a.at) {
                due.push_back(a.group);
                a.at = a.step < std::size(kBatteryAsk) ? t + kBatteryAsk[a.step] : 0;
                a.step++;
            }
        std::erase_if(asks, [](const Ask& a) { return !a.at; });
        return due;
    }

    void StopAsking(const std::wstring& group) {
        std::erase_if(asks, [&](const Ask& a) { return a.group == group; });
    }

    // Quando chamar Advance outra vez, ou 0.
    ULONGLONG Due(ULONGLONG t) const {
        ULONGLONG due = 0;
        auto at = [&](ULONGLONG v) {
            v = std::max(v, t + 1);
            if (!due || v < due)
                due = v;
        };
        for (auto& [key, d] : devs)
            if (d.offAt)
                at(d.offAt + kBtHold);
        for (ULONGLONG v : {plugHold, outNext ? outAt : 0, linkNext ? linkAt : 0, linkRead})
            if (v)
                at(v);
        for (auto& a : asks)
            at(a.at);
        return due;
    }

private:
    // Um aviso novo pode tornar outro, ainda na fila ou a caminho, sem sentido.
    void Retract(const std::wstring& group, const std::wstring& about = {}) {
        retract.push_back({group, about});
        std::erase_if(out, [&](const IslandEvent& e) { return Matches(e, group, about); });
    }

public:
    static bool Matches(const IslandEvent& e, const std::wstring& group, const std::wstring& about) {
        return e.group.starts_with(group) && (about.empty() || e.about.find(about) != std::wstring::npos);
    }

private:
    bool KnownBt(const GUID& c) const {
        if (IsEqualGUID(c, GUID{}))
            return false;
        return std::any_of(devs.begin(), devs.end(), [&](auto& d) { return IsEqualGUID(d.second.container, c); });
    }
    bool RecentBt(const GUID& c, ULONGLONG t) const {
        if (IsEqualGUID(c, GUID{}))
            return false;
        return std::any_of(devs.begin(), devs.end(), [&](auto& d) {
            // O aparelho pode avisar antes ou depois da troca de saída.
            return IsEqualGUID(d.second.container, c) && d.second.changed && std::abs((LONGLONG)(t - d.second.changed)) < (LONGLONG)kOutputMerge;
        });
    }

    // Junta as duas listas de um aparelho. `baseline`: é a lista inicial, não é notícia.
    void Union(const std::wstring& key, ULONGLONG t, bool baseline) {
        auto i = devs.find(key);
        if (i == devs.end())
            return;
        Dev& d = i->second;
        bool on = std::any_of(ends.begin(), ends.end(), [&](auto& e) { return e.second.key == key && e.second.on && e.second.paired; });
        if (baseline) {
            d.shown = on;
            d.offAt = 0;
        } else if (on) {
            d.offAt = 0;
            if (d.shown)
                return;
            d.shown = true;
            d.changed = t;
            bool silent = Quiet(t) || (d.sleeping && Back(t));
            d.sleeping = false;
            if (!silent && radio)
                Device(key, d, true, t);
        } else if (d.shown && !d.offAt) {
            d.changed = t;
            if (Quiet(t))
                d.shown = false, d.sleeping = true;
            else
                d.offAt = t;
        }
    }

    void Device(const std::wstring& key, const Dev& d, bool on, ULONGLONG t) {
        if (!showBt)
            return;
        std::wstring about = GuidText(d.container);
        if (!about.empty())  // o aviso do aparelho já diz que a saída de som mudou
            Retract(L"output", about);
        IslandEvent e;
        e.kind = Notice::Device;
        e.group = L"bt:" + key;
        e.title = d.name.empty() ? std::wstring(Tr(L"Dispositivo Bluetooth", L"Bluetooth device")) : d.name;
        e.text = on ? Tr(L"Conectado", L"Connected") : Tr(L"Desconectado", L"Disconnected");
        e.glyph = d.glyph ? d.glyph : L"\uE702";
        e.dim = !on;
        e.about = about;
        e.ms = on ? 5000 : 3000;
        StopAsking(e.group);
        if (on && !about.empty())
            asks.push_back({e.group, t, 0});
        out.push_back(std::move(e));
    }

    void Plug() {
        told = plugged;
        if (!showPower)
            return;
        IslandEvent e;
        e.kind = Notice::Device;
        e.group = L"power";
        e.title = plugged ? Tr(L"Carregador conectado", L"Charger connected") : Tr(L"Usando a bateria", L"On battery power");
        e.glyph = plugged ? L"\uE945" : L"\uE83F";
        e.level = battery;
        out.push_back(std::move(e));
    }
};

static void IslandUpdate(bool repaint = false);
static void IslandYield(bool volumeToo);
static void IslandMediaRefresh();
static void NoticeSleep();
static void NoticeWake();

// Sobrevive à recriação da interface: a atividade em curso não se perde.
IslandQueue g_island;
NoticeRules g_rules;
constexpr float kIslandCompact = 184;  // o lugar que a barra reserva para ela, em DIP
static bool IslandOn() { return S.island && S.menuBar; }

////////////////////////////////////////////////////////////////////////////////
// Barra de menus

// B_MORE reúne os menus que não cabem ao lado da ilha.
enum BarId { B_LOGO, B_APP, B_FILE, B_EDIT, B_VIEW, B_GO, B_WINDOW, B_HELP, B_MORE, B_NET, B_BT, B_BATTERY, B_VOLUME, B_SEARCH, B_CONTROL, B_CLOCK, B_BELL, B_COUNT };

static bool ControlOn(const Screen& s);
enum Page { PAGE_MAIN, PAGE_WIFI, PAGE_BLUETOOTH, PAGE_SOUND, PAGE_BATTERY, PAGE_CALENDAR, PAGE_WEATHER, PAGE_WIFIKEY };
constexpr int FROM_WEATHER = -2;  // o painel da previsão não sai de um ícone da barra
static void ToggleStart(bool spotlight);
static void BarCorner(const Screen& s, POINT p);  // os cantos de cima da tela são da barra
static void CornerLeft();
static void CornerClick();
static void ToggleControl(int page, int from);
static int ControlFrom();
static void CloseControl();
static bool StartOpen();
static bool StartOn(const Screen& s);
static void Alert(const std::wstring& title, const std::wstring& text, const std::wstring& ok, std::function<void()> act, bool only = false);

// A barra de uma tela: a janela e onde cada item ficou nela.
struct BarWin {
    GlassWin win;
    Rect hit[B_COUNT]{};
    int hot = -1;
    int menus = B_HELP - B_FILE + 1;  // quantos, a partir de Arquivo, cabem nesta largura
    bool appbar = false;
    Screen at;
};

// `B` é a barra da tela principal e guarda o que os indicadores mostram, igual em todas.
struct Bar : BarWin {
    std::wstring app = L"Windows";
    // Estado dos indicadores.
    int battery = -1;  // -1: sem bateria
    bool charging = false, muted = false, bt = false;
    int volume = -1;
    int net = 0;  // 0: nenhuma, 1: Wi-Fi, 2: cabo
    std::wstring clock;
    int day = 0;
} B;
std::vector<std::unique_ptr<BarWin>> g_otherBars;  // as das outras telas

static std::vector<BarWin*> Bars() {
    std::vector<BarWin*> out;
    if (B.win.hwnd)
        out.push_back(&B);
    for (auto& b : g_otherBars)
        out.push_back(b.get());
    return out;
}

static BarWin* BarOn(const Screen& s) {
    for (BarWin* b : Bars())
        if (SameScreen(b->at, s))
            return b;
    return nullptr;
}

// Data por extenso, com a inicial maiúscula. Segue a região do Windows quando ela está no
// idioma da interface: senão, os nomes dos meses sairiam em outro. Em inglês, há duas ordens:
// o mês antes do dia (Estados Unidos) ou depois. Nos outros idiomas, o formato da tabela
// parte do `dayFirst`.
static std::wstring DateText(const SYSTEMTIME& t, PCWSTR pt, PCWSTR monthFirst, PCWSTR dayFirst) {
    WCHAR region[LOCALE_NAME_MAX_LENGTH]{}, order[4]{}, b[80]{};
    GetUserDefaultLocaleName(region, LOCALE_NAME_MAX_LENGTH);
    PCWSTR locale = _wcsnicmp(region, Tr(L"pt", L"en"), 2) ? Tr(L"pt-BR", L"en-US") : LOCALE_NAME_USER_DEFAULT;
    GetLocaleInfoEx(locale, LOCALE_IDATE, order, 4);
    PCWSTR format = g_portuguese || g_language ? Tr(pt, dayFirst) : order[0] == L'0' ? monthFirst : dayFirst;
    GetDateFormatEx(locale, 0, &t, format, b, 80, nullptr);
    CharUpperBuffW(b, 1);
    return b;
}

// Inicial do dia da semana, a partir de domingo.
static std::wstring WeekdayLetter(int i) { return std::wstring(1, Tr(L"DSTQQSS", L"SMTWTFS")[i]); }

// O primeiro dia da semana escolhido na região do Windows, contado a partir do domingo.
static int FirstWeekday() {
    WCHAR b[4]{};  // o Windows conta a partir da segunda
    if (!GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IFIRSTDAYOFWEEK, b, 4) || b[0] < L'0' || b[0] > L'6')
        return 0;
    return (b[0] - L'0' + 1) % 7;
}

static std::wstring ClockText() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    WCHAR h[40]{};
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &t, nullptr, h, 40);
    return Replace(DateText(t, L"ddd d 'de' MMM", L"ddd MMM d", L"ddd d MMM"), L".", L"") + L"    " + h;
}

// Os avisos chegam em threads do Windows: elas só deixam um recado para a thread da
// interface, um por assunto de cada vez, por mais que se repitam.
std::atomic<unsigned> g_pending;

static void PostNotice(UINT msg) {
    unsigned bit = 1u << (msg - WM_APP_SOUND);
    if (!(g_pending.fetch_or(bit) & bit) && !PostMessageW(g_ctl, msg, 0, 0))
        g_pending &= ~bit;
}

// Antes de ler, para uma mudança durante a leitura deixar outro recado.
static void NoticeTaken(UINT msg) {
    g_pending &= ~(1u << (msg - WM_APP_SOUND));
}

std::atomic<bool> g_audioChanged, g_outputChanged;

// O Windows avisa, em outra thread, quando a saída de som muda.
struct AudioWatch : winrt::implements<AudioWatch, IMMNotificationClient> {
    HRESULT __stdcall OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) noexcept override {
        if (flow == eRender && role == eMultimedia)
            g_outputChanged = true;
        return Changed();
    }
    HRESULT __stdcall OnDeviceStateChanged(LPCWSTR, DWORD) noexcept override { return Changed(); }
    HRESULT __stdcall OnDeviceAdded(LPCWSTR) noexcept override { return Changed(); }
    HRESULT __stdcall OnDeviceRemoved(LPCWSTR) noexcept override { return Changed(); }
    HRESULT __stdcall OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) noexcept override { return S_OK; }
    static HRESULT Changed() {
        g_audioChanged = true;
        PostNotice(WM_APP_SOUND);
        return S_OK;
    }
};

// E quando o volume ou o mudo mudam, por quem for.
struct VolumeWatch : winrt::implements<VolumeWatch, IAudioEndpointVolumeCallback> {
    HRESULT __stdcall OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) noexcept override {
        PostNotice(WM_APP_SOUND);
        return S_OK;
    }
};

// Volume da saída padrão. Fica guardado até a saída mudar ou parar de responder. As
// referências nunca são destruídas: no fim do processo, o serviço de som já se foi.
struct Sound {
    com_ptr<IMMDeviceEnumerator> devices;
    com_ptr<IAudioEndpointVolume> volume;
    com_ptr<IMMNotificationClient> deviceWatch;
    com_ptr<IAudioEndpointVolumeCallback> volumeWatch;
};
Sound& g_sound = *new Sound;  // nunca destruído: no fim do processo, o serviço de som já se foi

static void ReleaseVolume() {
    if (g_sound.volume)
        g_sound.volume->UnregisterControlChangeNotify(g_sound.volumeWatch.get());
    g_sound.volume = nullptr;
}

static void ReleaseDevices() {
    if (g_sound.devices)
        g_sound.devices->UnregisterEndpointNotificationCallback(g_sound.deviceWatch.get());
    g_sound.devices = nullptr;
}

static com_ptr<IAudioEndpointVolume> Endpoint() {
    auto& e = g_sound.devices;
    auto& v = g_sound.volume;
    if (!g_sound.deviceWatch) {
        g_sound.deviceWatch = winrt::make<AudioWatch>();
        g_sound.volumeWatch = winrt::make<VolumeWatch>();
    }
    float f;
    if (!g_audioChanged.exchange(false) && v && SUCCEEDED(v->GetMasterVolumeLevelScalar(&f)))
        return v;
    ReleaseVolume();
    com_ptr<IMMDevice> d;
    if (!e || FAILED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, d.put()))) {
        ReleaseDevices();
        d = nullptr;
        if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(e.put()))))
            return v;
        e->RegisterEndpointNotificationCallback(g_sound.deviceWatch.get());
        if (FAILED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, d.put())))
            return v;
    }
    if (SUCCEEDED(d->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, v.put_void())))
        v->RegisterControlChangeNotify(g_sound.volumeWatch.get());
    return v;
}

static int NetworkKind() {
    ULONG cb = 32768;
    std::vector<BYTE> buf(cb);
    auto* a = (IP_ADAPTER_ADDRESSES*)buf.data();
    ULONG flags = GAA_FLAG_INCLUDE_GATEWAYS | GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER;
    ULONG r = GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, a, &cb);
    if (r == ERROR_BUFFER_OVERFLOW) {
        buf.resize(cb);
        a = (IP_ADAPTER_ADDRESSES*)buf.data();
        r = GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, a, &cb);
    }
    int kind = 0;
    for (; r == NO_ERROR && a; a = a->Next) {
        if (a->OperStatus != IfOperStatusUp || !a->FirstGatewayAddress)
            continue;
        if (a->IfType == IF_TYPE_IEEE80211)
            return 1;
        if (a->IfType == IF_TYPE_ETHERNET_CSMACD)
            kind = 2;
    }
    return kind;
}

std::atomic<int> g_netChecks;  // leituras da rede que faltam depois de uma mudança

static void WINAPI NetChanged(void*, MIB_IPINTERFACE_ROW*, MIB_NOTIFICATION_TYPE) {
    g_netChecks = 5;  // o endereço e o gateway podem chegar alguns segundos depois
    PostNotice(WM_APP_NET);
}

static bool BluetoothOn() {
    BLUETOOTH_FIND_RADIO_PARAMS p{sizeof p};
    HANDLE radio = nullptr;
    HBLUETOOTH_RADIO_FIND f = BluetoothFindFirstRadio(&p, &radio);
    if (!f)
        return false;
    CloseHandle(radio);
    BluetoothFindRadioClose(f);
    return true;
}

static void PaintWidgets();

// O que mudou no sistema. Todo aviso, venha do Windows ou da verificação de garantia,
// passa por Publish, na thread da interface: é o único lugar em que a ilha vai precisar
// entrar.
enum : unsigned {
    NEWS_CLOCK = 1,
    NEWS_DAY = 2,
    NEWS_VOLUME = 4,  // volume ou mudo
    NEWS_OUTPUT = 8,  // a saída de som padrão é outra
    NEWS_POWER = 16,  // carga ou carregador
    NEWS_NETWORK = 32,
    NEWS_BLUETOOTH = 64,  // rádio ligado ou desligado
    NEWS_ALL = ~0u,
};

static void Publish(unsigned news);
static void IslandNews(unsigned news);

static unsigned ReadSound() {
    int volume = -1;
    BOOL muted = FALSE;
    if (auto v = Endpoint()) {
        float f = 0;
        v->GetMasterVolumeLevelScalar(&f);
        v->GetMute(&muted);
        volume = (int)(f * 100 + .5f);
    }
    unsigned news = volume != B.volume || !!muted != B.muted ? NEWS_VOLUME : 0;
    B.volume = volume;
    B.muted = muted;
    if (g_outputChanged.exchange(false))
        news |= NEWS_OUTPUT;
    return news;
}

static unsigned ReadPower() {
    SYSTEM_POWER_STATUS ps{};
    GetSystemPowerStatus(&ps);
    int battery = (ps.BatteryFlag & 128) || ps.BatteryLifePercent > 100 ? -1 : ps.BatteryLifePercent;
    bool charging = ps.ACLineStatus == 1;
    if (battery == B.battery && charging == B.charging)
        return 0;
    B.battery = battery;
    B.charging = charging;
    return NEWS_POWER;
}

static unsigned ReadNetwork() {
    int net = NetworkKind();
    if (net == B.net)
        return 0;
    B.net = net;
    return NEWS_NETWORK;
}

static unsigned ReadBluetoothState() {
    bool bt = BluetoothOn();
    if (bt == B.bt)
        return 0;
    B.bt = bt;
    return NEWS_BLUETOOTH;
}

static unsigned ReadClock() {
    unsigned news = 0;
    std::wstring clock = ClockText();
    if (clock != B.clock) {
        B.clock = clock;
        news = NEWS_CLOCK;
    }
    SYSTEMTIME t;
    GetLocalTime(&t);
    if (t.wDay != B.day) {
        B.day = t.wDay;
        news |= NEWS_DAY;
    }
    return news;
}

static void UpdateStatus(unsigned what = NEWS_ALL) {
    unsigned news = 0;
    if (what & NEWS_VOLUME)
        news |= ReadSound();
    if (what & NEWS_POWER)
        news |= ReadPower();
    if (what & NEWS_NETWORK)
        news |= ReadNetwork();
    if (what & NEWS_BLUETOOTH)
        news |= ReadBluetoothState();
    if (what & NEWS_CLOCK)
        news |= ReadClock();
    Publish(news);
}

// À parte porque o controle de som chama a cada movimento do mouse.
static void UpdateVolume() {
    Publish(ReadSound());
}

// Milissegundos até a virada do minuto, com uma folga porque o temporizador pode adiantar.
static UINT ClockDelay(const SYSTEMTIME& t) {
    return 60000 - (t.wSecond * 1000 + t.wMilliseconds) + 30;
}

static void ArmClock() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    SetTimer(g_ctl, TIMER_CLOCK, ClockDelay(t), nullptr);
}

int g_scheduleDay = -1;  // no modo por horário, se era dia na última verificação

static void CheckSchedule() {
    if (S.appearance != L"schedule") {
        g_scheduleDay = -1;
        return;
    }
    bool day = DayTime();
    if (g_scheduleDay >= 0 && day != !!g_scheduleDay)
        ApplyLook();
    g_scheduleDay = day;
}

// Depois do repouso, de a tela ligar ou de o relógio ser acertado, nada do que estava
// marcado vale mais.
static void Wake() {
    NoticeWake();          // antes das releituras: o que elas acharem não é notícia
    IslandMediaRefresh();  // as sessões podem ser outras
    UpdateStatus();
    ArmClock();
    CheckSchedule();
    g_netChecks = 5;  // a rede leva alguns segundos para voltar
    SetTimer(g_ctl, TIMER_NET, 2000, nullptr);
}

static void PowerChanged() {
    UpdateStatus(NEWS_POWER);
    SetTimer(g_ctl, TIMER_RECHECK, 2000, nullptr);  // a carga informada pode demorar um pouco
}

// Os títulos dos menus do app, na ordem de B_FILE a B_HELP.
static PCWSTR MenuName(int id) {
    const PCWSTR names[] = {Tr(L"Arquivo", L"File"), Tr(L"Editar", L"Edit"), Tr(L"Visualizar", L"View"), Tr(L"Ir", L"Go"), Tr(L"Janela", L"Window"), Tr(L"Ajuda", L"Help")};
    return names[id - B_FILE];
}

// `text` cortado, com reticências, para não passar de `max`.
static std::wstring CutText(std::wstring text, float size, int weight, float max) {
    if (TextWidth(text, size, weight) <= max)
        return text;
    if (!text.empty() && text.back() == L'…')
        text.pop_back();
    while (text.size() > 1 && TextWidth(text + L"…", size, weight) > max) {
        text.pop_back();
        while (!text.empty() && (text.back() == L' ' || IS_HIGH_SURROGATE(text.back())))
            text.pop_back();
    }
    return text + L"…";
}

static void PaintBar(BarWin& v) {
    if (!v.win.hwnd)
        return;
    const float scale = v.at.scale;
    int pw = v.at.mon.right - v.at.mon.left, ph = (int)(S.barHeight * scale);
    // Um menu ou painel aberto realça só a barra da tela onde está.
    const int open = SameScreen(P.at, v.at) ? P.id : -1, panel = ControlOn(v.at) ? ControlFrom() : -1;
    v.win.Paint(pw, ph, [&](Canvas& c) {
        const float W = pw / scale, H = (float)S.barHeight, fs = 14.5f;
        auto slot = [&](int id, float x0, float x1) {
            v.hit[id] = {x0, 0, x1, H};
            if (open == id || panel == id || (v.hot == id && P.id < 0))
                c.Plate({x0, 3.5f, x1, H - 3.5f}, 6, T.hover, true);
            return Rect{x0, 0, x1, H - 1};
        };
        // Logo
        Rect r = slot(B_LOGO, 13, 43);
        if (open != B_LOGO && v.hot != B_LOGO && !g_hc.on)
            c.Fill({13, 3.5f, 43, H - 3.5f}, 6, C(0x1C3A5E, T.dark ? .3f : .08f));
        DrawPanes(c, {20, H / 2 - 8, 36, H / 2 + 8}, 1.4f, 2, .5f, [&](ID2D1Geometry* g, Rect, int) { c.dc->FillGeometry(g, c.Brush(T.text).get()); });

        // Com a ilha, o meio da barra fica para ela: os menus terminam antes e os ícones
        // começam depois. O lugar é o dela compacta, sempre, para a barra não mudar de
        // desenho quando a música começa. A ilha só existe na tela principal.
        const bool isle = IslandOn() && &v == &B;
        const float leftEnd = isle ? W / 2 - kIslandCompact / 2 - 8 : 1e6f, rightStart = isle ? W / 2 + kIslandCompact / 2 + 8 : 0;
        float x = 47;
        auto word = [&](int id, const std::wstring& s, int weight) {
            float w = TextWidth(s, fs, weight) + 20;
            c.Center(s, slot(id, x, x + w), fs, T.text, weight);
            x += w;
        };
        // Primeiro o nome do app é encurtado, até 96; se ainda não couber, os últimos menus
        // vão para "»".
        constexpr int kMenus = B_HELP - B_FILE + 1;
        float widths[kMenus], menus = 0;
        for (int i = 0; i < kMenus; i++)
            menus += widths[i] = TextWidth(MenuName(B_FILE + i), fs) + 20;
        float name = TextWidth(B.app, fs, 700) + 20, least = std::min(name, 96.f), more = 30;
        int shown = kMenus;
        if (47 + name + menus > leftEnd) {
            float room = leftEnd - 47 - menus;
            if (room < least) {
                while (shown && 47 + least + menus + more > leftEnd)
                    menus -= widths[--shown];
                room = leftEnd - 47 - menus - (shown < kMenus ? more : 0);
            }
            name = std::clamp(room, least, name);
        }
        v.menus = shown;
        word(B_APP, CutText(B.app, fs, 700, name - 20), 700);
        for (int i = 0; i < kMenus; i++) {
            v.hit[B_FILE + i] = {};
            if (i < shown)
                word(B_FILE + i, MenuName(B_FILE + i), 400);
        }
        v.hit[B_MORE] = {};
        if (shown < kMenus) {
            Rect m = slot(B_MORE, x, x + more);
            if (open >= B_FILE + shown && open <= B_HELP)  // um dos menus recolhidos está aberto
                c.Plate({x, 3.5f, x + more, H - 3.5f}, 6, T.hover, true);
            c.Center(L"»", m, 17, T.text);
            x += more;
        }

        // Lado direito, da direita para a esquerda
        x = W - 12;
        auto place = [&](int id, float w) {
            x -= w;
            return slot(id, x, x + w);
        };
        // Sem lugar ao lado da ilha, o relógio perde a data e depois saem os ícones cujas
        // funções continuam na Central de Controle (a busca, na tecla Windows).
        std::wstring clock = B.clock;
        float cw = TextWidth(clock, fs) + 16;
        std::wstring pct = std::to_wstring(B.battery) + L"%";
        float pwid = S.batteryPct ? TextWidth(pct, 12.5f) + 6 : 0;
        float need = 12 + 30 + cw + 34 + 34 + 36 + (B.battery >= 0 ? 40 + pwid : 0) + 30 + 34;
        bool hasBt = true, hasNet = true, hasSearch = true, hasVolume = true;
        if (W - need < rightStart) {
            size_t time = clock.rfind(L"    ");
            if (time != clock.npos) {
                clock.erase(0, time + 4);
                need -= cw;
                cw = TextWidth(clock, fs) + 16;
                need += cw;
            }
            for (auto [icon, width] : {std::pair{&hasBt, 30}, std::pair{&hasNet, 34}, std::pair{&hasSearch, 34}, std::pair{&hasVolume, 36}})
                if (W - need < rightStart) {
                    *icon = false;
                    need -= width;
                }
        }
        v.hit[B_SEARCH] = v.hit[B_VOLUME] = v.hit[B_BT] = v.hit[B_NET] = {};
        c.Icon(L"\uEA8F", place(B_BELL, 30), 16, T.text);
        c.Center(clock, place(B_CLOCK, cw), fs, T.text);

        r = place(B_CONTROL, 34);
        float cx = (r.left + r.right) / 2, cy = H / 2;
        c.Fill({cx - 7.5f, cy - 7, cx + 7.5f, cy - .8f}, 3.1f, T.text);
        c.Dot(cx + 4.3f, cy - 3.9f, 1.9f, Ground(T.dark ? C(0x20242C) : C(0xF2F6FB)));
        c.Stroke({cx - 6.9f, cy + 1.6f, cx + 6.9f, cy + 6.6f}, 2.5f, T.text, 1.3f);
        c.Dot(cx - 4.2f, cy + 4.1f, 1.7f, T.text);
        if (hasSearch)
            c.Icon(L"\uE721", place(B_SEARCH, 34), 15, T.text);
        PCWSTR vol = B.volume < 0 || B.muted ? L"\uE74F" : B.volume == 0 ? L"\uE992" : B.volume < 34 ? L"\uE993" : B.volume < 67 ? L"\uE994" : L"\uE995";
        if (hasVolume)
            c.Icon(vol, place(B_VOLUME, 36), 17, T.text);
        v.hit[B_BATTERY] = {};
        if (B.battery >= 0) {
            r = place(B_BATTERY, 40 + pwid);
            if (S.batteryPct)
                c.Text(pct, {r.left + 7, r.top, r.right, r.bottom}, 12.5f, T.text);
            float bx = r.right - 33, by = H / 2 - 6;
            c.Stroke({bx + .5f, by + .5f, bx + 22.5f, by + 11.5f}, 3.4f, T.dim, 1);
            c.Fill({bx + 24, by + 4, bx + 25.6f, by + 8}, .8f, T.dim);
            auto col = Ink(B.battery <= 20 && !B.charging ? C(0xFF3B30) : T.text);
            c.Fill({bx + 2, by + 2, bx + 2 + std::max(2.f, 19.f * B.battery / 100), by + 10}, 2, col);
            if (B.charging)
                c.Icon(L"\uE945", {bx, by, bx + 23, by + 12}, 10, B.battery > 45 ? Ground(T.dark ? C(0x20242C) : C(0xFFFFFF)) : T.text);
        }
        if (hasBt)
            c.Icon(L"\uE702", place(B_BT, 30), 15, B.bt ? T.text : T.gray);
        if (hasNet)
            c.Icon(B.net == 1 ? L"\uE701" : B.net == 2 ? L"\uE839" : L"\uF384", place(B_NET, 34), 16.5f, B.net ? T.text : T.gray);
    }, scale);
}

static void PaintBar() {
    for (BarWin* b : Bars())
        PaintBar(*b);
}

// `wnd` vem à parte: ao destruir a janela, `v.win` já não a tem.
static void SetAppBarSpace(BarWin& v, HWND wnd, bool on) {
    APPBARDATA d{sizeof d};
    d.hWnd = wnd;
    d.uCallbackMessage = WM_APP_APPBAR;
    if (!on) {
        if (v.appbar)
            SHAppBarMessage(ABM_REMOVE, &d);
        v.appbar = false;
        return;
    }
    if (!v.appbar)
        v.appbar = SHAppBarMessage(ABM_NEW, &d);
    const int h = (int)(S.barHeight * v.at.scale);
    d.uEdge = ABE_TOP;
    d.rc = {v.at.mon.left, v.at.mon.top, v.at.mon.right, v.at.mon.top + h};
    SHAppBarMessage(ABM_QUERYPOS, &d);
    d.rc.bottom = d.rc.top + h;
    SHAppBarMessage(ABM_SETPOS, &d);
}

// O espaço reservado sai antes da janela, enquanto o Windows ainda sabe de quem ele é.
static void DestroyBar(BarWin& v) {
    SetAppBarSpace(v, v.win.hwnd, false);
    v.win.Destroy();
}

static bool TargetReady() {
    return g_fg && IsWindow(g_fg) && !IsIconic(g_fg) && !IsDesktop(g_fg);
}

static MenuItem Key(PCWSTR text, PCWSTR accel, std::initializer_list<WORD> keys) {
    std::vector<WORD> k(keys);
    return {text, accel, [k] {
                if (TargetReady() && GetForegroundWindow() != g_fg)
                    SetForegroundWindow(g_fg);
                if (k.size() == 1)
                    SendChord({k[0]});
                else if (k.size() == 2)
                    SendChord({k[0], k[1]});
                else
                    SendChord({k[0], k[1], k[2]});
            },
            TargetReady()};
}

static std::vector<HWND> AppWindows(const std::wstring& key);

static void CloseAll(const std::wstring& key) {
    for (HWND h : AppWindows(key))
        PostMessageW(h, WM_CLOSE, 0, 0);
}

////////////////////////////////////////////////////////////////////////////////
// Aviso de versão nova
//
// Uma vez por dia, pergunta ao GitHub qual é a versão publicada. Da resposta só se aproveita
// o número, depois de conferido: o endereço da página é montado aqui, e nada é baixado nem
// executado.

constexpr PCWSTR kLatestUrl = L"https://api.github.com/repos/skylinedg/MacUI/releases/latest";
constexpr PCWSTR kReleaseUrl = L"https://github.com/skylinedg/MacUI/releases/tag/v";

std::atomic<bool> g_checking;
std::atomic<ULONGLONG> g_retryAt;  // sem resposta: outra tentativa daqui a uma hora

// "2.5", "v2.10" ou "2.4.1": de dois a quatro números. Qualquer outra coisa é recusada.
static bool ParseVersion(const std::wstring& text, std::array<int, 4>& v) {
    v = {};
    size_t i = !text.empty() && text[0] == L'v';
    for (int n = 0;; i++, n++) {
        size_t start = i;
        for (; i < text.size() && i - start < 5 && text[i] >= L'0' && text[i] <= L'9'; i++)
            v[n] = v[n] * 10 + (text[i] - L'0');
        if (i == start)
            return false;
        if (i == text.size())
            return n >= 1;
        if (text[i] != L'.' || n == 3)
            return false;
    }
}

// A versão publicada, se for mais nova que esta. Compara número a número: 2.10 vem depois de 2.9.
static std::wstring NewVersion() {
    if (!S.updateCheck)
        return L"";
    WCHAR v[32]{};
    Wh_GetStringValue(L"updateLatest", v, 32);
    std::array<int, 4> latest, mine;
    return ParseVersion(v, latest) && ParseVersion(WH_MOD_VERSION, mine) && latest > mine ? v : L"";
}

static MenuItem Go(PCWSTR text, PCWSTR target) {
    return {text, L"", [t = std::wstring(target)] { Open(t); }};
}

static void OpenBarMenu(int id);

static Menu BuildMenu(int id) {
    const MenuItem sep{};
    bool has = TargetReady();
    AppPtr app = has ? ResolveWindow(g_fg) : nullptr;
    std::wstring key = app ? app->key : L"";
    switch (id) {
        case B_LOGO: {
            Menu m{{Tr(L"Sobre o Windows", L"About Windows"), L"", OpenAbout},
                    sep,
                    Go(Tr(L"Ajustes do Sistema…", L"System Settings…"), L"ms-settings:"),
                    Go(L"Microsoft Store…", L"ms-windows-store:"),
                    sep,
                    Go(Tr(L"Itens Recentes", L"Recent Items"), L"shell:Recent"),
                    {Tr(L"Mostrar Barra de Tarefas", L"Show Taskbar"), L"", [] {
                         std::lock_guard lock(g_taskbarLock);
                         g_showTaskbar = !g_showTaskbar;
                         SetTaskbarState(g_showTaskbar ? ABS_ALWAYSONTOP : ABS_AUTOHIDE);
                         ShowTaskbars(g_showTaskbar);
                         PostMessageW(g_ctl, WM_APP_REFRESH, 0, 0);
                     }, S.hideTaskbar, g_showTaskbar},
                    {Tr(L"Forçar Encerrar…", L"Force Quit…"), L"Ctrl+Shift+Esc", [] { SendChord({VK_CONTROL, VK_SHIFT, VK_ESCAPE}); }},
                    sep,
                    {Tr(L"Repouso", L"Sleep"), L"", Suspend},
                    {Tr(L"Reiniciar…", L"Restart…"), L"", [] { ConfirmPower(true); }},
                    {Tr(L"Desligar…", L"Shut Down…"), L"", [] { ConfirmPower(false); }},
                    sep,
                    {Tr(L"Tela Bloqueada", L"Lock Screen"), L"Win+L", [] { LockWorkStation(); }},
                    {Tr(L"Encerrar Sessão…", L"Sign Out…"), L"", ConfirmSignOut}};
            if (std::wstring v = NewVersion(); !v.empty())
                m.insert(m.begin(), {{std::wstring(Tr(L"Versão ", L"Version ")) + v + Tr(L" disponível…", L" available…"), L"", [v] { Open(kReleaseUrl + v); }}, sep});
            return m;
        }
        case B_APP:
            if (!has)
                return {{Tr(L"Sobre o Windows", L"About Windows"), L"", OpenAbout}, sep, Go(Tr(L"Ajustes…", L"Settings…"), L"ms-settings:")};
            return {{Tr(L"Ocultar ", L"Hide ") + B.app, L"", [key] { for (HWND h : AppWindows(key)) ShowWindowAsync(h, SW_MINIMIZE); }},
                    {Tr(L"Ocultar Outros", L"Hide Others"), L"Win+Home", [] { SendChord({VK_LWIN, VK_HOME}); }},
                    {Tr(L"Mostrar Área de Trabalho", L"Show Desktop"), L"Win+D", [] { SendChord({VK_LWIN, 'D'}); }},
                    sep,
                    {Tr(L"Encerrar ", L"Quit ") + B.app, L"Alt+F4", [key] { CloseAll(key); }}};
        case B_FILE:
            if (!has)
                return {Go(Tr(L"Nova Janela do Explorador", L"New File Explorer Window"), L"shell:MyComputerFolder"), Go(Tr(L"Abrir Área de Trabalho", L"Open Desktop"), L"shell:Desktop")};
            return {Key(Tr(L"Novo", L"New"), L"Ctrl+N", {VK_CONTROL, 'N'}), Key(Tr(L"Nova Aba", L"New Tab"), L"Ctrl+T", {VK_CONTROL, 'T'}),
                    Key(Tr(L"Abrir…", L"Open…"), L"Ctrl+O", {VK_CONTROL, 'O'}), sep,
                    Key(Tr(L"Salvar", L"Save"), L"Ctrl+S", {VK_CONTROL, 'S'}), Key(Tr(L"Salvar Como…", L"Save As…"), L"Ctrl+Shift+S", {VK_CONTROL, VK_SHIFT, 'S'}),
                    Key(Tr(L"Imprimir…", L"Print…"), L"Ctrl+P", {VK_CONTROL, 'P'}), sep,
                    Key(Tr(L"Fechar Aba", L"Close Tab"), L"Ctrl+W", {VK_CONTROL, 'W'}),
                    {Tr(L"Fechar Janela", L"Close Window"), L"Alt+F4", [h = g_fg] { PostMessageW(h, WM_CLOSE, 0, 0); }}};
        case B_EDIT:
            return {Key(Tr(L"Desfazer", L"Undo"), L"Ctrl+Z", {VK_CONTROL, 'Z'}), Key(Tr(L"Refazer", L"Redo"), L"Ctrl+Y", {VK_CONTROL, 'Y'}), sep,
                    Key(Tr(L"Recortar", L"Cut"), L"Ctrl+X", {VK_CONTROL, 'X'}), Key(Tr(L"Copiar", L"Copy"), L"Ctrl+C", {VK_CONTROL, 'C'}),
                    Key(Tr(L"Colar", L"Paste"), L"Ctrl+V", {VK_CONTROL, 'V'}), Key(Tr(L"Selecionar Tudo", L"Select All"), L"Ctrl+A", {VK_CONTROL, 'A'}), sep,
                    Key(Tr(L"Buscar…", L"Find…"), L"Ctrl+F", {VK_CONTROL, 'F'}),
                    {Tr(L"Emojis e Símbolos", L"Emoji & Symbols"), L"Win+.", [] { SendChord({VK_LWIN, VK_OEM_PERIOD}); }}};
        case B_VIEW:
            return {Key(Tr(L"Recarregar", L"Reload"), L"F5", {VK_F5}), sep, Key(Tr(L"Aumentar Zoom", L"Zoom In"), L"Ctrl++", {VK_CONTROL, VK_OEM_PLUS}),
                    Key(Tr(L"Reduzir Zoom", L"Zoom Out"), L"Ctrl+-", {VK_CONTROL, VK_OEM_MINUS}), Key(Tr(L"Tamanho Real", L"Actual Size"), L"Ctrl+0", {VK_CONTROL, '0'}), sep,
                    Key(Tr(L"Tela Cheia", L"Full Screen"), L"F11", {VK_F11})};
        case B_GO:
            return {Go(Tr(L"Início", L"Home"), L"shell:::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}"), Go(Tr(L"Área de Trabalho", L"Desktop"), L"shell:Desktop"),
                    Go(Tr(L"Documentos", L"Documents"), L"shell:Personal"), Go(Tr(L"Downloads", L"Downloads"), L"shell:Downloads"), Go(Tr(L"Imagens", L"Pictures"), L"shell:My Pictures"),
                    Go(Tr(L"Músicas", L"Music"), L"shell:My Music"), Go(Tr(L"Vídeos", L"Videos"), L"shell:My Video"), sep,
                    Go(Tr(L"Este Computador", L"This PC"), L"shell:MyComputerFolder"), Go(Tr(L"Rede", L"Network"), L"shell:NetworkPlacesFolder"),
                    Go(Tr(L"Aplicativos", L"Applications"), L"shell:AppsFolder"), Go(Tr(L"Lixeira", L"Recycle Bin"), L"shell:RecycleBinFolder")};
        case B_WINDOW: {
            Menu m{{Tr(L"Minimizar", L"Minimize"), L"", [h = g_fg] { ShowWindowAsync(h, SW_MINIMIZE); }, has},
                   {L"Zoom", L"", [h = g_fg] { ShowWindowAsync(h, IsZoomed(h) ? SW_RESTORE : SW_MAXIMIZE); }, has},
                   sep,
                   Key(Tr(L"Mover para a Esquerda", L"Move to Left Side"), L"Win+←", {VK_LWIN, VK_LEFT}), Key(Tr(L"Mover para a Direita", L"Move to Right Side"), L"Win+→", {VK_LWIN, VK_RIGHT}),
                   {Tr(L"Visão de Tarefas", L"Task View"), L"Win+Tab", [] { SendChord({VK_LWIN, VK_TAB}); }}, sep};
            if (app)
                for (HWND h : AppWindows(key))
                    m.push_back({TitleOf(h), L"", [h] { ActivateWindow(h); }, true, h == g_fg});
            return m;
        }
        case B_HELP:
            return {{Tr(L"Buscar", L"Search"), L"Win+S", [] { ToggleStart(true); }}, sep, Key(Tr(L"Ajuda do App", L"App Help"), L"F1", {VK_F1}), Go(Tr(L"Obter Ajuda do Windows", L"Get Windows Help"), L"ms-contact-support:")};
        case B_MORE: {
            Menu m;
            const BarWin* b = BarOn(g_at);
            for (int i = b ? B_FILE + b->menus : B_HELP + 1; i <= B_HELP; i++)
                m.push_back({MenuName(i), L"", [i] { OpenBarMenu(i); }});
            return m;
        }
    }
    return {};
}

// Na barra da tela onde a pessoa está agindo.
static void OpenBarMenu(int id) {
    const BarWin* b = BarOn(g_at);
    if (!b)
        return;
    // Um menu recolhido abre no lugar do "»".
    const Rect& at = b->hit[id].right > b->hit[id].left ? b->hit[id] : b->hit[B_MORE];
    const Screen s = b->at;
    OpenPopup(BuildMenu(id), s.mon.left + (int)(at.left * s.scale), s.mon.top + (int)((S.barHeight + 3) * s.scale), id, false);
}

static int BarHit(const BarWin& v, LPARAM l) {
    float x = GET_X_LPARAM(l) / v.at.scale;
    for (int i = 0; i < B_COUNT; i++)
        if (x >= v.hit[i].left && x < v.hit[i].right)
            return i;
    return -1;
}

static LRESULT BarProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    auto* v = (BarWin*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!v)
        return DefWindowProcW(h, m, w, l);
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            BarCorner(v->at, {GET_X_LPARAM(l), GET_Y_LPARAM(l)});
            int i = BarHit(*v, l);
            if (i != v->hot) {
                v->hot = i;
                // Com um menu aberto, deslizar entre os títulos troca de menu.
                if (P.id >= B_LOGO && P.id <= B_MORE && i >= B_LOGO && i <= B_MORE && (i != P.id || !SameScreen(P.at, v->at))) {
                    g_at = v->at;
                    OpenBarMenu(i);
                } else {
                    PaintBar(*v);
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            CornerLeft();
            v->hot = -1;
            PaintBar(*v);
            return 0;
        case WM_LBUTTONDOWN: {
            CornerClick();
            int i = BarHit(*v, l);
            const bool elsewhere = !SameScreen(P.at, v->at);  // o menu aberto é o de outra tela
            if (i >= B_LOGO && i <= B_MORE && (P.id != i || elsewhere) && (elsewhere || !JustClosed(i)))
                RunLater([i, s = v->at] {
                    g_at = s;
                    OpenBarMenu(i);
                });
            return 0;
        }
        case WM_LBUTTONUP:
            g_at = v->at;
            switch (BarHit(*v, l)) {
                case B_SEARCH:
                    ToggleStart(true);
                    break;
                case B_NET:
                    ToggleControl(PAGE_WIFI, B_NET);
                    break;
                case B_BT:
                    ToggleControl(PAGE_BLUETOOTH, B_BT);
                    break;
                case B_BATTERY:
                    ToggleControl(PAGE_BATTERY, B_BATTERY);
                    break;
                case B_VOLUME:
                    ToggleControl(PAGE_SOUND, B_VOLUME);
                    break;
                case B_CONTROL:
                    ToggleControl(PAGE_MAIN, B_CONTROL);
                    break;
                case B_CLOCK:
                    ToggleControl(PAGE_CALENDAR, B_CLOCK);
                    break;
                case B_BELL:
                    SendChord({VK_LWIN, 'N'});
                    break;
            }
            return 0;
        case WM_MOUSEWHEEL: {
            if (v->hot == B_VOLUME)
                if (auto out = Endpoint()) {
                    float f = 0;
                    out->GetMasterVolumeLevelScalar(&f);
                    out->SetMasterVolumeLevelScalar(std::clamp(f + GET_WHEEL_DELTA_WPARAM(w) / 120.f * .02f, 0.f, 1.f), nullptr);
                    UpdateVolume();
                }
            return 0;
        }
        case WM_APP_APPBAR:
            if (w == ABN_POSCHANGED)
                SetAppBarSpace(*v, h, true);
            return 0;
        case WM_DPICHANGED:
            DpiChanged(v->at, w);
            return 0;
        case WM_DESTROY:
            SetAppBarSpace(*v, h, false);
            break;
    }
    return DefWindowProcW(h, m, w, l);
}

static void CreateBar(BarWin& v, const Screen& s) {
    v.at = s;
    RECT r{s.mon.left, s.mon.top, s.mon.right, s.mon.top + (int)(S.barHeight * s.scale)};
    HWND wnd = MakeWindow(L"MacUI.Bar", SafeProc<BarProc>, kOverlayEx, WS_POPUP, r);
    v.win.Attach(wnd);
    SetWindowLongPtrW(wnd, GWLP_USERDATA, (LONG_PTR)&v);
    v.win.SetTint(T.bar);
    v.win.SetGlass(0, 0, (float)(r.right - r.left), (float)(r.bottom - r.top), 0);
    SetAppBarSpace(v, wnd, true);
    PaintBar(v);
    ShowWindow(wnd, Covered(s) ? SW_HIDE : SW_SHOWNOACTIVATE);
}

////////////////////////////////////////////////////////////////////////////////
// Dock

static LRESULT PlainProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    return DefWindowProcW(h, m, w, l);
}

static double Millis() {
    static const double hz = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f.QuadPart / 1000.0;
    }();
    LARGE_INTEGER n;
    QueryPerformanceCounter(&n);
    return n.QuadPart / hz;
}

enum class Kind { Start, App, Sep, Trash };

struct DockItem {
    Kind kind = Kind::App;
    std::wstring key, token;
    AppPtr app;
    bool pinned = false, drawn = false;
    int badge = 0;  // notificações do app
    std::vector<HWND> windows;
    wuc::ContainerVisual box{nullptr};
    wuc::SpriteVisual vis{nullptr};
    wuc::SpriteVisual dot{nullptr};
    Surface surf;
    float x = 0, w = 0;  // posição e largura atuais, em pixels
    std::wstring Name() const {
        return kind == Kind::Start ? Tr(L"Iniciar", L"Start") : kind == Kind::Trash ? Tr(L"Lixeira", L"Recycle Bin") : app ? app->name : L"";
    }
};
using ItemPtr = std::shared_ptr<DockItem>;

struct Dock {
    GlassWin win;            // desenho, transparente a cliques
    HWND hit{};              // recebe o mouse
    wuc::ContainerVisual body{nullptr};
    wuc::SpriteVisual shadow{nullptr}, border{nullptr}, tip{nullptr}, dotProto{nullptr};
    Surface borderSurf, tipSurf, dotSurf, shadowSurf;
    std::vector<ItemPtr> items;
    int hot = -1, tipFor = -1;
    bool inside = false, trashFull = false, appbar = false;
    float mouseX = 0, mag = 0, slide = 0, slideTo = 0;  // slide: 0 visível, 1 oculto
    float slideFrom = 0;          // de onde a animação em curso partiu
    double slideAt = 0, magAt = 0;  // quando ela começou; quando foi o último quadro da ampliação
    bool sliding = false, magging = false;
    float left = 0, width = 0;
    Screen at;      // a tela em que o Dock está
    float fit = 1;  // encolhe os ícones quando eles não cabem na largura da tela
    int W = 0, H = 0;
    RECT hitRect{};
    std::wstring tipText;  // o que o balão diz agora
} D;

// Um ícone sendo arrastado: para outro lugar, ou para fora do Dock.
struct DockDrag {
    ItemPtr item;               // o que foi pressionado
    POINT from{};               // onde o botão desceu, na tela
    bool on = false;            // passou da distância de arraste do sistema
    bool out = false;           // longe do Dock
    bool removable = false;     // solto longe, sai do Dock
    bool stale = false;         // o Dock precisa ser relido quando o arraste acabar
    std::vector<ItemPtr> before;  // a ordem de antes, para o Esc
    GlassWin ghost;             // o ícone que acompanha o mouse
    HHOOK key{};
} g_drag;

// Arquivos arrastados de outro programa para cima do Dock.
struct DockDrop {
    std::vector<std::wstring> files;
    std::wstring hint;               // o que acontece ao soltar
    std::map<std::wstring, bool> can;  // quais apps abrem estes arquivos
    std::optional<bool> recyclable;    // dá para recuperar da Lixeira?
} g_drop;

// Miniaturas das janelas do app sob o mouse.
struct PeekCard {
    HWND window{};
    std::wstring title;
    HTHUMBNAIL thumb{};
    bool live = false;      // há miniatura; senão, o ícone do app
    bool minimized = false;
    Rect card{}, close{}, picture{};  // em unidades do painel
};
struct PeekPanel {
    GlassWin win;
    std::wstring key;     // o app à mostra
    std::wstring wanted;  // o app sob o mouse, à espera do tempo de parada
    std::vector<PeekCard> cards;
    int hot = -1;
    bool onClose = false;
    int more = 0;         // janelas que não couberam
    float anchor = 0;     // o meio do ícone, na tela do Dock
    float w = 0, h = 0;   // em unidades
    RECT rc{};
    HHOOK esc{};
} g_peek;
std::vector<HWND> g_closing;  // janelas a que se pediu para fechar

// Notificações por app: o número de cada uma e o app, só em memória.
std::map<uint32_t, std::wstring> g_noteApps;

static bool PeekShowing() { return g_peek.win.hwnd != nullptr; }
static bool PanelsOpen();
static void PeekRefresh();
static void ShellJob(std::function<void()> job);
static void DockDragCancel();
static bool AppHandles(const std::wstring& aumid, const std::wstring& ext);
static void AppActivate(const std::wstring& aumid, const std::vector<std::wstring>& files);
static void FilesToBin(const std::vector<std::wstring>& files);

static int BadgeCount(const DockItem& it) {
    if (!S.badges || it.kind != Kind::App || !it.app)
        return 0;
    int n = 0;
    for (auto& [id, app] : g_noteApps)
        n += app == it.key || FindAumid(app) == it.app;
    return n;
}

// Círculo vermelho com a contagem, no canto do ícone (área de 100 x 100).
static void DrawBadge(Canvas& c, int n) {
    std::wstring t = n > 99 ? L"99+" : std::to_wstring(n);
    const float h = 42, w = std::min(100.f, std::max(h, TextWidth(t, 27, 600) + 18));
    Rect r{100 - w, 0, 100, h};
    c.Fill(r, h / 2, g_hc.on ? C(AccentColor()) : C(0xFF3B30));
    c.Center(t, {r.left, r.top, r.right, r.bottom - 2}, 27, OnAccent(), 600);
}

static float IconPx() { return S.iconSize * D.at.scale * D.fit; }
static float DockPadY() { return IconPx() * .29f; }
static float DockHeight() { return IconPx() + DockPadY() * 2; }
static float DockMargin() { return 10 * D.at.scale; }

constexpr int kDockIconPx = 256, kStartIconPx = 128;
static void AskIcon(const AppPtr& a, int size);

// O desenho de um ícone, numa área de 100 x 100.
static void PaintDockIcon(Canvas& c, DockItem& it) {
    if (it.kind == Kind::Start)
        DrawStart(c);
    else if (it.kind == Kind::Trash)
        DrawTrash(c, D.trashFull);
    else if (!it.app || !DrawKnownApp(c, it.app->key)) {
        if (it.app && !it.app->icon && it.app->dockIcon == App::Asked)
            c.Plate(kTile, kTileR, T.off);
        else
            DrawAppTile(c, it.app ? it.app->icon.get() : nullptr);
    }
    if (it.badge > 0)
        DrawBadge(c, it.badge);
}

static void DrawItem(DockItem& it) {
    float px = IconPx() * S.magnification / 100;
    if (it.kind == Kind::Sep) {
        it.surf.Draw(4, (int)DockHeight(), 1, [&](Canvas& c) {
            float h = DockHeight();
            c.dc->FillRectangle({1, h * .2f, 1 + std::max(1.f, D.at.scale), h * .8f}, c.Brush(Ink(C(0x0A2A5A, .35f))).get());
        });
        it.vis.Size({4, DockHeight()});
    } else {
        // O ícone vem de outra thread, para um ícone lento não travar o Dock. Até lá, um
        // bloco neutro do mesmo tamanho.
        if (it.kind == Kind::App && it.app && !it.app->icon && it.app->dockIcon == App::NotAsked && !KnownApp(it.app->key)) {
            it.app->dockIcon = App::Asked;
            AskIcon(it.app, kDockIconPx);
        }
        it.surf.Draw((int)ceilf(px), (int)ceilf(px), px / 100, [&](Canvas& c) { PaintDockIcon(c, it); });
        it.vis.Size({ceilf(px), ceilf(px)});
    }
    auto br = G->comp.CreateSurfaceBrush(it.surf.s);
    br.BitmapInterpolationMode(wuc::CompositionBitmapInterpolationMode::Linear);
    it.vis.Brush(br);
    it.drawn = true;
}

static void DockLayout();
static bool ReduceMotion();

////////////////////////////////////////////////////////////////////////////////
// Animações do Dock
//
// Esconder e mostrar é uma animação do compositor, que roda na taxa da tela sem a interface.
// A interface conhece a curva e sabe onde o Dock está sem perguntar, para mover a área que
// recebe o mouse. A ampliação (como a rolagem do Iniciar) é calculada pela interface a cada
// quadro do compositor, avisada por uma thread que só existe enquanto algo se anima.

constexpr double kSlideMs = 380;
static const winrt::Windows::Foundation::Numerics::float2 kSlideEase1{.12f, .87f}, kSlideEase2{.5f, 1};

// A mesma curva de Bézier que o compositor segue: quanto do caminho já foi feito em `t`.
static float SlideEase(float t) {
    auto at = [](float u, float a, float b) { return 3 * (1 - u) * (1 - u) * u * a + 3 * (1 - u) * u * u * b + u * u * u; };
    float lo = 0, hi = 1;
    for (int i = 0; i < 20; i++) {
        float mid = (lo + hi) / 2;
        (at(mid, kSlideEase1.x, kSlideEase2.x) < t ? lo : hi) = mid;
    }
    return at((lo + hi) / 2, kSlideEase1.y, kSlideEase2.y);
}

static float SlideNow() {
    if (!D.sliding)
        return D.slideTo;
    float t = (float)std::clamp((Millis() - D.slideAt) / kSlideMs, 0., 1.);
    return D.slideFrom + (D.slideTo - D.slideFrom) * SlideEase(t);
}

static float SlideDistance() { return DockHeight() + DockMargin() * 2; }

// Atualiza a área que recebe o mouse e marca a próxima vez que ela muda: quando o Dock passa
// da metade do caminho e quando para.
static void SlideStep() {
    KillTimer(g_ctl, TIMER_SLIDE);
    if (!D.sliding)
        return;
    double done = Millis() - D.slideAt;
    D.sliding = done < kSlideMs;
    DockLayout();
    if (!D.sliding)
        return;
    double next = kSlideMs;
    if ((D.slideFrom - .5f) * (D.slideTo - .5f) < 0) {
        float want = (.5f - D.slideFrom) / (D.slideTo - D.slideFrom), lo = 0, hi = 1;
        for (int i = 0; i < 16; i++) {
            float mid = (lo + hi) / 2;
            (SlideEase(mid) < want ? lo : hi) = mid;
        }
        if (hi * kSlideMs >= done)
            next = hi * kSlideMs;
    }
    SetTimer(g_ctl, TIMER_SLIDE, (UINT)std::max(next - done + 1, 1.), nullptr);
}

// Interrompida no meio do caminho, a animação nova parte de onde o Dock está.
static void SlideTo(float to) {
    if (D.slideTo == to)
        return;
    D.slideFrom = SlideNow();
    D.slideTo = to;
    D.sliding = !ReduceMotion();
    if (!D.sliding) {
        KillTimer(g_ctl, TIMER_SLIDE);
        DockLayout();
        return;
    }
    D.slideAt = Millis();
    auto a = G->comp.CreateScalarKeyFrameAnimation();
    a.InsertKeyFrame(1, to * SlideDistance(), G->comp.CreateCubicBezierEasingFunction(kSlideEase1, kSlideEase2));
    a.Duration(std::chrono::milliseconds((int)kSlideMs));
    D.body.StartAnimation(L"Offset.Y", a);
    SlideStep();
}

// Relógio dos quadros. O número é ímpar enquanto há uma thread avisando.
std::atomic<unsigned> g_frameRun;
std::atomic<bool> g_framePosted;
HANDLE g_frameThread;

static DWORD WINAPI FrameThread(void* p) {
    unsigned run = (unsigned)(UINT_PTR)p;
    // Do Windows 11. Sem ela, DwmFlush, que também espera o próximo quadro.
    static const auto clock = (DWORD(WINAPI*)(UINT, const HANDLE*, DWORD))GetProcAddress(
        LoadLibraryExW(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "DCompositionWaitForCompositorClock");
    const HANDLE none = nullptr;  // nenhum evento próprio, mas a função exige a lista
    int hurried = 0;
    while (g_frameRun == run) {
        double before = Millis();
        // Com o relógio falhando, como com a tela apagada, o DwmFlush leva mais de meio segundo:
        // um intervalo curto faz as animações terminarem no tempo delas.
        if (clock ? clock(0, &none, 100) != 0 : FAILED(DwmFlush()))
            Sleep(8);
        // Várias esperas seguidas sem esperar nada: não há quadros, e não é para girar à toa.
        hurried = Millis() - before < .5 ? hurried + 1 : 0;
        if (hurried > 8)
            Sleep(8);
        // Um aviso de cada vez: a interface atrasada não acumula quadros.
        if (g_frameRun == run && !g_framePosted.exchange(true))
            PostMessageW(g_ctl, WM_APP_FRAME, 0, 0);
    }
    return 0;
}

static void StopFrames() {
    if (g_frameRun & 1)
        ++g_frameRun;
}

static bool StartFrames() {
    if (g_frameRun & 1)
        return true;
    unsigned run = ++g_frameRun;
    if (g_frameThread)
        CloseHandle(g_frameThread);  // a anterior sai sozinha no próximo quadro
    g_framePosted = false;
    g_frameThread = CreateThread(nullptr, 0, FrameThread, (void*)(UINT_PTR)run, 0, nullptr);
    if (!g_frameThread)
        ++g_frameRun;
    return g_frameThread != nullptr;
}

static float MagTarget() { return D.inside && D.slideTo == 0 && !g_drag.on ? 1.f : 0.f; }

// Depois de mudar o que o Dock deve mostrar: liga os quadros se a ampliação precisa andar.
static void Magnify() {
    if (D.mag == MagTarget())
        return;
    if (ReduceMotion() || !StartFrames()) {
        D.mag = MagTarget();
        D.magging = false;
        DockLayout();
    } else if (!D.magging) {
        D.magging = true;
        D.magAt = Millis();
    }
}

// Um quadro da ampliação. Devolve se ela continua.
static bool DockFrame() {
    if (!D.magging)
        return false;
    double now = Millis();
    float dt = (float)std::clamp((now - D.magAt) / 1000, 0., .05), to = MagTarget();
    D.magAt = now;
    D.mag += (to - D.mag) * (1 - expf(-dt * 16));
    if (ReduceMotion() || fabsf(to - D.mag) < .004f) {
        D.mag = to;
        D.magging = false;
    }
    DockLayout();
    return D.magging;
}

static void PaintTip() {
    const bool dropping = !g_drop.files.empty();
    int i = D.inside && !P.win.hwnd && !g_drag.on && !PeekShowing() && (D.mag > .3f || dropping) ? D.hot : -1;
    if (i >= (int)D.items.size() || (i >= 0 && D.items[i]->kind == Kind::Sep))
        i = -1;
    if (i < 0) {
        D.tipFor = -1;
        D.tip.IsVisible(false);
        return;
    }
    auto& it = *D.items[i];
    const std::wstring text = dropping && !g_drop.hint.empty() ? g_drop.hint : it.Name();
    float tw = TextWidth(text, 13.5f) + 24, th = 28;
    if (D.tipFor != i || D.tipText != text) {
        D.tipFor = i;
        D.tipText = text;
        D.tipSurf.Draw((int)ceilf(tw * D.at.scale), (int)ceilf(th * D.at.scale), D.at.scale, [&](Canvas& c) {
            c.Fill({.5f, .5f, tw - .5f, th - .5f}, 7, Ground(T.dark ? C(0x2E323A, .96f) : C(0xF7F9FC, .96f)));
            c.Stroke({.5f, .5f, tw - .5f, th - .5f}, 7, Ink(C(0x000000, .12f)));
            c.Center(text, {0, 0, tw, th - 1}, 13.5f, T.text);
        });
        D.tip.Size({(float)D.tipSurf.w, (float)D.tipSurf.h});
        D.tip.Brush(G->comp.CreateSurfaceBrush(D.tipSurf.s));
        D.tip.IsVisible(true);
    }
    float top = D.H - DockMargin() - DockPadY() - it.w - (th + 10) * D.at.scale;
    D.tip.Offset({roundf(std::clamp(it.x + it.w / 2 - D.tipSurf.w / 2.f, 4.f, std::max(4.f, D.W - D.tipSurf.w - 4.f))), roundf(top), 0});
}

static void PlaceEdges();
static void ShowEdges();

static void DockLayout() {
    if (!D.win.hwnd || D.items.empty())
        return;
    const float icon = IconPx(), gap = icon * .35f, padX = icon * .3f, sepW = 2 * D.at.scale;
    const float range = 2.4f * (icon + gap), k = (S.magnification / 100.f - 1) * D.mag;
    const size_t n = D.items.size();
    std::vector<float> base(n), w(n);
    float total = 0;
    // O ícone arrastado para longe não ocupa lugar: os outros fecham o vão.
    auto gone = [&](size_t i) { return g_drag.out && g_drag.removable && D.items[i] == g_drag.item; };
    for (size_t i = 0; i < n; i++) {
        base[i] = total;
        w[i] = D.items[i]->kind == Kind::Sep ? sepW : gone(i) ? -gap : icon;
        total += w[i] + (i + 1 < n ? gap : 0);
    }
    float x0 = (D.W - total) / 2, m = D.mouseX - x0;
    float big = 0;
    std::vector<float> nx(n), nw(n);
    for (size_t i = 0; i < n; i++) {
        float d = fabsf(m - (base[i] + w[i] / 2)) / range;
        float f = D.items[i]->kind != Kind::Sep && !gone(i) && d < 1 ? powf(cosf(d * 3.14159265f / 2), 2) : 0;
        nw[i] = w[i] * (1 + k * f);
        nx[i] = big;
        big += nw[i] + (i + 1 < n ? gap : 0);
    }
    // Mantém sob o mouse o mesmo ponto que estava ali sem ampliação.
    float start = x0 - (big - total) / 2;
    if (k > 0 && m > 0 && m < total) {
        for (size_t i = 0; i < n; i++) {
            float cell = w[i] + gap;
            if (m < base[i] + cell || i + 1 == n) {
                float t = (m - base[i]) / cell;
                start = D.mouseX - (nx[i] + t * (nw[i] + gap));
                break;
            }
        }
    }
    const float H = DockHeight(), bottom = D.H - DockMargin(), padY = DockPadY();
    D.left = start - padX;
    D.width = big + padX * 2;
    float r = icon * .46f;
    D.win.SetGlass(D.left, bottom - H, D.width, H, r);
    D.shadow.Offset({D.left - 40 * D.at.scale, bottom - H - 40 * D.at.scale, 0});
    D.shadow.Size({D.width + 80 * D.at.scale, H + 80 * D.at.scale});
    D.border.Offset({D.left, bottom - H, 0});
    D.border.Size({D.width, H});

    float tallest = 0;
    D.hot = -1;
    for (size_t i = 0; i < n; i++) {
        auto& it = *D.items[i];
        it.x = start + nx[i];
        it.w = nw[i];
        tallest = std::max(tallest, it.kind == Kind::Sep ? 0 : it.w);
        if (D.inside && D.mouseX >= it.x - gap / 2 && D.mouseX < it.x + it.w + gap / 2)
            D.hot = (int)i;
        const bool dragged = g_drag.on && D.items[i] == g_drag.item;
        if (dragged && it.dot)
            it.dot.IsVisible(false);
        if (!it.box || gone(i))
            continue;
        if (it.kind == Kind::Sep) {
            it.box.Offset({roundf(it.x), bottom - H, 0});
        } else {
            float z = it.w / it.vis.Size().x;
            it.box.Scale({z, z, 1});
            it.box.Offset({it.x, bottom - padY - it.w, 0});
        }
        if (it.dot) {
            it.dot.IsVisible(S.indicators && !it.windows.empty() && !dragged);
            it.dot.Offset({roundf(it.x + it.w / 2 - it.dot.Size().x / 2), roundf(bottom - padY * .5f - it.dot.Size().y / 2), 0});
        }
    }
    // Durante o esconder ou mostrar quem move o corpo é o compositor.
    D.slide = SlideNow();
    if (!D.sliding)
        D.body.Offset({0, D.slide * SlideDistance(), 0});
    PaintTip();

    // Janela que recebe o mouse: acompanha o Dock e cresce com a ampliação.
    RECT hr;
    int top = D.at.mon.bottom - D.H;
    if (D.slide > .5f) {
        hr = {D.at.mon.left + (int)D.left, D.at.mon.bottom - (int)ceilf(2 * D.at.scale), D.at.mon.left + (int)(D.left + D.width), D.at.mon.bottom};
    } else {
        float y = bottom - std::max(H, D.inside ? padY + tallest : 0.f);
        hr = {D.at.mon.left + (int)D.left, top + (int)y, D.at.mon.left + (int)(D.left + D.width), D.inside ? D.at.mon.bottom : top + (int)bottom};
    }
    if (!EqualRect(&hr, &D.hitRect)) {
        D.hitRect = hr;
        SetWindowPos(D.hit, nullptr, hr.left, hr.top, hr.right - hr.left, hr.bottom - hr.top, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    PlaceEdges();
}

static bool ForegroundCoversDock() {
    HWND h = GetForegroundWindow();
    RECT r, dock{D.at.mon.left + (int)D.left, D.at.mon.bottom - (int)(DockHeight() + DockMargin()), D.at.mon.left + (int)(D.left + D.width), D.at.mon.bottom}, both;
    if (!h || IsDesktop(h) || IsIconic(h) || !IsWindowVisible(h) || FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof r)))
        return false;
    DWORD pid;
    GetWindowThreadProcessId(h, &pid);
    return pid != GetCurrentProcessId() && IntersectRect(&both, &r, &dock);
}

// "Efeitos de animação" desligado no Windows: tudo muda de estado sem movimento.
static bool ReduceMotion() {
    BOOL on = TRUE;
    return SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &on, 0) && !on;
}

static void UpdateDockVisibility() {
    if (!D.win.hwnd)
        return;
    // Com o nosso Iniciar aberto, o Dock fica à mostra logo abaixo dele. Os painéis do
    // próprio Windows abrem no lugar do Dock, então ele sai da frente.
    const bool full = Covered(D.at);
    bool hide = full || g_flyoutOpen;
    if (g_drag.on && full)
        DockDragCancel();
    if (PeekShowing() && (hide || P.win.hwnd || PanelsOpen()))
        PeekClose();
    // Um menu ou o Iniciar de outra tela não seguram o Dock.
    const bool menu = P.win.hwnd && SameScreen(P.at, D.at);
    if (!hide && !StartOn(D.at) && !D.inside && !menu && !PeekShowing() && !g_drag.on)
        hide = S.dockMode == L"autohide" || (S.dockMode == L"smart" && ForegroundCoversDock());
    SlideTo(hide ? 1.f : 0.f);
    Magnify();
    ShowWindow(D.hit, full ? SW_HIDE : SW_SHOWNOACTIVATE);
    ShowEdges();
}

static void Bounce(DockItem& it) {
    if (ReduceMotion())
        return;
    auto a = G->comp.CreateScalarKeyFrameAnimation();
    float h = it.vis.Size().y * .4f;
    auto up = G->comp.CreateCubicBezierEasingFunction({.2f, .6f}, {.4f, 1});
    auto down = G->comp.CreateCubicBezierEasingFunction({.6f, 0}, {.8f, .4f});
    a.InsertKeyFrame(.5f, -h, up);
    a.InsertKeyFrame(1, 0, down);
    a.Duration(std::chrono::milliseconds(560));
    a.IterationCount(3);
    it.vis.StartAnimation(L"Offset.Y", a);
}

static BOOL CALLBACK CollectAppWindow(HWND h, LPARAM p) {
    if (IsAppWindow(h))
        ((std::vector<HWND>*)p)->push_back(h);
    return TRUE;
}

static std::vector<HWND> ZOrderedAppWindows() {
    std::vector<HWND> v;
    EnumWindows(CollectAppWindow, (LPARAM)&v);
    return v;
}

static std::vector<HWND> AppWindows(const std::wstring& key) {
    std::vector<HWND> r;
    for (HWND h : ZOrderedAppWindows())
        if (auto a = ResolveWindow(h); a && a->key == key)
            r.push_back(h);
    return r;
}

std::map<std::wstring, std::vector<std::wstring>> g_lists;  // só este processo as grava

static std::vector<std::wstring> StoredList(PCWSTR name) {
    if (auto i = g_lists.find(name); i != g_lists.end())
        return i->second;
    std::vector<std::wstring> v;
    std::vector<WCHAR> b(32768);
    Wh_GetStringValue(name, b.data(), b.size());
    std::wstring s = b.data();
    for (size_t i = 0; i < s.size();) {
        size_t e = std::min(s.find(L'|', i), s.size());
        if (e > i)
            v.push_back(s.substr(i, e - i));
        i = e + 1;
    }
    g_lists[name] = v;
    return v;
}

static void StoreList(PCWSTR name, const std::vector<std::wstring>& v) {
    std::wstring s;
    for (auto& i : v)
        s += i + L"|";
    g_lists[name] = v;
    Wh_SetStringValue(name, s.c_str());
}

// Quantas vezes cada app foi aberto pelo MacUI, para os mais usados virem primeiro na busca.
// Fica só no computador, com a identidade do app e a contagem: nada do que é digitado. Com o
// rastreamento de apps desligado no Windows, nada é contado, e o que havia é apagado.
static bool UsageAllowed() {
    return RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"Start_TrackProgs", 1) != 0;
}

static std::map<std::wstring, int> AppUses() {
    std::map<std::wstring, int> r;
    auto v = StoredList(L"appUse");  // "contagem app"
    if (!UsageAllowed()) {
        if (!v.empty())
            StoreList(L"appUse", {});
        return r;
    }
    for (auto& e : v)
        if (size_t p = e.find(L' '); p != e.npos)
            r[e.substr(p + 1)] = std::clamp(_wtoi(e.c_str()), 1, 1000);
    return r;
}

static void CountUse(const std::wstring& key) {
    if (key.empty() || key.size() > 300 || key.find(L'|') != key.npos || !UsageAllowed())
        return;
    auto uses = AppUses();
    // Passado o teto, tudo cai pela metade: o que deixou de ser usado perde a vez.
    if (++uses[key] > 40)
        for (auto& u : uses)
            u.second /= 2;
    std::vector<std::pair<int, std::wstring>> v;
    for (auto& u : uses)
        if (u.second > 0)
            v.push_back({u.first == key ? 2000 : u.second, std::to_wstring(u.second) + L" " + u.first});
    std::stable_sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.first > b.first; });
    std::vector<std::wstring> keep;
    for (auto& e : v)
        if (keep.size() < 60)
            keep.push_back(e.second);
    StoreList(L"appUse", keep);
}

static bool Contains(const std::vector<std::wstring>& v, const std::wstring& s) {
    return std::find(v.begin(), v.end(), s) != v.end();
}

static AppPtr AppFromToken(const std::wstring& t) {
    static const std::map<std::wstring, std::vector<PCWSTR>> known = {
        {L"explorer", {L"Microsoft.Windows.Explorer"}},
        {L"edge", {L"MSEdge"}},
        {L"word", {L"Microsoft.Office.WINWORD.EXE.15"}},
        {L"excel", {L"Microsoft.Office.EXCEL.EXE.15"}},
        {L"copilot", {L"Microsoft.Copilot_8wekyb3d8bbwe!App", L"Microsoft.MicrosoftOfficeHub_8wekyb3d8bbwe!Microsoft.MicrosoftOfficeHub"}},
        {L"store", {L"Microsoft.WindowsStore_8wekyb3d8bbwe!App"}},
        {L"settings", {L"windows.immersivecontrolpanel_cw5n1h2txyewy!microsoft.windows.immersivecontrolpanel"}},
        {L"terminal", {L"Microsoft.WindowsTerminal_8wekyb3d8bbwe!App"}},
        {L"photos", {L"Microsoft.Windows.Photos_8wekyb3d8bbwe!App"}},
    };
    if (auto k = known.find(Lower(t)); k != known.end()) {
        for (auto id : k->second)
            if (auto a = FindAumid(id))
                return a;
        return nullptr;
    }
    if (auto a = FindAumid(t))
        return a;
    WCHAR p[MAX_PATH]{};
    ExpandEnvironmentStringsW(t.c_str(), p, MAX_PATH);
    return AppFromExe(p);
}

std::vector<BYTE> g_pinsData;  // a lista de fixados já lida

// Os fixados da barra de tarefas, na ordem em que estão nela. A lista oficial fica
// no registro e inclui os apps da Store, que não criam atalho na pasta TaskBar.
// Cada item é um byte, o tamanho e o identificador do shell; 0xFF termina.
static std::vector<AppPtr> TaskbarPins() {
    constexpr PCWSTR key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband";
    static std::vector<AppPtr> cache;
    DWORD cb = 0;
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Favorites", RRF_RT_REG_BINARY, nullptr, nullptr, &cb) || !cb)
        return {};
    std::vector<BYTE> data(cb);
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Favorites", RRF_RT_REG_BINARY, nullptr, data.data(), &cb))
        return {};
    data.resize(cb);
    if (data == g_pinsData)
        return cache;
    std::vector<AppPtr> v;
    for (size_t i = 0; i + 5 < data.size() && data[i] != 0xFF;) {
        DWORD size;
        memcpy(&size, &data[i + 1], sizeof size);
        if (size < 2 || size > data.size() - i - 5)
            break;
        std::vector<BYTE> id(data.begin() + i + 5, data.begin() + i + 5 + size);
        i += 5 + size;
        com_ptr<IShellItem2> it;
        if (FAILED(SHCreateItemFromIDList((PCIDLIST_ABSOLUTE)id.data(), IID_PPV_ARGS(it.put()))))
            continue;
        AppPtr a = FindAumid(PropStr(it.get(), kPropAumid));
        if (!a)
            if (std::wstring t = PropStr(it.get(), kPropTarget); !t.empty())
                a = AppFromExe(t);
        if (a)
            v.push_back(a);
    }
    g_pinsData = std::move(data);
    cache = v;
    return v;
}

static std::wstring UserSid() {
    std::wstring s;
    HANDLE tok;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok))
        return s;
    alignas(TOKEN_USER) BYTE buf[256];
    DWORD cb = sizeof buf;
    PWSTR sid = nullptr;
    if (GetTokenInformation(tok, TokenUser, buf, cb, &cb) && ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &sid)) {
        s = sid;
        LocalFree(sid);
    }
    CloseHandle(tok);
    return s;
}

// Consultar a Lixeira lê um arquivo por item apagado e pode acordar discos parados. Por
// isso roda em outra thread e, a menos que `force` peça, só quando a pasta dela mudou.
// Uma lixeira do usuário: a pasta dele na unidade e quando ela mudou pela última vez.
struct TrashBin {
    std::wstring folder;
    ULONGLONG changed;
    // Só a unidade do Windows é vigiada: manter uma pasta aberta em um disco externo
    // impediria a remoção segura dele.
    bool watch;
};

static std::vector<TrashBin> ReadTrashBins() {
    static const std::wstring sid = UserSid();
    WCHAR windows[MAX_PATH]{};
    GetWindowsDirectoryW(windows, MAX_PATH);
    std::vector<TrashBin> out;
    DWORD drives = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        std::wstring root = std::wstring(1, (WCHAR)(L'A' + i)) + L":\\";
        WIN32_FILE_ATTRIBUTE_DATA fa;
        if (drives >> i & 1 && GetDriveTypeW(root.c_str()) == DRIVE_FIXED && GetFileAttributesExW((root + L"$Recycle.Bin\\" + sid).c_str(), GetFileExInfoStandard, &fa))
            out.push_back({root + L"$Recycle.Bin\\" + sid, (ULONGLONG)fa.ftLastWriteTime.dwHighDateTime << 32 | fa.ftLastWriteTime.dwLowDateTime,
                           towupper(windows[0]) == root[0]});
    }
    return out;
}

static void CheckTrash(bool force);
static void WatchTrash(const std::vector<TrashBin>& bins);

std::vector<HWND> g_appWindows;  // as que o Dock já conhece

// No modo sempre visível, reserva o espaço que o Dock ocupa de fato.
static void SetDockSpace() {
    if (!D.appbar)
        return;
    APPBARDATA d{sizeof d};
    d.hWnd = D.hit;
    d.uEdge = ABE_BOTTOM;
    d.rc = {D.at.mon.left, D.at.mon.bottom - (int)(DockHeight() + DockMargin() * 1.5f), D.at.mon.right, D.at.mon.bottom};
    SHAppBarMessage(ABM_SETPOS, &d);
}

static void PaintDockFrame();
static void SetDockInsets();
static float DockFit();

static void RefreshDock() {
    std::erase_if(g_resolved, [](auto& i) { return !IsWindow(i.first); });
    if (!D.win.hwnd)
        return;
    if (g_drag.on) {  // o que está sendo arrastado não muda de lugar sozinho
        g_drag.stale = true;
        return;
    }
    std::vector<ItemPtr> old = std::move(D.items), next;
    auto add = [&](Kind kind, const std::wstring& key, AppPtr app, bool pinned) -> ItemPtr {
        for (auto& i : next)
            if (i->key == key)
                return i;
        for (auto& i : old)
            if (i->key == key) {
                i->pinned = pinned;
                i->windows.clear();
                next.push_back(i);
                return i;
            }
        auto i = std::make_shared<DockItem>();
        i->kind = kind;
        i->key = key;
        i->app = app;
        if (app && app->dockIcon == App::NoIcon)
            app->dockIcon = App::NotAsked;  // um item novo tenta de novo
        i->pinned = pinned;
        next.push_back(i);
        return i;
    };
    auto extra = StoredList(L"dockPinned"), removed = StoredList(L"dockRemoved");
    auto pin = [&](AppPtr a) {
        if (a && !Contains(removed, a->key))
            add(Kind::App, a->key, a, true);
    };
    for (auto& t : S.dockApps) {
        if (Lower(t) == L"start")
            add(Kind::Start, L":start", nullptr, true);
        else
            pin(AppFromToken(t));
    }
    if (S.taskbarPins)
        for (auto& a : TaskbarPins())
            pin(a);
    for (auto& k : extra) {
        auto i = Db.byAumid.find(k);
        pin(i != Db.byAumid.end() ? i->second : AppFromExe(k));
    }
    // Depois do primeiro arraste, a ordem é a do MacUI: o que apareceu depois vai para o fim.
    if (auto order = StoredList(L"dockOrder"); !order.empty()) {
        auto at = [&](const ItemPtr& i) { return std::find(order.begin(), order.end(), i->key) - order.begin(); };
        std::stable_sort(next.begin(), next.end(), [&](const ItemPtr& a, const ItemPtr& b) { return at(a) < at(b); });
    }
    std::vector<ItemPtr> running;
    auto wins = ZOrderedAppWindows();
    for (auto w = wins.rbegin(); w != wins.rend(); ++w) {
        auto a = ResolveWindow(*w);
        if (!a)
            continue;
        ItemPtr it;
        for (auto& i : next)
            if (i->key == a->key)
                it = i;
        if (!it && S.runningApps)
            it = add(Kind::App, a->key, a, false);
        if (it)
            it->windows.insert(it->windows.begin(), *w);
    }
    g_appWindows = std::move(wins);
    // Apps abertos mantêm a ordem em que apareceram.
    std::stable_sort(next.begin(), next.end(), [&](const ItemPtr& a, const ItemPtr& b) {
        auto rank = [&](const ItemPtr& i) {
            if (i->pinned)
                return -1;
            auto p = std::find(old.begin(), old.end(), i);
            return p == old.end() ? INT_MAX : (int)(p - old.begin());
        };
        return rank(a) < rank(b);
    });
    add(Kind::Sep, L":sep", nullptr, true);
    add(Kind::Trash, L":trash", nullptr, true);
    for (auto& i : old)
        if (std::find(next.begin(), next.end(), i) == next.end() && i->box) {
            D.body.Children().Remove(i->box);
            if (i->dot)
                D.body.Children().Remove(i->dot);
        }
    D.items = std::move(next);
    if (float fit = DockFit(); fabsf(fit - D.fit) > .005f) {
        D.fit = fit;
        PaintDockFrame();
        SetDockInsets();
        SetDockSpace();
        for (auto& i : D.items)
            i->drawn = false;
    }
    for (auto& i : D.items) {
        if (int n = BadgeCount(*i); n != i->badge) {
            i->badge = n;
            i->drawn = false;
        }
        if (!i->box) {
            i->box = G->comp.CreateContainerVisual();
            i->vis = G->comp.CreateSpriteVisual();
            i->box.Children().InsertAtTop(i->vis);
            D.body.Children().InsertBelow(i->box, D.tip);
            if (i->kind == Kind::App) {
                i->dot = G->comp.CreateSpriteVisual();
                i->dot.Size({(float)D.dotSurf.w, (float)D.dotSurf.h});
                i->dot.Brush(G->comp.CreateSurfaceBrush(D.dotSurf.s));
                D.body.Children().InsertBelow(i->dot, D.tip);
            }
        }
        if (!i->drawn)
            DrawItem(*i);
    }
    D.tipFor = -1;
    DockLayout();
    PeekRefresh();
}

// As contagens mudaram: redesenha só os ícones que mudaram.
static void BadgeApply() {
    for (auto& i : D.items)
        if (int n = BadgeCount(*i); n != i->badge) {
            i->badge = n;
            if (i->drawn)
                DrawItem(*i);
        }
}

static void DockClick(ItemPtr it) {
    PeekClose();
    if (it->badge)  // o que for lido no app sai do número sem esperar a próxima leitura
        SetTimer(g_ctl, TIMER_BADGE, 3000, nullptr);
    switch (it->kind) {
        case Kind::Start:
            if (S.startMenu)
                ToggleStart(false);
            else
                SendChord({VK_LWIN});
            return;
        case Kind::Trash:
            Open(L"shell:RecycleBinFolder");
            return;
        case Kind::Sep:
            return;
        case Kind::App:
            break;
    }
    auto w = AppWindows(it->key);
    if (w.empty()) {
        Bounce(*it);
        CountUse(it->app->key);
        Open(it->app->parse);
        return;
    }
    // Uma janela minimizada pode continuar em primeiro plano, se não houver outra para
    // assumir o lugar dela.
    HWND fg = GetForegroundWindow();
    if (IsIconic(fg) || std::find(w.begin(), w.end(), fg) == w.end())
        ActivateWindow(w.front());
    else if (w.size() == 1)
        ShowWindowAsync(fg, SW_MINIMIZE);
    else
        ActivateWindow(w.back());  // alterna entre as janelas do app
}

static void PinToDock(const std::wstring& key, bool on) {
    auto a = StoredList(L"dockPinned"), r = StoredList(L"dockRemoved");
    std::erase(a, key);
    std::erase(r, key);
    (on ? a : r).push_back(key);
    StoreList(L"dockPinned", a);
    StoreList(L"dockRemoved", r);
    if (auto o = StoredList(L"dockOrder"); !on && std::erase(o, key))  // se voltar, vai para o fim
        StoreList(L"dockOrder", o);
    RefreshDock();
}

static void DockMenu(ItemPtr it) {
    Menu m;
    const MenuItem sep{};
    if (it->kind == Kind::Start) {
        m = {{Tr(L"Sobre o Windows", L"About Windows"), L"", OpenAbout}, Go(Tr(L"Ajustes do Sistema…", L"System Settings…"), L"ms-settings:"), {Tr(L"Menu de Energia", L"Power User Menu"), L"Win+X", [] { SendChord({VK_LWIN, 'X'}); }}};
    } else if (it->kind == Kind::Trash) {
        m = {Go(Tr(L"Abrir", L"Open"), L"shell:RecycleBinFolder"), sep, {Tr(L"Esvaziar Lixeira…", L"Empty Recycle Bin…"), L"", [] {
                 // Sem flags: o próprio Windows pede a confirmação.
                 std::thread([] { ComThread com; SHEmptyRecycleBinW(nullptr, nullptr, 0); PostMessageW(g_ctl, WM_APP_REFRESH, 0, 0); }).detach();
             }, D.trashFull}};
    } else if (it->kind == Kind::App) {
        auto wins = AppWindows(it->key);
        for (HWND h : wins)
            m.push_back({TitleOf(h), L"", [h] { ActivateWindow(h); }, true, h == g_fg});
        m.push_back(sep);
        m.push_back({wins.empty() ? Tr(L"Abrir", L"Open") : Tr(L"Abrir Outra Janela", L"Open Another Window"), L"", [p = it->app->parse, key = it->app->key] {
            CountUse(key);
            Open(p);
        }});
        m.push_back({Tr(L"Manter no Dock", L"Keep in Dock"), L"", [key = it->key, on = it->pinned] { PinToDock(key, !on); }, true, it->pinned});
        if (!wins.empty()) {
            m.push_back(sep);
            m.push_back({Tr(L"Ocultar", L"Hide"), L"", [wins] { for (HWND h : wins) ShowWindowAsync(h, SW_MINIMIZE); }});
            m.push_back({Tr(L"Encerrar", L"Quit"), L"", [key = it->key] { CloseAll(key); }});
        }
    }
    if (m.empty())
        return;
    OpenPopup(m, D.at.mon.left + (int)(it->x + it->w / 2), D.at.mon.bottom - (int)(DockMargin() + DockHeight() + 8 * D.at.scale), 1000 + D.hot, true);
}

////////////////////////////////////////////////////////////////////////////////
// Arrastar os ícones do Dock
//
// Arrastar muda a ordem; solto longe do Dock, o app sai dele (a barra de tarefas do Windows
// não muda). A partir do primeiro arraste a ordem é do MacUI e fica guardada em `dockOrder`.
// Esc, o outro botão ou perder o mouse devolvem tudo ao lugar.

// A ordem do que está fixado agora. O que está guardado e não apareceu desta vez (a lista de
// apps ainda chegando, um app sendo atualizado) continua onde estava.
static void SaveDockOrder() {
    std::vector<std::wstring> order, old = StoredList(L"dockOrder"), removed = StoredList(L"dockRemoved");
    for (auto& i : D.items)
        if (i->pinned && (i->kind == Kind::App || i->kind == Kind::Start))
            order.push_back(i->key);
    for (size_t k = 0; k < old.size(); k++) {
        if (Contains(order, old[k]) || Contains(removed, old[k]))
            continue;
        size_t at = 0;  // logo depois do vizinho anterior que continua lá
        for (size_t j = k; j-- > 0;)
            if (auto i = std::find(order.begin(), order.end(), old[j]); i != order.end()) {
                at = (size_t)(i - order.begin()) + 1;
                break;
            }
        order.insert(order.begin() + at, old[k]);
    }
    StoreList(L"dockOrder", order);
}

// O ícone que acompanha o mouse, com "Remover" por cima quando soltar vai tirá-lo do Dock.
static void PaintGhost(POINT p) {
    auto& g = g_drag.ghost;
    const bool say = g_drag.out && g_drag.removable;
    const std::wstring label = Tr(L"Remover", L"Remove");
    const float icon = IconPx() * 1.15f / D.at.scale, lw = TextWidth(label, 13.5f) + 24, lh = 28;
    const float w = std::max(icon, lw), h = lh + 6 + icon;
    const int pw = (int)ceilf(w * D.at.scale), ph = (int)ceilf(h * D.at.scale);
    g.Paint(pw, ph, [&](Canvas& c) {
        if (say) {
            Rect r{(w - lw) / 2 + .5f, .5f, (w + lw) / 2 - .5f, lh - .5f};
            c.Fill(r, 7, Ground(T.dark ? C(0x2E323A, .96f) : C(0xF7F9FC, .96f)));
            c.Stroke(r, 7, Ink(C(0x000000, .12f)));
            c.Center(label, {0, 0, w, lh - 1}, 13.5f, T.text);
        }
        D2D1_MATRIX_3X2_F old;
        c.dc->GetTransform(&old);
        c.dc->SetTransform(D2D1::Matrix3x2F::Scale(icon / 100, icon / 100) * D2D1::Matrix3x2F::Translation((w - icon) / 2, lh + 6) *
                           *D2D1::Matrix3x2F::ReinterpretBaseType(&old));
        PaintDockIcon(c, *g_drag.item);
        c.dc->SetTransform(old);
    }, D.at.scale);
    SetWindowPos(g.hwnd, HWND_TOPMOST, p.x - pw / 2, p.y - (int)((lh + 6 + icon / 2) * D.at.scale), pw, ph, SWP_NOACTIVATE);
}

static LRESULT CALLBACK DragKeyHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && g_drag.on && (w == WM_KEYDOWN || w == WM_SYSKEYDOWN) && ((KBDLLHOOKSTRUCT*)l)->vkCode == VK_ESCAPE) {
        RunLater(DockDragCancel);
        return 1;
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static void DockDragStart() {
    g_drag.on = true;
    g_drag.before = D.items;
    g_drag.removable = g_drag.item->kind == Kind::App && g_drag.item->pinned;
    KillTimer(g_ctl, TIMER_PEEK);
    PeekClose();
    ClosePopup();
    if (g_drag.item->box)
        g_drag.item->box.IsVisible(false);
    HWND wnd = MakeWindow(L"MacUI.DockDrag", SafeProc<PlainProc>, kOverlayEx | WS_EX_LAYERED | WS_EX_TRANSPARENT, WS_POPUP, {g_drag.from.x, g_drag.from.y, g_drag.from.x + 1, g_drag.from.y + 1});
    g_drag.ghost.Attach(wnd);
    PaintGhost(g_drag.from);
    ShowWindow(wnd, SW_SHOWNOACTIVATE);
    g_drag.key = SetWindowsHookExW(WH_KEYBOARD_LL, DragKeyHook, g_inst, 0);
    D.tipFor = -1;
    Magnify();
}

// Enquanto o botão está apertado: só depois da distância de arraste do sistema.
static void DockDragMove(POINT p) {
    if (!g_drag.item || (g_drag.item->kind != Kind::App && g_drag.item->kind != Kind::Start))
        return;
    if (!g_drag.on) {
        UINT dpi = (UINT)(96 * D.at.scale + .5f);
        if (abs(p.x - g_drag.from.x) <= GetSystemMetricsForDpi(SM_CXDRAG, dpi) && abs(p.y - g_drag.from.y) <= GetSystemMetricsForDpi(SM_CYDRAG, dpi))
            return;
        DockDragStart();
    }
    const bool out = p.y < D.at.mon.bottom - (int)(DockMargin() + DockHeight() + IconPx() * 1.2f);
    const bool changed = out != g_drag.out;
    g_drag.out = out;
    if (!out) {
        std::vector<ItemPtr> next, rest;  // antes do separador; o separador e a Lixeira
        int pinned = 0;
        for (auto& i : D.items)
            if (i != g_drag.item) {
                (i->kind == Kind::Sep || !rest.empty() ? rest : next).push_back(i);
                pinned += rest.empty() && i->pinned;
            }
        // As casas têm todas o mesmo tamanho, então a conta não muda enquanto os ícones andam.
        const float icon = IconPx(), cell = icon * 1.35f, n = (float)next.size() + 1 + rest.size();
        const float total = (n - 1) * icon + 2 * D.at.scale + (n - 1) * icon * .35f;
        const float x = (float)(p.x - D.at.mon.left) - (D.W - total) / 2 + icon * .175f;
        // Um fixado não passa para o meio dos apps abertos.
        const int last = g_drag.item->pinned ? pinned : (int)next.size();
        next.insert(next.begin() + std::clamp((int)floorf(x / cell), 0, last), g_drag.item);
        next.insert(next.end(), rest.begin(), rest.end());
        D.items = std::move(next);
    }
    PaintGhost(p);
    if (changed)
        D.tipFor = -1;
    DockLayout();
}

// Termina o arraste (ou só o toque). `restore`: a ordem volta a ser a de antes.
static void DockDragEnd(bool restore) {
    if (!g_drag.item)
        return;
    DockDrag d = g_drag;
    g_drag = {};
    if (GetCapture() == D.hit)
        ReleaseCapture();
    if (!d.on)
        return;
    if (d.key)
        UnhookWindowsHookEx(d.key);
    d.ghost.Destroy();
    if (d.item->box)
        d.item->box.IsVisible(true);
    if (restore)
        D.items = d.before;
}

// Depois do arraste: o mouse pode ter saído do Dock sem o Windows avisar.
static void DockAfterDrag() {
    POINT p;
    D.inside = GetCursorPos(&p) && WindowFromPoint(p) == D.hit;
    D.tipFor = -1;
    DockLayout();
    UpdateDockVisibility();
}

static void DockDragCancel() {
    if (!g_drag.item)
        return;
    const bool was = g_drag.on, stale = g_drag.stale;
    DockDragEnd(true);
    if (!was)
        return;
    if (stale)
        RefreshDock();
    DockAfterDrag();
}

static void DockDropItem() {
    ItemPtr it = g_drag.item;
    const bool out = g_drag.out, removable = g_drag.removable;
    const std::vector<ItemPtr> before = g_drag.before;
    DockDragEnd(out);  // longe do Dock, a ordem não muda
    if (out) {
        if (removable) {
            PinToDock(it->key, false);
            DockAfterDrag();
            return;
        }
    } else if (D.items != before) {
        // Um app aberto que foi parar entre os fixados passa a ser fixado.
        auto next = std::find(D.items.begin(), D.items.end(), it) + 1;
        if (!it->pinned && next < D.items.end() && (*next)->kind != Kind::Sep && (*next)->pinned) {
            auto a = StoredList(L"dockPinned"), r = StoredList(L"dockRemoved");
            std::erase(a, it->key);
            std::erase(r, it->key);
            a.push_back(it->key);
            StoreList(L"dockPinned", a);
            StoreList(L"dockRemoved", r);
            it->pinned = true;
        }
        if (it->pinned)
            SaveDockOrder();
    }
    RefreshDock();
    DockAfterDrag();
}

////////////////////////////////////////////////////////////////////////////////
// Prévias das janelas
//
// As miniaturas são do próprio Windows (DWM), ao vivo, desenhadas por ele por cima da
// janela da prévia: por isso nada nosso fica sobre elas. Sem miniatura, o ícone do app.

constexpr float kPeekW = 200, kPeekH = 124, kPeekHead = 30, kPeekPad = 6, kPeekGap = 6, kPeekEdge = 8, kPeekMore = 24;
constexpr UINT kPeekWait = 500, kPeekSwitch = 120, kPeekGrace = 350, kPeekAsk = 700;

static void PeekPaint() {
    const int pw = g_peek.rc.right - g_peek.rc.left, ph = g_peek.rc.bottom - g_peek.rc.top;
    AppPtr app;
    for (auto& i : D.items)
        if (i->key == g_peek.key)
            app = i->app;
    g_peek.win.Paint(pw, ph, [&](Canvas& c) {
        for (int i = 0; i < (int)g_peek.cards.size(); i++) {
            auto& k = g_peek.cards[i];
            const bool hot = i == g_peek.hot;
            if (hot)
                c.Plate(k.card, 8, T.hover, true);
            const float cx = (k.close.left + k.close.right) / 2, cy = (k.close.top + k.close.bottom) / 2;
            const bool red = hot && g_peek.onClose;
            c.Disc(cx, cy, 7.5f, red ? C(0xFF5F57) : T.off, red);
            const auto x = !red ? T.text : g_hc.on ? OnAccent() : C(0x000000, .65f);
            c.Line(cx - 2.7f, cy - 2.7f, cx + 2.7f, cy + 2.7f, x, 1.4f);
            c.Line(cx - 2.7f, cy + 2.7f, cx + 2.7f, cy - 2.7f, x, 1.4f);
            const float t0 = S.buttonsLeft ? k.close.right + 6 : k.card.left + 9, t1 = S.buttonsLeft ? k.card.right - 8 : k.close.left - 6;
            c.Text(k.title, {t0, k.card.top, t1, k.card.top + kPeekHead - 1}, 12.5f, T.text);
            if (!k.live) {
                c.Plate(k.picture, 6, T.off);
                const float mx = (k.picture.left + k.picture.right) / 2, my = (k.picture.top + k.picture.bottom) / 2 - (k.minimized ? 8 : 0);
                const float s = std::min(56.f, (k.picture.bottom - k.picture.top) * .55f);
                D2D1_MATRIX_3X2_F old;
                c.dc->GetTransform(&old);
                c.dc->SetTransform(D2D1::Matrix3x2F::Scale(s / 100, s / 100) * D2D1::Matrix3x2F::Translation(mx - s / 2, my - s / 2) *
                                   *D2D1::Matrix3x2F::ReinterpretBaseType(&old));
                if (!app || !DrawKnownApp(c, app->key))
                    DrawAppTile(c, app ? app->icon.get() : nullptr);
                c.dc->SetTransform(old);
                if (k.minimized)
                    c.Center(Tr(L"Minimizada", L"Minimized"), {k.picture.left, my + s / 2, k.picture.right, my + s / 2 + 18}, 12, T.dim);
            }
        }
        if (g_peek.more > 0) {
            const std::wstring t = FillIn(Tr(L"Mais {0} no menu do ícone (botão direito)", L"{0} more in the icon menu (right-click)"),
                                          std::to_wstring(g_peek.more));
            c.Center(t, {0, g_peek.h - kPeekEdge - kPeekMore, g_peek.w, g_peek.h - kPeekEdge}, 12, T.dim);
        }
        c.Edge(g_peek.w, g_peek.h);
    }, D.at.scale);
}

// Desfaz a janela e as miniaturas, sem mexer no Dock.
static void PeekDrop() {
    for (auto& k : g_peek.cards)
        if (k.thumb)
            DwmUnregisterThumbnail(k.thumb);
    g_peek.cards.clear();
    if (g_peek.esc)
        UnhookWindowsHookEx(g_peek.esc);
    g_peek.esc = nullptr;
    g_peek.win.Destroy();
    g_peek.key.clear();
    g_peek.hot = -1;
    g_peek.onClose = false;
    g_peek.more = 0;
}

static void PeekClose() {
    g_peek.wanted.clear();
    if (g_ctl) {
        KillTimer(g_ctl, TIMER_PEEK);
        KillTimer(g_ctl, TIMER_PEEK_CLOSE);
    }
    if (!PeekShowing())
        return;
    PeekDrop();
    D.tipFor = -1;
    UpdateDockVisibility();
    DockLayout();
}

static LRESULT CALLBACK PeekKeyHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && PeekShowing() && (w == WM_KEYDOWN || w == WM_SYSKEYDOWN) && ((KBDLLHOOKSTRUCT*)l)->vkCode == VK_ESCAPE) {
        RunLater(PeekClose);
        return 1;
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static int PeekHit(LPARAM l, bool& close) {
    const float x = GET_X_LPARAM(l) / D.at.scale, y = GET_Y_LPARAM(l) / D.at.scale;
    auto in = [&](const Rect& r) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; };
    for (int i = 0; i < (int)g_peek.cards.size(); i++)
        if (in(g_peek.cards[i].card)) {
            // A área do × é um pouco maior que o desenho.
            const Rect& b = g_peek.cards[i].close;
            close = in({b.left - 4, b.top - 4, b.right + 4, b.bottom + 4});
            return i;
        }
    close = false;
    return -1;
}

// Pede para fechar, como o × da própria janela: o app pode perguntar se quer salvar.
static void PeekCloseWindow(HWND h) {
    if (!PostMessageW(h, WM_SYSCOMMAND, SC_CLOSE, 0)) {  // de administrador: só a pessoa fecha
        PeekClose();
        ActivateWindow(h);
        return;
    }
    g_closing.push_back(h);
    SetTimer(g_ctl, TIMER_PEEK_ASK, kPeekAsk, nullptr);
}

// Uma janela que não fechou deve estar perguntando algo: vem para a frente, para a pergunta
// não ficar escondida.
static void PeekAsked() {
    KillTimer(g_ctl, TIMER_PEEK_ASK);
    std::vector<HWND> v = std::move(g_closing);
    g_closing.clear();
    for (HWND h : v)
        if (IsWindow(h) && IsWindowVisible(h) && !IsCloaked(h)) {
            PeekClose();
            ActivateWindow(h);
            if (HWND top = GetLastActivePopup(h); top != h && IsWindowVisible(top))
                SetForegroundWindow(top);
            break;
        }
}

static LRESULT PeekProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            KillTimer(g_ctl, TIMER_PEEK_CLOSE);
            KillTimer(g_ctl, TIMER_PEEK);
            g_peek.wanted.clear();
            bool close;
            int i = PeekHit(l, close);
            if (i != g_peek.hot || close != g_peek.onClose) {
                g_peek.hot = i;
                g_peek.onClose = close;
                PeekPaint();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_peek.hot = -1;
            g_peek.onClose = false;
            PeekPaint();
            SetTimer(g_ctl, TIMER_PEEK_CLOSE, kPeekGrace, nullptr);
            return 0;
        case WM_LBUTTONUP:
        case WM_MBUTTONUP: {  // o botão do meio fecha, como na barra de tarefas
            bool close;
            int i = PeekHit(l, close);
            if (i < 0)
                return 0;
            HWND target = g_peek.cards[i].window;
            RunLater([target, shut = close || m == WM_MBUTTONUP] {
                if (shut)
                    return PeekCloseWindow(target);
                PeekClose();
                ActivateWindow(target);
            });
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

// Monta a prévia do app: um cartão por janela, acima do Dock, sem passar da barra de menus.
static void PeekShow(const std::wstring& key, float anchor) {
    std::vector<HWND> wins = AppWindows(key);
    // As que já estavam na prévia ficam no lugar; as novas vão para o fim.
    if (g_peek.key == key) {
        std::vector<HWND> kept;
        for (auto& k : g_peek.cards)
            if (std::find(wins.begin(), wins.end(), k.window) != wins.end())
                kept.push_back(k.window);
        for (HWND h : wins)
            if (std::find(kept.begin(), kept.end(), h) == kept.end())
                kept.push_back(h);
        wins = std::move(kept);
    }
    PeekDrop();
    if (wins.empty() || !D.win.hwnd)
        return PeekClose();
    const int n = (int)wins.size();
    const float monW = (D.at.mon.right - D.at.mon.left) / D.at.scale, barH = BarOn(D.at) ? (float)S.barHeight : 0;
    // O fundo da prévia fica acima do ícone mais ampliado, em qualquer ponto do Dock.
    const float bottom = (D.at.mon.bottom - D.at.mon.top - DockMargin() - DockPadY() - IconPx() * S.magnification / 100) / D.at.scale - 10;
    const float roomW = monW - 16, roomH = bottom - barH - 8;
    float k = 1, cardW, cardH;
    int cols, rows;
    for (;;) {
        cardW = kPeekW * k + 2 * kPeekPad;
        cardH = kPeekHead + kPeekH * k + kPeekPad;
        cols = std::clamp((int)((roomW - 2 * kPeekEdge + kPeekGap) / (cardW + kPeekGap)), 1, n);
        rows = (n + cols - 1) / cols;
        if (rows * (cardH + kPeekGap) - kPeekGap + 2 * kPeekEdge <= roomH || k <= .61f)
            break;
        k -= .1f;
    }
    int shown = n;
    if (rows * (cardH + kPeekGap) - kPeekGap + 2 * kPeekEdge > roomH) {
        rows = std::max(1, (int)((roomH - 2 * kPeekEdge - kPeekMore + kPeekGap) / (cardH + kPeekGap)));
        shown = std::min(n, cols * rows);
    }
    g_peek.key = key;
    g_peek.anchor = anchor;
    g_peek.more = n - shown;
    g_peek.w = cols * (cardW + kPeekGap) - kPeekGap + 2 * kPeekEdge;
    g_peek.h = rows * (cardH + kPeekGap) - kPeekGap + 2 * kPeekEdge + (g_peek.more ? kPeekMore : 0);
    const int pw = (int)ceilf(g_peek.w * D.at.scale), ph = (int)ceilf(g_peek.h * D.at.scale), edge = (int)(8 * D.at.scale);
    const int left = (int)D.at.mon.left + edge, top = (int)D.at.mon.top + (int)(barH * D.at.scale);
    const int x = std::clamp((int)D.at.mon.left + (int)anchor - pw / 2, left, std::max(left, (int)D.at.mon.right - pw - edge));
    const int y = std::max(top, (int)D.at.mon.top + (int)(bottom * D.at.scale) - ph);
    g_peek.rc = {x, y, x + pw, y + ph};
    HWND wnd = MakeWindow(L"MacUI.Preview", SafeProc<PeekProc>, kOverlayEx, WS_POPUP, g_peek.rc);
    DWORD round = 2 /*DWMWCP_ROUND*/;
    DwmSetWindowAttribute(wnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
    g_peek.win.Attach(wnd, false);  // abaixo do conteúdo da janela, onde vão as miniaturas
    g_peek.win.SetTint(T.menu);
    g_peek.win.SetGlass(0, 0, (float)pw, (float)ph, 0);
    for (int i = 0; i < shown; i++) {
        PeekCard c;
        c.window = wins[i];
        c.title = TitleOf(c.window);
        c.minimized = IsIconic(c.window);
        const float cx = kPeekEdge + (i % cols) * (cardW + kPeekGap), cy = kPeekEdge + (i / cols) * (cardH + kPeekGap);
        c.card = {cx, cy, cx + cardW, cy + cardH};
        const float bx = S.buttonsLeft ? cx + 9 : cx + cardW - 24;
        c.close = {bx, cy + kPeekHead / 2 - 7.5f, bx + 15, cy + kPeekHead / 2 + 7.5f};
        const Rect area{cx + kPeekPad, cy + kPeekHead, cx + kPeekPad + kPeekW * k, cy + kPeekHead + kPeekH * k};
        c.picture = area;
        SIZE src{};
        if (SUCCEEDED(DwmRegisterThumbnail(wnd, c.window, &c.thumb)) && SUCCEEDED(DwmQueryThumbnailSourceSize(c.thumb, &src)) &&
            src.cx > 0 && src.cy > 0 && !(c.minimized && src.cy < 60 * D.at.scale)) {  // minimizada, sem nada guardado
            const float aw = area.right - area.left, ah = area.bottom - area.top;
            const float z = std::min(aw / src.cx, ah / src.cy), tw = src.cx * z, th = src.cy * z;
            c.picture = {area.left + (aw - tw) / 2, area.top + (ah - th) / 2, area.left + (aw + tw) / 2, area.top + (ah + th) / 2};
            DWM_THUMBNAIL_PROPERTIES props{};
            props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
            props.rcDestination = {(LONG)lroundf(c.picture.left * D.at.scale), (LONG)lroundf(c.picture.top * D.at.scale),
                                   (LONG)lroundf(c.picture.right * D.at.scale), (LONG)lroundf(c.picture.bottom * D.at.scale)};
            props.opacity = 255;
            props.fVisible = TRUE;
            props.fSourceClientAreaOnly = FALSE;
            c.live = SUCCEEDED(DwmUpdateThumbnailProperties(c.thumb, &props));
        }
        if (!c.live && c.thumb) {
            DwmUnregisterThumbnail(c.thumb);
            c.thumb = nullptr;
        }
        g_peek.cards.push_back(std::move(c));
    }
    PeekPaint();
    SetWindowPos(wnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_peek.esc = SetWindowsHookExW(WH_KEYBOARD_LL, PeekKeyHook, g_inst, 0);
    D.tipFor = -1;
    DockLayout();  // o nome do ícone dá lugar à prévia
}

// O mouse andou sobre o Dock: espera ele parar sobre um app aberto.
static void PeekHover() {
    if (!S.previews || g_drag.item)
        return;
    KillTimer(g_ctl, TIMER_PEEK_CLOSE);
    if (D.hot < 0 || D.hot >= (int)D.items.size())
        return;  // entre dois ícones
    const DockItem& it = *D.items[D.hot];
    const std::wstring key = it.kind == Kind::App && !it.windows.empty() && !P.win.hwnd && !PanelsOpen() ? it.key : L"";
    if (PeekShowing()) {
        if (key == g_peek.key) {
            g_peek.wanted.clear();
            KillTimer(g_ctl, TIMER_PEEK);
            return;
        }
        if (key.empty())  // um ícone sem janelas mostra o nome dele
            return PeekClose();
    }
    if (key == g_peek.wanted)
        return;
    g_peek.wanted = key;
    if (key.empty())
        KillTimer(g_ctl, TIMER_PEEK);
    else
        SetTimer(g_ctl, TIMER_PEEK, PeekShowing() ? kPeekSwitch : kPeekWait, nullptr);
}

static void PeekTimer() {
    KillTimer(g_ctl, TIMER_PEEK);
    if (!D.inside || D.hot < 0 || D.hot >= (int)D.items.size() || D.items[D.hot]->key != g_peek.wanted || P.win.hwnd || PanelsOpen())
        return;
    const DockItem& it = *D.items[D.hot];
    PeekShow(it.key, it.x + it.w / 2);
}

// O mouse saiu do Dock: a prévia espera ele chegar nela.
static void PeekLeave() {
    g_peek.wanted.clear();
    KillTimer(g_ctl, TIMER_PEEK);
    if (PeekShowing())
        SetTimer(g_ctl, TIMER_PEEK_CLOSE, kPeekGrace, nullptr);
}

static void PeekCloseTimer() {
    KillTimer(g_ctl, TIMER_PEEK_CLOSE);
    POINT p;
    if (GetCursorPos(&p)) {
        HWND under = WindowFromPoint(p);
        if (under && (under == g_peek.win.hwnd || under == D.hit))
            return;
    }
    PeekClose();
}

// As janelas mudaram: a prévia acompanha.
static void PeekRefresh() {
    if (!PeekShowing())
        return;
    const std::vector<HWND> wins = AppWindows(g_peek.key);
    if (wins.empty())
        return PeekClose();
    bool rebuild = wins.size() != g_peek.cards.size() + g_peek.more, repaint = false;
    for (auto& k : g_peek.cards) {
        rebuild |= std::find(wins.begin(), wins.end(), k.window) == wins.end() || k.minimized != !!IsIconic(k.window);
        if (std::wstring t = TitleOf(k.window); t != k.title) {
            k.title = t;
            repaint = true;
        }
    }
    if (rebuild)
        PeekShow(std::wstring(g_peek.key), g_peek.anchor);
    else if (repaint)
        PeekPaint();
}

////////////////////////////////////////////////////////////////////////////////
// Soltar arquivos no Dock
//
// Num app, abre os arquivos nele. Na Lixeira, manda para a Lixeira, e só se for possível
// recuperar: o que o Windows apagaria de vez é recusado.

static std::vector<std::wstring> DroppedFiles(IDataObject* d) {
    std::vector<std::wstring> v;
    FORMATETC f{CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM s{};
    if (!d || FAILED(d->GetData(&f, &s)))
        return v;
    auto h = (HDROP)s.hGlobal;
    const UINT n = DragQueryFileW(h, 0xFFFFFFFF, nullptr, 0);
    for (UINT i = 0; i < n; i++) {
        std::wstring p(DragQueryFileW(h, i, nullptr, 0), 0);
        if (!p.empty() && DragQueryFileW(h, i, p.data(), (UINT)p.size() + 1))
            v.push_back(std::move(p));
    }
    ReleaseStgMedium(&s);
    return v;
}

// Só um disco fixo deste computador tem Lixeira com certeza: rede, pendrive e CD não têm, e
// o que já está na Lixeira seria apagado de vez.
static bool CanRecycle(const std::wstring& p) {
    if (p.size() < 4 || p[1] != L':' || p[2] != L'\\' || PathIsRootW(p.c_str()))
        return false;
    if (Lower(p).find(L"\\$recycle.bin") != std::wstring::npos)
        return false;
    const WCHAR root[] = {p[0], L':', L'\\', 0};
    return GetDriveTypeW(root) == DRIVE_FIXED;
}

// A pessoa pode ter mandado o Windows apagar direto, ou a Lixeira ser pequena demais.
struct BinLimit {
    bool nuke = false;
    ULONGLONG max = 0;  // bytes; 0: sem informação
};
static BinLimit BinOf(const std::wstring& path) {
    constexpr PCWSTR explorer = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\BitBucket",
                     policy = L"Software\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer";
    BinLimit b;
    b.nuke = RegDword(policy, L"NoRecycleFiles", 0) || RegDword(explorer, L"NukeOnDelete", 0);
    const WCHAR root[] = {path[0], L':', L'\\', 0};
    WCHAR volume[64]{};
    if (!GetVolumeNameForVolumeMountPointW(root, volume, 64))
        return b;
    std::wstring guid = volume;  // \\?\Volume{...}\ .
    const size_t from = guid.find(L'{'), to = guid.find(L'}');
    if (from == guid.npos || to == guid.npos)
        return b;
    const std::wstring key = std::wstring(explorer) + L"\\Volume\\" + guid.substr(from, to - from + 1);
    b.nuke |= RegDword(key.c_str(), L"NukeOnDelete", 0) != 0;
    b.max = (ULONGLONG)RegDword(key.c_str(), L"MaxCapacity", 0) << 20;
    return b;
}

// O tamanho de um arquivo ou de uma pasta inteira; para de contar ao passar de `limit`.
static ULONGLONG SizeUpTo(const std::wstring& path, ULONGLONG limit, int depth = 0) {
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a))
        return 0;
    ULONGLONG total = (ULONGLONG)a.nFileSizeHigh << 32 | a.nFileSizeLow;
    if (!(a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || (a.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) || depth > 64)
        return total;
    WIN32_FIND_DATAW f;
    HANDLE h = FindFirstFileW((path + L"\\*").c_str(), &f);
    if (h == INVALID_HANDLE_VALUE)
        return total;
    do {
        if (wcscmp(f.cFileName, L".") && wcscmp(f.cFileName, L".."))
            total += SizeUpTo(path + L"\\" + f.cFileName, limit, depth + 1);
    } while (total <= limit && FindNextFileW(h, &f));
    FindClose(h);
    return total;
}

// Cabe tudo na Lixeira? Na dúvida, não.
static bool FitsInBin(const std::vector<std::wstring>& files) {
    std::map<wchar_t, ULONGLONG> used;
    for (auto& p : files) {
        if (!CanRecycle(p))
            return false;
        const BinLimit b = BinOf(p);
        if (b.nuke)
            return false;
        if (b.max && (used[towupper(p[0])] += SizeUpTo(p, b.max)) > b.max)
            return false;
    }
    return !files.empty();
}

// A última palavra é do Windows: se ele for apagar de vez em vez de mandar para a Lixeira, a
// operação é recusada antes de começar.
struct OnlyRecycle : winrt::implements<OnlyRecycle, IFileOperationProgressSink> {
    int refused = 0;
    HRESULT __stdcall PreDeleteItem(DWORD flags, IShellItem*) noexcept override {
        if (flags & TSF_DELETE_RECYCLE_IF_POSSIBLE)
            return S_OK;
        refused++;
        return E_ABORT;
    }
    HRESULT __stdcall StartOperations() noexcept override { return S_OK; }
    HRESULT __stdcall FinishOperations(HRESULT) noexcept override { return S_OK; }
    HRESULT __stdcall PreRenameItem(DWORD, IShellItem*, LPCWSTR) noexcept override { return S_OK; }
    HRESULT __stdcall PostRenameItem(DWORD, IShellItem*, LPCWSTR, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall PreMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) noexcept override { return S_OK; }
    HRESULT __stdcall PostMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall PreCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) noexcept override { return S_OK; }
    HRESULT __stdcall PostCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall PostDeleteItem(DWORD, IShellItem*, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall PreNewItem(DWORD, IShellItem*, LPCWSTR) noexcept override { return S_OK; }
    HRESULT __stdcall PostNewItem(DWORD, IShellItem*, LPCWSTR, LPCWSTR, DWORD, HRESULT, IShellItem*) noexcept override { return S_OK; }
    HRESULT __stdcall UpdateProgress(UINT, UINT) noexcept override { return S_OK; }
    HRESULT __stdcall ResetTimer() noexcept override { return S_OK; }
    HRESULT __stdcall PauseTimer() noexcept override { return S_OK; }
    HRESULT __stdcall ResumeTimer() noexcept override { return S_OK; }
};

// Roda na thread de uma ação do shell. Falso: nada (ou nem tudo) foi para a Lixeira.
static bool Recycle(const std::vector<std::wstring>& files) {
    if (!FitsInBin(files))
        return false;
    com_ptr<IFileOperation> op;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(op.put()))))
        return false;
    // Sem FOF_NOCONFIRMATION: nenhuma pergunta de apagar de vez é respondida sozinha.
    op->SetOperationFlags(FOF_ALLOWUNDO | FOFX_RECYCLEONDELETE | FOFX_ADDUNDORECORD | FOF_WANTNUKEWARNING | FOFX_EARLYFAILURE);
    auto sink = winrt::make_self<OnlyRecycle>();
    for (auto& p : files) {
        com_ptr<IShellItem> item;
        if (FAILED(SHCreateItemFromParsingName(p.c_str(), nullptr, IID_PPV_ARGS(item.put()))) || FAILED(op->DeleteItem(item.get(), sink.get())))
            return false;  // tudo ou nada
    }
    const HRESULT hr = op->PerformOperations();
    BOOL aborted = FALSE;
    op->GetAnyOperationsAborted(&aborted);
    // Interrompido pela própria pessoa não precisa de aviso.
    return !sink->refused && (SUCCEEDED(hr) || aborted);
}

static bool IsFolder(const std::wstring& p) {
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

// O programa que recebe os arquivos. Interpretadores ficam de fora: soltar um roteiro neles
// o executaria.
static std::wstring ProgramFor(const App& a) {
    std::wstring p = !a.target.empty() ? a.target : a.parse, low = Lower(p);
    if (!low.ends_with(L".exe") || !PathFileExistsW(p.c_str()) && IconFile(p).empty())
        return L"";
    const std::wstring name = Lower(PathFindFileNameW(p.c_str()));
    for (PCWSTR x : {L"cmd.exe", L"powershell.exe", L"pwsh.exe", L"wscript.exe", L"cscript.exe", L"mshta.exe", L"rundll32.exe", L"regsvr32.exe",
                     L"msiexec.exe", L"conhost.exe", L"wsl.exe", L"bash.exe", L"explorer.exe", L"python.exe", L"pythonw.exe", L"py.exe",
                     L"node.exe", L"java.exe", L"javaw.exe"})
        if (name == x)
            return L"";
    std::wstring native = IconFile(p);
    return native.empty() ? p : native;
}

static std::wstring Quoted(const std::wstring& p) { return L"\"" + p + (p.ends_with(L"\\") ? L"\\" : L"") + L"\""; }

// Um app da Loja só abre os tipos que declarou.
static bool PackagedHandles(const std::wstring& aumid, const std::wstring& ext) {
    com_ptr<IEnumAssocHandlers> all;
    if (FAILED(SHAssocEnumHandlers(ext.c_str(), ASSOC_FILTER_NONE, all.put())))
        return false;
    com_ptr<IAssocHandler> h;
    ULONG got = 0;
    while (all->Next(1, h.put(), &got) == S_OK) {
        if (auto id = h.try_as<IObjectWithAppUserModelID>()) {
            PWSTR s = nullptr;
            bool same = SUCCEEDED(id->GetAppID(&s)) && s && !_wcsicmp(s, aumid.c_str());
            CoTaskMemFree(s);
            if (same)
                return true;
        }
        h = nullptr;
    }
    return false;
}

static void ActivateFiles(const std::wstring& aumid, const std::vector<std::wstring>& files) {
    ShellJob([aumid, files] {
        std::vector<PIDLIST_ABSOLUTE> ids;
        for (auto& f : files)
            if (PIDLIST_ABSOLUTE id = nullptr; SUCCEEDED(SHParseDisplayName(f.c_str(), nullptr, &id, 0, nullptr)))
                ids.push_back(id);
        com_ptr<IShellItemArray> items;
        com_ptr<IApplicationActivationManager> mgr;
        if (!ids.empty() && SUCCEEDED(SHCreateShellItemArrayFromIDLists((UINT)ids.size(), (PCIDLIST_ABSOLUTE_ARRAY)ids.data(), items.put())) &&
            SUCCEEDED(CoCreateInstance(CLSID_ApplicationActivationManager, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(mgr.put())))) {
            CoAllowSetForegroundWindow(mgr.get(), nullptr);
            DWORD pid = 0;
            if (HRESULT hr = mgr->ActivateForFile(aumid.c_str(), items.get(), L"open", &pid); FAILED(hr))
                Wh_Log(L"ActivateForFile: %08X", (int)hr);
        }
        for (auto id : ids)
            CoTaskMemFree(id);
    });
}

static bool IsPackaged(const App& a) { return a.aumid.find(L'!') != std::wstring::npos && a.target.empty(); }

// Dá para abrir estes arquivos neste app?
static bool CanOpenWith(const App& a, const std::vector<std::wstring>& files) {
    if (files.empty() || files.size() > 32)
        return false;
    size_t folders = 0, chars = 0;
    for (auto& f : files) {
        folders += IsFolder(f);
        chars += f.size() + 3;
    }
    if (a.key == L"microsoft.windows.explorer")  // pastas, ou um arquivo para mostrar onde está
        return files.size() == 1 || (folders == files.size() && folders <= 5);
    if (IsPackaged(a)) {
        std::set<std::wstring> types;
        for (auto& f : files) {
            const std::wstring ext = Lower(PathFindExtensionW(f.c_str()));
            if (ext.empty() || IsFolder(f))
                return false;
            types.insert(ext);
        }
        return std::all_of(types.begin(), types.end(), [&](const std::wstring& t) { return AppHandles(a.aumid, t); });
    }
    return chars < 30000 && !ProgramFor(a).empty();
}

static void OpenDropped(const App& a, const std::vector<std::wstring>& files) {
    CountUse(a.key);
    if (a.key == L"microsoft.windows.explorer") {
        for (auto& f : files)
            if (IsFolder(f))
                Open(f);
            else
                Open(L"explorer.exe", (L"/select," + Quoted(f)).c_str());
        return;
    }
    if (IsPackaged(a))
        return AppActivate(a.aumid, files);
    std::wstring args;
    for (auto& f : files)
        args += (args.empty() ? L"" : L" ") + Quoted(f);
    Open(ProgramFor(a), args.c_str());
}

// O que soltar aqui faria. `effect` fica DROPEFFECT_NONE quando nada.
enum class DropDo { None, Open, Trash };
struct DropPlan {
    DropDo what = DropDo::None;
    DWORD effect = DROPEFFECT_NONE;
    std::wstring hint;
};

// A Lixeira de cada disco destes arquivos guarda o que recebe? (O tamanho é contado depois,
// fora da interface.)
static bool BinKeeps(const std::vector<std::wstring>& files) {
    std::set<wchar_t> seen;
    return std::all_of(files.begin(), files.end(), [&](const std::wstring& f) {
        return CanRecycle(f) && (!seen.insert((wchar_t)towupper(f[0])).second || !BinOf(f).nuke);
    });
}

static DropPlan PlanDrop(const DockItem* it, DWORD allowed) {
    DropPlan p;
    if (!it || g_drop.files.empty())
        return p;
    if (it->kind == Kind::Trash) {
        // A origem precisa permitir mover: senão o arquivo não é da pessoa para tirar de lá.
        if (!g_drop.recyclable)
            g_drop.recyclable = BinKeeps(g_drop.files);
        if (!(allowed & DROPEFFECT_MOVE) || !*g_drop.recyclable) {
            p.hint = Tr(L"Não dá para mandar isto para a Lixeira", L"This cannot go to the Recycle Bin");
            return p;
        }
        return {DropDo::Trash, DROPEFFECT_MOVE, Tr(L"Mover para a Lixeira", L"Move to Recycle Bin")};
    }
    if (it->kind != Kind::App || !it->app)
        return p;
    const DWORD effect = allowed & DROPEFFECT_LINK ? DROPEFFECT_LINK : allowed & DROPEFFECT_COPY ? DROPEFFECT_COPY : DROPEFFECT_NONE;
    auto c = g_drop.can.find(it->key);
    if (c == g_drop.can.end())
        c = g_drop.can.emplace(it->key, CanOpenWith(*it->app, g_drop.files)).first;
    if (!effect || !c->second) {
        p.hint = it->app->name + Tr(L" não abre isto", L" cannot open this");
        return p;
    }
    return {DropDo::Open, effect, Tr(L"Abrir com ", L"Open with ") + it->app->name};
}

// Acompanha o arraste: amplia o ícone sob o mouse e diz o que soltar faria.
static DropPlan DropOver(POINTL pt, DWORD allowed) {
    D.mouseX = (float)(pt.x - D.at.mon.left);
    DockLayout();
    ItemPtr it = D.hot >= 0 && D.hot < (int)D.items.size() ? D.items[D.hot] : nullptr;
    DropPlan p = PlanDrop(it.get(), allowed);
    g_drop.hint = p.hint;
    PaintTip();
    return p;
}

static void DropEnter(std::vector<std::wstring> files) {
    DockDragCancel();
    PeekClose();
    g_drop = {};
    g_drop.files = std::move(files);
    D.inside = true;
    UpdateDockVisibility();
}

static void DropLeave() {
    g_drop = {};
    D.inside = false;
    D.tipFor = -1;
    UpdateDockVisibility();
    DockLayout();
}

// Devolve o efeito que o programa de origem deve ver.
static DWORD DropHere(POINTL pt, DWORD allowed) {
    DropPlan p = DropOver(pt, allowed);
    ItemPtr it = D.hot >= 0 && D.hot < (int)D.items.size() ? D.items[D.hot] : nullptr;
    const std::vector<std::wstring> files = g_drop.files;
    DropLeave();
    if (p.what == DropDo::Open) {
        Bounce(*it);
        OpenDropped(*it->app, files);
        return p.effect;
    }
    if (p.what == DropDo::Trash)
        FilesToBin(files);
    // Na Lixeira, quem tira o arquivo somos nós: a origem não apaga nada.
    return DROPEFFECT_NONE;
}

struct DockDropTarget : winrt::implements<DockDropTarget, IDropTarget> {
    com_ptr<IDropTargetHelper> image;  // a miniatura que o Windows desenha junto do mouse
    DockDropTarget() { CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(image.put())); }

    HRESULT __stdcall DragEnter(IDataObject* d, DWORD, POINTL pt, DWORD* effect) noexcept override {
        try {
            const DWORD allowed = *effect;
            *effect = DROPEFFECT_NONE;
            if (auto files = DroppedFiles(d); !files.empty()) {  // texto ou imagem soltos não são conosco
                DropEnter(std::move(files));
                *effect = DropOver(pt, allowed).effect;
            }
            if (image) {
                POINT p{pt.x, pt.y};
                image->DragEnter(D.hit, d, &p, *effect);
            }
        } catch (...) {
            *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
    HRESULT __stdcall DragOver(DWORD, POINTL pt, DWORD* effect) noexcept override {
        try {
            *effect = g_drop.files.empty() ? DROPEFFECT_NONE : DropOver(pt, *effect).effect;
            if (image) {
                POINT p{pt.x, pt.y};
                image->DragOver(&p, *effect);
            }
        } catch (...) {
            *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
    HRESULT __stdcall DragLeave() noexcept override {
        try {
            if (image)
                image->DragLeave();
            if (!g_drop.files.empty())
                DropLeave();
        } catch (...) {
        }
        return S_OK;
    }
    HRESULT __stdcall Drop(IDataObject* d, DWORD, POINTL pt, DWORD* effect) noexcept override {
        try {
            if (image) {
                POINT p{pt.x, pt.y};
                image->Drop(d, &p, *effect);
            }
            g_at = D.at;  // um aviso sobre o que foi solto abre na tela do Dock
            *effect = g_drop.files.empty() ? DROPEFFECT_NONE : DropHere(pt, *effect);
        } catch (...) {
            *effect = DROPEFFECT_NONE;
        }
        return S_OK;
    }
};

static LRESULT DockProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    // O ponto da mensagem, na tela.
    auto at = [&] {
        POINT p{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
        ClientToScreen(h, &p);
        return p;
    };
    // Encontra o item sob o cursor. Os cliques também passam por aqui, porque o Windows
    // pode avisar que o mouse saiu (quando uma janela abre ou se minimiza) sem ele se mover.
    auto locate = [&](POINT p) {
        TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
        TrackMouseEvent(&t);
        D.mouseX = (float)(p.x - D.at.mon.left);
        if (!D.inside) {
            D.inside = true;
            UpdateDockVisibility();
        }
        DockLayout();
    };
    if (m == WM_LBUTTONDOWN || m == WM_LBUTTONUP || m == WM_RBUTTONUP || m == WM_MBUTTONUP)
        g_at = D.at;  // o que o Dock abrir aparece na tela dele
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            const POINT p = at();
            if (g_drag.item && !(w & MK_LBUTTON))  // a soltura se perdeu
                DockDragCancel();
            if (!g_drag.on)
                locate(p);
            if (g_drag.item)
                DockDragMove(p);
            else
                PeekHover();
            return 0;
        }
        case WM_MOUSELEAVE: {
            if (g_drag.on)
                return 0;
            // Uma janela que abre pode causar um aviso falso: o mouse continua sobre o Dock.
            POINT p;
            if (GetCursorPos(&p) && WindowFromPoint(p) == h) {
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                return 0;
            }
            D.inside = false;
            PeekLeave();
            UpdateDockVisibility();
            DockLayout();
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {  // dois cliques seguidos: minimizar e restaurar
            const POINT p = at();
            DockDragCancel();
            locate(p);
            KillTimer(g_ctl, TIMER_PEEK);
            g_peek.wanted.clear();
            if (D.hot >= 0) {
                g_drag.item = D.items[D.hot];
                g_drag.from = p;
                SetCapture(h);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_drag.on) {
                DockDragMove(at());
                DockDropItem();
                return 0;
            }
            const POINT p = at();
            const ItemPtr pressed = g_drag.item;
            const bool here = PtInRect(&D.hitRect, p);
            DockDragEnd(false);
            if (pressed && here && D.hot >= 0 && D.items[D.hot] == pressed)
                DockClick(pressed);
            return 0;
        }
        case WM_CAPTURECHANGED:
            if ((HWND)l != h)
                DockDragCancel();
            return 0;
        case WM_RBUTTONDOWN:
            DockDragCancel();
            return 0;
        case WM_RBUTTONUP:
            if (D.hot >= 0 && !g_drag.item)
                DockMenu(D.items[D.hot]);
            return 0;
        case WM_MBUTTONUP:
            if (D.hot >= 0 && D.items[D.hot]->app) {
                CountUse(D.items[D.hot]->app->key);
                Open(D.items[D.hot]->app->parse);
            }
            return 0;
        case WM_APP_APPBAR:
            return 0;
        case WM_DPICHANGED:
            DpiChanged(D.at, w);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

// As partes do Dock cuja cor depende do modo claro ou escuro.
static void PaintDockFrame() {
    float rad = IconPx() * .46f;
    int bw = (int)(rad * 2 + 8), bh = (int)DockHeight(), dp = (int)ceilf(5 * D.at.scale);
    D.borderSurf.Draw(bw, bh, 1, [&](Canvas& cv) {
        float o = D.at.scale * .5f;
        const D2D1_ROUNDED_RECT edge{{o, o, bw - o, bh - o}, rad - o, rad - o};
        if (g_hc.on)
            return cv.dc->DrawRoundedRectangle(edge, cv.Brush(T.edge).get(), D.at.scale);
        auto g = cv.Gradient({0, 0}, {0, (float)bh}, {{0, C(0xFFFFFF, T.dark ? .35f : .65f)}, {.5f, C(0xFFFFFF, .2f)}, {1, C(0xFFFFFF, .35f)}});
        cv.dc->DrawRoundedRectangle(edge, g.get(), D.at.scale);
    });
    D.dotSurf.Draw(dp, dp, 1, [&](Canvas& cv) { cv.Dot(dp / 2.f, dp / 2.f, 2.1f * D.at.scale, Ink(T.dark ? C(0xFFFFFF, .85f) : C(0x0B1B33, .75f))); });
    float m = 40 * D.at.scale, H = DockHeight();
    D.shadowSurf.Draw((int)(bw + m * 2), (int)(H + m * 2), 1, [&](Canvas& cv) {
        for (int i = 14; i >= 0 && !g_hc.on; i--) {
            float e = i * 2.f * D.at.scale;
            cv.Fill({m - e, m - e + 6 * D.at.scale, m + bw + e, m + H + e + 4 * D.at.scale}, rad + e, C(0x04142E, .011f));
        }
    });
}

// Onde a borda e a sombra podem ser esticadas depende do tamanho dos cantos.
static void SetDockInsets() {
    float rad = IconPx() * .46f, m = 40 * D.at.scale;
    auto set = [](const wuc::SpriteVisual& v, float side, float top) {
        if (auto n = v.Brush().try_as<wuc::CompositionNineGridBrush>()) {
            n.LeftInset(side + 2);
            n.RightInset(side + 2);
            n.TopInset(top);
            n.BottomInset(top);
        }
    };
    set(D.border, rad, rad);
    set(D.shadow, m + rad, m + rad);
}

// Com muitos apps, os ícones diminuem até o Dock caber, sobrando lugar para a ampliação.
static float DockFit() {
    float icons = 0, seps = 0;
    for (auto& i : D.items)
        (i->kind == Kind::Sep ? seps : icons)++;
    float full = S.iconSize * D.at.scale, n = icons + seps;
    float units = icons + .35f * std::max(n - 1, 0.f) + .6f + (S.magnification / 100.f - 1) * 2.2f;
    float room = D.W - 2 * DockMargin() - seps * 2 * D.at.scale;
    return full > 0 && units > 0 ? std::clamp(room / (units * full), std::min(1.f, 16 * D.at.scale / full), 1.f) : 1.f;
}

// Com mais de um monitor, o Dock vai para a tela em cuja borda de baixo o mouse parar. As
// outras telas têm uma beirada sensível, da largura dele.
struct DockEdge {
    HWND hwnd;
    Screen at;
    RECT rc;
};
std::vector<DockEdge> g_edges;
std::wstring g_dockScreen;  // a tela escolhida com o mouse; vazio: a principal
HWND g_edge;                // a beirada com o mouse, à espera
constexpr UINT kEdgeMs = 250;

static void DestroyDock();
static void CreateDock(bool called = false);

// A tela escolhida continua valendo se for desligada e voltar.
static Screen DockScreen() {
    if (S.dockFollows)
        for (auto& s : g_screens)
            if (s.name == g_dockScreen)
                return s;
    return g_screens[0];
}

static void PlaceEdges() {
    for (auto& e : g_edges) {
        const float dip = std::max(D.width / D.at.scale, 200.f);
        const int w = std::min((int)(dip * e.at.scale), (int)(e.at.mon.right - e.at.mon.left));
        const int h = (int)ceilf(2 * e.at.scale), x = (e.at.mon.left + e.at.mon.right - w) / 2;
        const RECT r{x, e.at.mon.bottom - h, x + w, e.at.mon.bottom};
        if (!EqualRect(&r, &e.rc)) {
            e.rc = r;
            SetWindowPos(e.hwnd, nullptr, r.left, r.top, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
}

// Sobre um app em tela cheia não há beirada.
static void ShowEdges() {
    for (auto& e : g_edges)
        ShowWindow(e.hwnd, Covered(e.at) ? SW_HIDE : SW_SHOWNOACTIVATE);
}

static LRESULT EdgeProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            if (g_edge != h) {
                g_edge = h;
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                SetTimer(g_ctl, TIMER_EDGE, kEdgeMs, nullptr);
            }
            return 0;
        case WM_MOUSELEAVE:
            if (g_edge == h) {
                g_edge = nullptr;
                KillTimer(g_ctl, TIMER_EDGE);
            }
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void MoveDock(const Screen& s) {
    g_dockScreen = s.name;
    DestroyDock();
    CreateDock(true);
    CheckTrash(true);
}

// O mouse ficou parado na beirada de outra tela.
static void EdgeTimer() {
    KillTimer(g_ctl, TIMER_EDGE);
    const HWND waiting = g_edge;
    g_edge = nullptr;
    // Com um botão apertado, a pessoa está arrastando ou redimensionando outra coisa.
    if (g_drag.on || P.win.hwnd || GetAsyncKeyState(VK_LBUTTON) < 0 || GetAsyncKeyState(VK_RBUTTON) < 0)
        return;
    POINT p{};
    for (auto& e : g_edges)
        if (e.hwnd == waiting && GetCursorPos(&p) && PtInRect(&e.rc, p)) {
            const Screen s = e.at;
            return MoveDock(s);
        }
}

// `called`: o mouse está esperando nesta tela, e o Dock sobe até ele.
static void CreateDock(bool called) {
    D.at = DockScreen();
    D.W = D.at.mon.right - D.at.mon.left;
    D.fit = 1;
    D.H = (int)(DockHeight() + IconPx() * (S.magnification / 100.f - 1) + DockMargin() + 90 * D.at.scale);
    RECT r{D.at.mon.left, D.at.mon.bottom - D.H, D.at.mon.right, D.at.mon.bottom};
    HWND vis = MakeWindow(L"MacUI.Dock", SafeProc<PlainProc>, kOverlayEx | WS_EX_LAYERED | WS_EX_TRANSPARENT, WS_POPUP, r);
    D.win.Attach(vis);
    D.win.SetTint(T.dock);
    auto& c = G->comp;
    // Reorganiza a árvore: tudo o que desliza junto fica em `body`.
    D.body = c.CreateContainerVisual();
    D.win.root.Children().RemoveAll();
    D.win.root.Children().InsertAtTop(D.body);
    D.shadow = c.CreateSpriteVisual();
    D.border = c.CreateSpriteVisual();
    D.tip = c.CreateSpriteVisual();
    D.body.Children().InsertAtTop(D.shadow);
    D.body.Children().InsertAtTop(D.win.glass);
    D.body.Children().InsertAtTop(D.border);
    D.body.Children().InsertAtTop(D.tip);

    // Borda e sombra são imagens em nove partes, que se esticam com o Dock.
    auto stretched = [&](const Surface& s) {
        auto b = c.CreateSurfaceBrush(s.s);
        b.Stretch(wuc::CompositionStretch::Fill);  // exigido pelo NineGridBrush
        return b;
    };
    PaintDockFrame();
    auto nine = c.CreateNineGridBrush();
    nine.Source(stretched(D.borderSurf));
    D.border.Brush(nine);
    auto ns = c.CreateNineGridBrush();
    ns.Source(stretched(D.shadowSurf));
    D.shadow.Brush(ns);
    SetDockInsets();

    // Alfa 1: invisível, mas ainda recebe o mouse.
    D.hit = MakeWindow(L"MacUI.DockInput", SafeProc<DockProc>, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, WS_POPUP, {0, 0, 1, 1});
    SetLayeredWindowAttributes(D.hit, 0, 1, LWA_ALPHA);
    if (S.dockMode == L"always") {
        APPBARDATA d{sizeof d};
        d.hWnd = D.hit;
        d.uCallbackMessage = WM_APP_APPBAR;
        D.appbar = SHAppBarMessage(ABM_NEW, &d);
        SetDockSpace();
    }
    if (S.dockFollows)
        for (auto& s : g_screens)
            if (!SameScreen(s, D.at)) {
                // Alfa 1: invisível, mas ainda recebe o mouse.
                HWND e = MakeWindow(L"MacUI.DockEdge", SafeProc<EdgeProc>, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, WS_POPUP, {0, 0, 1, 1});
                SetLayeredWindowAttributes(e, 0, 1, LWA_ALPHA);
                g_edges.push_back({e, s, {}});
            }
    RefreshDock();
    ShowWindow(vis, SW_SHOWNOACTIVATE);
    ShowWindow(D.hit, SW_SHOWNOACTIVATE);
    if (called) {
        POINT p{};
        GetCursorPos(&p);
        D.mouseX = (float)(p.x - D.at.mon.left);
        D.inside = true;
        D.slide = D.slideTo = 1;
        D.body.Offset({0, SlideDistance(), 0});
    }
    UpdateDockVisibility();
    if (called) {
        TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, D.hit, 0};
        TrackMouseEvent(&t);
    }
    // O registro guarda a referência; revogar a devolve.
    if (HRESULT hr = RegisterDragDrop(D.hit, winrt::make<DockDropTarget>().get()); FAILED(hr))
        Wh_Log(L"RegisterDragDrop: %08X", (int)hr);
}

static void DestroyDock() {
    DockDragEnd(false);
    PeekDrop();
    if (g_ctl)
        for (UINT id : {TIMER_PEEK, TIMER_PEEK_CLOSE, TIMER_PEEK_ASK, TIMER_BADGE})
            KillTimer(g_ctl, id);
    g_peek.wanted.clear();
    g_closing.clear();
    g_drop = {};
    if (D.hit)
        RevokeDragDrop(D.hit);
    WatchTrash({});
    if (D.appbar) {
        APPBARDATA d{sizeof d};
        d.hWnd = D.hit;
        SHAppBarMessage(ABM_REMOVE, &d);
    }
    HWND hit = D.hit;
    StopFrames();
    KillTimer(g_ctl, TIMER_SLIDE);
    KillTimer(g_ctl, TIMER_EDGE);
    g_edge = nullptr;
    for (auto& e : g_edges)
        DestroyWindow(e.hwnd);
    g_edges.clear();
    D.items.clear();
    D.win.Destroy();
    const Screen at = D.at;
    D = Dock();
    D.at = at;
    if (hit)
        DestroyWindow(hit);
}

////////////////////////////////////////////////////////////////////////////////
// Widgets

struct Forecast {  // um dia da previsão
    SYSTEMTIME date{};
    int code = 0;
    double max = 0, min = 0;  // °C
};
struct Weather {
    bool ok = false, day = true;
    double temp = 0;  // °C
    int code = 0;
    std::wstring city;
    std::vector<Forecast> days;
};
std::mutex g_weatherLock;
Weather g_weather;
HANDLE g_weatherStop;

GlassWin W1, W2;  // clima e calendário
constexpr float kWidget = 138;

static std::string HttpGet(const std::wstring& url) {
    std::string r;
    if (auto* c = Wh_GetUrlContent(url.c_str(), nullptr)) {
        if (c->statusCode == 200 && c->data)
            r.assign(c->data, c->length);
        Wh_FreeUrlContent(c);
    }
    return r;
}

static std::wstring UrlEncode(const std::wstring& s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string u((size_t)n, 0);
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), u.data(), n, nullptr, nullptr);
    std::wstring r;
    for (unsigned char c : u) {
        if (isalnum(c)) {
            r += (WCHAR)c;
        } else {
            WCHAR b[4];
            swprintf_s(b, L"%%%02X", c);
            r += b;
        }
    }
    return r;
}

namespace wdj = winrt::Windows::Data::Json;

static wdj::JsonObject GetJson(const std::wstring& url) {
    std::string body = HttpGet(url);
    wdj::JsonObject o{nullptr};
    if (!body.empty() && !wdj::JsonObject::TryParse(winrt::to_hstring(body), o))
        return nullptr;
    return o;
}

struct Place {
    bool ok = false;
    double lat = 0, lon = 0;
    std::wstring name;
};

static std::wstring Coordinate(double v) {
    WCHAR b[32];
    swprintf_s(b, L"%.3f", v);
    return b;
}

// Só usa a localização do Windows se ela já estiver liberada, para um widget
// não provocar um pedido de permissão.
static bool LocationAllowed() {
    constexpr PCWSTR key = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\location";
    auto allows = [](HKEY root, const std::wstring& path) {
        WCHAR v[16]{};
        DWORD cb = sizeof v;
        return !RegGetValueW(root, path.c_str(), L"Value", RRF_RT_REG_SZ, nullptr, v, &cb) && !wcscmp(v, L"Allow");
    };
    return allows(HKEY_LOCAL_MACHINE, key) && allows(HKEY_CURRENT_USER, key) && allows(HKEY_CURRENT_USER, key + std::wstring(L"\\NonPackaged"));
}

static bool WindowsLocation(double& lat, double& lon) {
    if (!LocationAllowed())
        return false;
    try {
        winrt::Windows::Devices::Geolocation::Geolocator locator;
        auto op = locator.GetGeopositionAsync();
        if (op.wait_for(std::chrono::seconds(15)) != winrt::Windows::Foundation::AsyncStatus::Completed) {
            op.Cancel();
            return false;
        }
        auto p = op.GetResults().Coordinate().Point().Position();
        lat = p.Latitude;
        lon = p.Longitude;
        return true;
    } catch (...) {
        return false;
    }
}

// Onde o computador está: pelas coordenadas do Windows ou, sem elas, pelo
// endereço de internet. O mesmo serviço dá o nome do lugar.
static Place Locate() {
    Place r;
    std::wstring url = L"https://api.bigdatacloud.net/data/reverse-geocode-client?localityLanguage=";
    url += Tr(L"pt", L"en");
    bool gps = WindowsLocation(r.lat, r.lon);
    if (gps)
        url += L"&latitude=" + Coordinate(r.lat) + L"&longitude=" + Coordinate(r.lon);
    if (auto o = GetJson(url)) {
        r.name = o.GetNamedString(L"locality", L"");
        if (r.name.empty())
            r.name = o.GetNamedString(L"city", L"");
        if (!gps) {
            r.lat = o.GetNamedNumber(L"latitude", 1000);
            r.lon = o.GetNamedNumber(L"longitude", 1000);
        }
    }
    r.ok = gps || (!r.name.empty() && fabs(r.lat) <= 90 && fabs(r.lon) <= 180);
    return r;
}

static Place FindCity(const std::wstring& city, bool& unknown) {
    Place r;
    if (auto o = GetJson(L"https://geocoding-api.open-meteo.com/v1/search?count=1&format=json&language=" + std::wstring(Tr(L"pt", L"en")) + L"&name=" + UrlEncode(city))) {
        auto list = o.GetNamedArray(L"results", nullptr);
        if (list && list.Size()) {
            auto first = list.GetObjectAt(0);
            r = {true, first.GetNamedNumber(L"latitude", 0), first.GetNamedNumber(L"longitude", 0), std::wstring(first.GetNamedString(L"name", winrt::hstring(city)))};
        } else {
            unknown = true;  // o serviço respondeu, mas não conhece a cidade
        }
    }
    return r;
}

// Mantém o COM vivo depois que uma thread sai: o C++/WinRT guarda as fábricas que usou, e
// elas não podem ser descarregadas por baixo dele.
static void KeepMta() {
    static void* mta;
    if (!mta)  // pelo endereço: a biblioteca de 32 bits do compilador não a declara
        if (auto keep = (HRESULT(WINAPI*)(void**))GetProcAddress(GetModuleHandleW(L"combase.dll"), "CoIncrementMTAUsage"))
            keep(&mta);
}

// Fahrenheit nos países que o usam, pelo país escolhido nas opções de região do Windows.
static bool Fahrenheit() {
    WCHAR country[8]{};
    if (!GetUserDefaultGeoName(country, 8))
        return false;
    for (PCWSTR c : {L"US", L"PR", L"GU", L"VI", L"AS", L"MP", L"UM", L"BS", L"BZ", L"KY", L"LR", L"PW", L"FM", L"MH"})
        if (!wcscmp(country, c))
            return true;
    return false;
}

static std::wstring Degrees(double celsius) {
    return std::to_wstring(lround(Fahrenheit() ? celsius * 9 / 5 + 32 : celsius)) + L"°";
}

// O relógio do lugar é o mesmo do computador? Os horários do sol só servem nesse caso: com
// uma cidade de outro fuso nas opções, o modo escuro continua às 6h e 18h.
static bool SameClock(double offsetSeconds) {
    TIME_ZONE_INFORMATION z{};
    DWORD kind = GetTimeZoneInformation(&z);
    LONG bias = z.Bias + (kind == TIME_ZONE_ID_DAYLIGHT ? z.DaylightBias : kind == TIME_ZONE_ID_STANDARD ? z.StandardBias : 0);
    return kind != TIME_ZONE_ID_INVALID && offsetSeconds == -60.0 * bias;
}

// "2026-12-24" ou "2026-12-24T05:10"; `minutes` fica com a hora, se houver.
static bool ParseWhen(std::wstring_view text, SYSTEMTIME& date, int* minutes) {
    int y = 0, m = 0, d = 0, h = 0, min = 0;
    int n = swscanf(std::wstring(text).c_str(), L"%4d-%2d-%2dT%2d:%2d", &y, &m, &d, &h, &min);
    if (n < (minutes ? 5 : 3) || h < 0 || h > 23 || min < 0 || min > 59)
        return false;
    SYSTEMTIME t{(WORD)y, (WORD)m, 0, (WORD)d, 12};
    FILETIME f;
    if (!SystemTimeToFileTime(&t, &f) || !FileTimeToSystemTime(&f, &date))  // calcula o dia da semana
        return false;
    if (minutes)
        *minutes = h * 60 + min;
    return true;
}

// Os próximos dias e, em `sun`, o nascer e o pôr do sol de cada um, como em SunToday. Um dia
// incompleto é pulado.
static void ReadDays(const wdj::JsonObject& answer, std::vector<Forecast>& days, std::wstring& sun) {
    auto daily = answer.GetNamedObject(L"daily", nullptr);
    if (!daily)
        return;
    auto list = [&](PCWSTR name) { return daily.GetNamedArray(name, nullptr); };
    auto time = list(L"time"), code = list(L"weather_code"), max = list(L"temperature_2m_max"), min = list(L"temperature_2m_min"),
         rise = list(L"sunrise"), set = list(L"sunset");
    const bool here = SameClock(answer.GetNamedNumber(L"utc_offset_seconds", 1e9));
    for (uint32_t i = 0; time && i < time.Size() && i < 10; i++) {
        Forecast d;
        try {
            if (!ParseWhen(time.GetStringAt(i), d.date, nullptr))
                continue;
            d.code = (int)code.GetNumberAt(i);
            d.max = max.GetNumberAt(i);
            d.min = min.GetNumberAt(i);
        } catch (...) {
            continue;
        }
        days.push_back(d);
        try {
            SYSTEMTIME from{}, to{};
            int a = 0, b = 0;
            if (here && ParseWhen(rise.GetStringAt(i), from, &a) && ParseWhen(set.GetStringAt(i), to, &b) && DayKey(from) == DayKey(d.date)) {
                if (DayKey(to) > DayKey(d.date))  // o sol se põe depois da meia-noite
                    b += 1440;
                sun += std::to_wstring(DayKey(d.date)) + L" " + std::to_wstring(a) + L" " + std::to_wstring(b) + L";";
            }
        } catch (...) {
        }
    }
}

// O tempo agora e nos próximos dias, em um só pedido.
static bool ReadForecast(const Place& place, Weather& w, std::wstring& sun) {
    auto o = GetJson(L"https://api.open-meteo.com/v1/forecast?latitude=" + Coordinate(place.lat) + L"&longitude=" + Coordinate(place.lon) +
                     L"&current=temperature_2m,weather_code,is_day&daily=weather_code,temperature_2m_max,temperature_2m_min,sunrise,sunset"
                     L"&timezone=auto&forecast_days=7");
    auto cur = o ? o.GetNamedObject(L"current", nullptr) : nullptr;
    if (!cur || !cur.HasKey(L"temperature_2m"))
        return false;
    w = {true, cur.GetNamedNumber(L"is_day", 1) != 0, cur.GetNamedNumber(L"temperature_2m"), (int)cur.GetNamedNumber(L"weather_code", 0),
         place.name};
    try {
        ReadDays(o, w.days, sun);
    } catch (...) {  // o tempo de agora continua valendo
        Wh_Log(L"Clima: previsão inesperada");
    }
    return true;
}

// `city` vazia acompanha a localização do computador.
static void WeatherThread(std::wstring city, HWND notify, HANDLE stop) {
    KeepMta();
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Place place;
    for (;;) {
        bool ok = false, unknown = false;
        try {
            if (city.empty()) {
                Place now = Locate();  // a cada atualização, pois o computador muda de lugar
                if (now.ok)
                    place = now;
            } else if (!place.ok) {
                place = FindCity(city, unknown);
            }
            if (place.ok) {
                Weather now;
                std::wstring sun;
                // Um pedido já cancelado não pode sobrescrever o da cidade nova.
                if (ReadForecast(place, now, sun) && WaitForSingleObject(stop, 0) == WAIT_TIMEOUT) {
                    // Para o modo por horário já começar certo na próxima vez.
                    Wh_SetStringValue(L"sunTimes", (sun + L"=" + city).c_str());
                    std::lock_guard l(g_weatherLock);
                    g_weather = std::move(now);
                    ok = true;
                }
            }
        } catch (...) {
            Wh_Log(L"Clima: resposta inesperada");
        }
        if (ok)
            PostMessageW(notify, WM_APP_WEATHER, 0, 0);
        // Pelo relógio, para atualizar logo depois de o computador acordar.
        ULONGLONG next = GetTickCount64() + (ok || unknown ? 30 * 60000 : 60000);
        DWORD wait = WAIT_TIMEOUT;
        while (wait == WAIT_TIMEOUT && GetTickCount64() < next)
            wait = WaitForSingleObject(stop, 60000);
        if (wait != WAIT_TIMEOUT)
            break;
    }
    CloseHandle(stop);
    CoUninitialize();
}

static PCWSTR WeatherText(int c, bool day) {
    if (c == 0)
        return day ? Tr(L"Ensolarado", L"Sunny") : Tr(L"Céu Limpo", L"Clear Sky");
    if (c == 1)
        return Tr(L"Poucas Nuvens", L"Mostly Clear");
    if (c == 2)
        return Tr(L"Parcialmente Nublado", L"Partly Cloudy");
    if (c == 3)
        return Tr(L"Nublado", L"Cloudy");
    if (c <= 48)
        return Tr(L"Neblina", L"Fog");
    if (c <= 57)
        return Tr(L"Garoa", L"Drizzle");
    if (c <= 67)
        return Tr(L"Chuva", L"Rain");
    if (c <= 77)
        return Tr(L"Neve", L"Snow");
    if (c <= 82)
        return Tr(L"Pancadas de Chuva", L"Rain Showers");
    if (c <= 86)
        return Tr(L"Neve", L"Snow");
    return Tr(L"Tempestade", L"Thunderstorm");
}

// `light`: sobre um fundo claro, onde nuvem branca sumiria.
static void DrawWeatherIcon(Canvas& c, float x, float y, int code, bool day, bool light = false) {
    const auto cloud = Ink(C(light ? 0xA9B6C8 : 0xFFFFFF));
    if (code <= 2) {
        float sx = code == 0 ? x + 10 : x + 15, sy = code == 0 ? y + 9 : y + 6;
        if (day) {
            for (int i = 0; i < 8; i++) {
                float a = i * 3.14159265f / 4;
                c.Line(sx + 6.6f * cosf(a), sy + 6.6f * sinf(a), sx + 8.4f * cosf(a), sy + 8.4f * sinf(a), Ink(C(0xFFC93C)), 1.5f);
            }
            c.Dot(sx, sy, 4.6f, Ink(C(0xFFC93C)));
        } else {
            c.Icon(L"\uE708", {sx - 9, sy - 9, sx + 9, sy + 9}, 14, Ink(C(light ? 0x8E7CD8 : 0xFFE08A)));
        }
    }
    if (code >= 1) {
        c.Dot(x + 5, y + 12, 4, cloud);
        c.Dot(x + 10.5f, y + 9.5f, 5.4f, cloud);
        c.Dot(x + 16, y + 12.2f, 3.8f, cloud);
        c.Fill({x + 4, y + 10, x + 17, y + 16}, 3, cloud);
    }
    if (code >= 51)
        for (int i = 0; i < 3; i++)
            c.Line(x + 6 + i * 4.f, y + 18, x + 5 + i * 4.f, y + 21, Ink(code >= 95 ? C(light ? 0xF2A900 : 0xFFD23C) : C(light ? 0x2F86E0 : 0x9BD8FF)), 1.5f);
}

// Os dias da previsão, de hoje em diante.
static std::vector<Forecast> NextDays(const Weather& v) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    std::vector<Forecast> r;
    for (auto& d : v.days)
        if (DayKey(d.date) >= DayKey(now) && r.size() < 6)
            r.push_back(d);
    return r;
}

static void WidgetFrame(Canvas& c) {
    c.Stroke({.5f, .5f, kWidget - .5f, kWidget - .5f}, 18.5f, Ink(C(0xFFFFFF, .28f)));
}

static void PaintWidgets() {
    int px = (int)(kWidget * g_scale);
    const auto w = Ink(C(0xFFFFFF)), dim = Ink(C(0xFFFFFF, .6f));
    if (W1.hwnd) {
        Weather v;
        {
            std::lock_guard l(g_weatherLock);
            v = g_weather;
        }
        W1.Paint(px, px, [&](Canvas& c) {
            WidgetFrame(c);
            // O nome é o do lugar que respondeu, não o texto digitado.
            std::wstring name = !v.city.empty() ? v.city : !S.city.empty() ? S.city : Tr(L"Localizando…", L"Locating…");
            c.Text(name + L" •", {14, 11, kWidget - 6, 31}, 14, w, 600);
            c.Text(v.ok ? Degrees(v.temp) : L"--°", {13, 28, kWidget - 6, 74}, 36, w, 400);
            if (v.ok) {
                DrawWeatherIcon(c, 14, 75, v.code, v.day);
                std::wstring t = WeatherText(v.code, v.day);
                size_t sp = t.find(L' ');
                std::wstring a = t.substr(0, sp), b = sp == t.npos ? L"" : t.substr(sp + 1);
                c.Text(a, {14, 94, kWidget - 6, 111}, 13, w);
                c.Text(b, {14, 109, kWidget - 6, 126}, 13, w);
            }
        });
    }
    if (W2.hwnd) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        W2.Paint(px, px, [&](Canvas& c) {
            WidgetFrame(c);
            c.Text(DateText(t, L"MMMM", L"MMMM", L"MMMM"), {14, 11, kWidget - 6, 31}, 14, w, 600);
            SYSTEMTIME first = t;
            first.wDay = 1;
            FILETIME ft;
            SystemTimeToFileTime(&first, &ft);
            FileTimeToSystemTime(&ft, &first);  // calcula o dia da semana
            static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
            bool leap = (t.wYear % 4 == 0 && t.wYear % 100) || t.wYear % 400 == 0;
            const int week = FirstWeekday();
            int n = days[t.wMonth - 1] + (t.wMonth == 2 && leap), off = (first.wDayOfWeek - week + 7) % 7;
            int rows = (off + n + 6) / 7;
            const float x0 = 10, cw = (kWidget - 20) / 7, y0 = 48, rh = rows > 5 ? 13.8f : 16.2f;
            auto cell = [&](int col, float y) { return Rect{x0 + col * cw, y, x0 + (col + 1) * cw, y + rh}; };
            for (int i = 0; i < 7; i++)
                c.Center(WeekdayLetter((i + week) % 7), cell(i, 32), 9.5f, w, 600);
            for (int d = 1; d <= n; d++) {
                int i = off + d - 1;
                int row = i / 7;
                Rect r = cell(i % 7, y0 + row * rh);
                bool today = d == t.wDay;
                if (today) {
                    float cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2 + .5f;
                    c.Fill({cx - 7.5f, cy - 7.5f, cx + 7.5f, cy + 7.5f}, 4, g_hc.on ? C(AccentColor()) : w);
                }
                int weekday = (i + week) % 7;
                c.Center(std::to_wstring(d), r, 10.5f, today ? (g_hc.on ? OnAccent() : C(0x24425E)) : weekday == 0 || weekday == 6 ? dim : w, today ? 700 : 500);
            }
        });
    }
}

static LRESULT WidgetProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        case WM_LBUTTONUP:
            g_at = g_screens[0];  // os widgets ficam na tela principal
            if (h == W1.hwnd)
                ToggleControl(PAGE_WEATHER, FROM_WEATHER);
            else
                ToggleControl(PAGE_CALENDAR, B_CLOCK);
            return 0;
        case WM_WINDOWPOSCHANGING:
            // Os widgets ficam sempre atrás das janelas.
            ((WINDOWPOS*)l)->hwndInsertAfter = HWND_BOTTOM;
            ((WINDOWPOS*)l)->flags &= ~SWP_NOZORDER;
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void CreateWidget(GlassWin& g, int slot) {
    int px = (int)(kWidget * g_scale), x = g_mon.right - px - (int)(18 * g_scale);
    int y = g_mon.top + (int)((S.barHeight + 20 + slot * (kWidget + 19)) * g_scale);
    // Ter o Progman como dono mantém o widget visível em "Mostrar área de trabalho".
    HWND wnd = MakeWindow(L"MacUI.Widget", SafeProc<WidgetProc>, WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, WS_POPUP, {x, y, x + px, y + px},
                          FindWindowW(L"Progman", nullptr));
    g.Attach(wnd);
    g.SetTint(T.widget);
    g.SetGlass(0, 0, (float)px, (float)px, 19 * g_scale);
    ShowWindow(wnd, SW_SHOWNOACTIVATE);
}

////////////////////////////////////////////////////////////////////////////////
// Painéis de vidro: Iniciar, Central de Controle, indicador de volume e alertas

constexpr float kMargin = 44;  // área em volta do painel, onde fica a sombra

struct Region {
    Rect r;
    std::function<void()> click;
    std::function<void(float)> drag;  // recebe a posição horizontal, de 0 a 1
    std::function<void()> menu;
    bool rolls = false;  // está na lista que rola
};

static void FadeOut(GlassWin& win);

// Interface em modo imediato: `paint` desenha tudo e registra as áreas clicáveis.
// Camada pequena de um painel: um retângulo, em unidades do painel, desenhado em uma superfície
// própria, do mesmo jeito que sairia no conteúdo. Mudá-la não redesenha o painel.
struct PanelLayer {
    wuc::SpriteVisual vis{nullptr};
    Surface surf;

    void Show(GlassWin& win, float s, bool above, const Rect& r, const Rect& clip, float radius, D2D1_COLOR_F color, float line = 0) {
        int x0 = (int)floorf(r.left * s), y0 = (int)floorf(r.top * s), x1 = (int)ceilf(r.right * s), y1 = (int)ceilf(r.bottom * s);
        surf.Draw(x1 - x0, y1 - y0, s, [&](Canvas& c) {
            D2D1_MATRIX_3X2_F t;
            c.dc->GetTransform(&t);
            c.dc->SetTransform(D2D1::Matrix3x2F::Translation(-x0 / s, -y0 / s) * *(D2D1::Matrix3x2F*)&t);
            c.dc->PushAxisAlignedClip(clip, D2D1_ANTIALIAS_MODE_ALIASED);
            if (line > 0)
                c.Stroke({r.left + line / 2, r.top + line / 2, r.right - line / 2, r.bottom - line / 2}, std::max(0.f, radius - line / 2), color, line);
            else if (radius > 0)
                c.Fill(r, radius, color);
            else
                c.dc->FillRectangle(r, c.Brush(color).get());
            c.dc->PopAxisAlignedClip();
        });
        if (!vis) {
            vis = G->comp.CreateSpriteVisual();
            vis.Brush(G->comp.CreateSurfaceBrush(surf.s));
            if (above)
                win.root.Children().InsertAtTop(vis);
            else
                win.root.Children().InsertBelow(vis, win.content);
        }
        auto at = win.content.Offset();
        vis.Size({(float)(x1 - x0), (float)(y1 - y0)});
        vis.Offset({at.x + x0, at.y + y0, 0});
        vis.IsVisible(true);
    }
    void Hide() {
        if (vis)
            vis.IsVisible(false);
    }
};

// A parte de um painel que rola: um recorte com uma folha maior do que ele, desenhada uma vez
// e movida pelo compositor. Rolar dentro da folha não redesenha nada.
struct PanelRoll {
    wuc::ContainerVisual port{nullptr};
    wuc::SpriteVisual sheet{nullptr};
    wuc::CompositionRoundedRectangleGeometry cut{nullptr};
    Surface surf;
    PanelLayer thumb;
    // Pedido por quem desenha o painel: `draw` põe na folha a lista como estaria na tela
    // agora, o que cruzar a faixa pedida, e devolve a altura total dela.
    std::function<float(Canvas&, float from, float to)> draw;
    float *scroll = nullptr, *limit = nullptr;
    Rect view{};
    float at = 0, margin = 0;  // a rolagem com que a folha foi desenhada, e quanto ela sobra
    int y0 = 0;                // onde a folha começa, em pixels do painel
    bool drawing = false;
};

struct Panel {
    GlassWin win;
    wuc::SpriteVisual shadow{nullptr};
    Surface shadowSurf;
    PanelRoll roll;
    float slid = 0;       // quanto a lista andou desde que a folha foi desenhada
    float shadowFor = 0;  // o que a sombra em nove partes já desenhada representa (0: nada)
    // O realce fica sob o conteúdo e o cursor, sobre ele.
    PanelLayer lamp, caret;
    struct Lamp {
        Rect r, clip;
        float radius;
        bool pressable;  // escurece com o botão do mouse apertado
        bool rolls;
    };
    std::vector<Lamp> lamps;
    Caret caretAt;
    struct Watch {
        Rect r, clip;
        bool on, rolls;
    };
    mutable std::vector<Watch> watched;  // o que o desenho perguntou sobre o mouse
    float w = 0, h = 0, radius = 20;
    int x = 0, y = 0;  // canto do vidro, em pixels de tela
    Screen at;         // a tela em que o painel está
    bool primaryOnly = false;  // abre sempre na principal, onde quer que a pessoa esteja
    std::vector<Region> regs;
    Region down;
    bool pressed = false, dragging = false;
    int hot = -1;
    float mx = -1, my = -1;
    Rect clip{};
    std::function<void(Canvas&)> paint;
    std::function<void(float)> wheel;
    std::function<void(UINT, WPARAM)> key;
    std::function<void()> lost;

    bool Open() const { return win.hwnd; }
    bool Under(const Rect& r, const Rect& in, bool rolls) const {
        return rolls ? Inside(roll.view, mx, my) && Inside(r, mx, my + slid) : Inside(r, mx, my) && Inside(in, mx, my);
    }
    // Quem desenha outra coisa conforme o mouse pergunta aqui; o painel é redesenhado quando
    // a resposta muda.
    bool Hover(const Rect& r) const {
        bool on = Under(r, clip, roll.drawing);
        watched.push_back({r, clip, on, roll.drawing});
        return on;
    }
    // Um realce simples sob o mouse, sem redesenhar nada: vale no lugar de pintar o fundo.
    void Light(Rect r, float rad, bool pressable = false) { lamps.push_back({r, clip, rad, pressable, roll.drawing}); }
    bool Down(const Rect& r) const { return pressed && Hover(r); }
    RECT Bounds() const { return {x, y, x + (int)ceilf(w * at.scale), y + (int)ceilf(h * at.scale)}; }

    void Add(Rect r, std::function<void()> click, std::function<void(float)> drag = {}, std::function<void()> menu = {}) {
        r = {std::max(r.left, clip.left), std::max(r.top, clip.top), std::min(r.right, clip.right), std::min(r.bottom, clip.bottom)};
        if (r.right > r.left && r.bottom > r.top)
            regs.push_back({r, std::move(click), std::move(drag), std::move(menu), roll.drawing});
    }
    bool Over(const Region& r) const { return r.rolls ? Inside(roll.view, mx, my) && Inside(r.r, mx, my + slid) : Inside(r.r, mx, my); }
    int Hit() const {
        for (int i = (int)regs.size() - 1; i >= 0; i--)
            if (Over(regs[i]))
                return i;
        return -1;
    }
    // Chamada por `paint`: a lista é desenhada depois dele, na folha própria.
    void Roll(const Rect& view, float& scroll, float& limit, std::function<float(Canvas&, float, float)> draw) {
        roll.view = view;
        roll.scroll = &scroll;
        roll.limit = &limit;
        roll.draw = std::move(draw);
    }
    void PaintRoll() {
        if (!roll.draw) {
            if (roll.port)
                roll.port.IsVisible(false);
            roll.thumb.Hide();
            return;
        }
        float s = at.scale, view = roll.view.bottom - roll.view.top;
        roll.margin = view / 2;
        int x0 = (int)floorf(roll.view.left * s), x1 = (int)ceilf(roll.view.right * s);
        int top = ClipRow(roll.view.top), bottom = ClipRow(roll.view.bottom);
        float content = 0, from = roll.view.top - roll.margin, to = roll.view.bottom + roll.margin;
        roll.y0 = (int)floorf(from * s);
        size_t before = regs.size();
        for (int again = 0; again < 2; again++) {
            regs.resize(before);
            roll.surf.Draw(x1 - x0, (int)ceilf(to * s) - roll.y0, s, [&](Canvas& c) {
                D2D1_MATRIX_3X2_F t;
                c.dc->GetTransform(&t);
                c.dc->SetTransform(D2D1::Matrix3x2F::Translation(-x0 / s, -roll.y0 / s) * *(D2D1::Matrix3x2F*)&t);
                clip = {0, from, w, to};
                roll.drawing = true;
                content = roll.draw(c, from, to);
                roll.drawing = false;
                clip = {0, 0, w, h};
            });
            *roll.limit = std::max(0.f, content - view);
            if (*roll.scroll <= *roll.limit)
                break;
            *roll.scroll = *roll.limit;  // a lista encolheu
        }
        roll.at = *roll.scroll;
        slid = 0;
        if (!roll.port) {
            auto& c = G->comp;
            roll.port = c.CreateContainerVisual();
            roll.sheet = c.CreateSpriteVisual();
            roll.sheet.Brush(c.CreateSurfaceBrush(roll.surf.s));
            roll.cut = c.CreateRoundedRectangleGeometry();
            roll.cut.CornerRadius({0, 0});
            roll.port.Clip(c.CreateGeometricClip(roll.cut));
            roll.port.Children().InsertAtTop(roll.sheet);
            win.root.Children().InsertAbove(roll.port, win.content);
        }
        auto from_ = win.content.Offset();
        roll.port.Offset({from_.x + x0, from_.y + top, 0});
        roll.port.Size({(float)(x1 - x0), (float)(bottom - top)});
        roll.cut.Size(roll.port.Size());
        roll.sheet.Size({(float)roll.surf.w, (float)roll.surf.h});
        roll.port.IsVisible(true);
        MoveSheet(top);
    }
    // A linha de pixels onde um recorte sem suavização começa ou acaba, como no Direct2D.
    int ClipRow(float y) const { return (int)ceilf(y * at.scale - .5f); }
    // Põe a folha e a barra de rolagem onde a lista está.
    void MoveSheet(int top) {
        float s = at.scale, view = roll.view.bottom - roll.view.top, limit = *roll.limit, scroll = *roll.scroll;
        roll.sheet.Offset({0, roll.y0 - top - roundf(slid * s), 0});
        if (limit <= 0) {
            roll.thumb.Hide();
            return;
        }
        float bh = std::max(36.f, view * view / (limit + view)), by = roll.view.top + 3 + (view - 6 - bh) * scroll / limit;
        roll.thumb.Show(win, s, true, {w - 9, by, w - 5, by + bh}, {0, 0, w, h}, 2, Ink(C(T.dark ? 0xFFFFFF : 0x000000, .28f)));
    }
    // A lista andou: move a folha, e só redesenha quando ela acaba ou o realce muda de item.
    void Scrolled() {
        if (!roll.draw || !roll.port)
            return;
        slid = *roll.scroll - roll.at;
        if (fabsf(slid) > roll.margin) {
            Paint();
            return;
        }
        MoveSheet(ClipRow(roll.view.top));
        Moved(true);
    }
    void Glow() {
        const Lamp* lit = nullptr;
        for (auto& l : lamps)
            if (Under(l.r, l.clip, l.rolls))
                lit = &l;
        if (!lit) {
            lamp.Hide();
            return;
        }
        Rect r = lit->r;
        if (lit->rolls)
            r.top -= slid, r.bottom -= slid;
        // Com contraste não há um tom para o realce: ele é um contorno na cor de destaque.
        lamp.Show(win, at.scale, false, r, lit->rolls ? roll.view : lit->clip, lit->radius,
                  g_hc.on ? C(AccentColor()) : pressed && lit->pressable ? T.off : T.hover, g_hc.on ? 2.f : 0.f);
    }
    // O mouse ou a lista andaram: redesenha só se o desenho depende do ponto novo; senão,
    // move o realce.
    void Moved(bool scrolled = false) {
        for (auto& was : watched)
            if (Under(was.r, was.clip, was.rolls) != was.on) {
                Paint();
                return;
            }
        if (int i = Hit(); i != hot || scrolled) {
            hot = i;
            Glow();
        }
    }
    void Blink(bool on) {
        caretAt.on = on;
        if (caret.vis)
            caret.vis.IsVisible(on && caretAt.r.right > caretAt.r.left);
    }
    void Paint() {
        if (!win.hwnd)
            return;
        regs.clear();
        lamps.clear();
        watched.clear();
        caretAt = {};
        roll.draw = nullptr;
        slid = 0;
        clip = {0, 0, w, h};
        RECT b = Bounds();
        win.Paint(b.right - b.left, b.bottom - b.top, [&](Canvas& c) {
            paint(c);
            float o = .5f / at.scale;
            c.Stroke({o, o, w - o, h - o}, radius - o, T.edge, 1 / at.scale);
            if (T.dark && !g_hc.on)
                c.Stroke({-o, -o, w + o, h + o}, radius + o, C(0x000000, .35f), 1 / at.scale);
        }, at.scale);
        PaintRoll();
        hot = Hit();
        Glow();
        if (caretAt.r.right > caretAt.r.left) {
            caret.Show(win, at.scale, true, caretAt.r, caretAt.clip, 0, C(AccentColor()));
            Blink(caretAt.on);
        } else {
            caret.Hide();
        }
    }
    void Place(float nw, float nh, int nx, int ny) {
        w = nw;
        h = nh;
        x = nx;
        y = ny;
        RECT b = Bounds();
        int m = (int)(kMargin * at.scale), pw = b.right - b.left, ph = b.bottom - b.top;
        SetWindowPos(win.hwnd, nullptr, x - m, y - m, pw + 2 * m, ph + 2 * m, SWP_NOZORDER | SWP_NOACTIVATE);
        win.SetGlass((float)m, (float)m, (float)pw, (float)ph, radius * at.scale);
        win.content.Offset({(float)m, (float)m, 0});
        Shade(pw, ph, m);
    }
    // A sombra é uma imagem em nove partes, como a do Dock: os cantos são desenhados uma vez
    // e o meio se estica, para a altura mudar sem redesenhar as 17 camadas.
    void Shade(int pw, int ph, int m) {
        const float s = at.scale;
        float rad = radius * s;
        // Onde as bordas passam a ser retas.
        int side = (int)ceilf(m + rad) + 2, top = (int)ceilf(m + 8 * s + rad) + 2, bottom = (int)ceilf(m - 6 * s + rad) + 2;
        int sw = 2 * side + 8, sh = top + bottom + 8;
        bool nine = pw + 2 * m >= sw && ph + 2 * m >= sh;  // um painel minúsculo é desenhado inteiro
        float key = nine ? (radius * 1000 + s) * (T.dark ? -1 : 1) : 0;
        shadow.Size({(float)pw + 2 * m, (float)ph + 2 * m});
        if (g_hc.on) {  // um fundo opaco com contorno não tem sombra
            shadow.Brush(nullptr);
            shadowFor = 0;
            return;
        }
        if (nine && key == shadowFor)
            return;
        shadowFor = key;
        int iw = nine ? sw : pw + 2 * m, ih = nine ? sh : ph + 2 * m;
        shadowSurf.Draw(iw, ih, 1, [&](Canvas& c) {
            for (int i = 16; i >= 0; i--) {
                float e = i * 2.1f * s;
                c.Fill({m - e, m - e + 8 * s, iw - m + e, ih - m + e + 6 * s}, rad + e, C(0x020A18, T.dark ? .018f : .0115f));
            }
        });
        auto image = G->comp.CreateSurfaceBrush(shadowSurf.s);
        if (!nine) {
            shadow.Brush(image);
            return;
        }
        image.Stretch(wuc::CompositionStretch::Fill);  // exigido pelo NineGridBrush
        auto parts = G->comp.CreateNineGridBrush();
        parts.Source(image);
        parts.LeftInset((float)side);
        parts.RightInset((float)side);
        parts.TopInset((float)top);
        parts.BottomInset((float)bottom);
        shadow.Brush(parts);
    }
    // O que pertence à janela do painel, e não sobrevive a ela.
    void Forget() {
        shadowSurf = {};
        roll = {};
        shadowFor = 0;
        lamp = {};
        caret = {};
        lamps.clear();
        watched.clear();
    }
    void Show(float nw, float nh, int nx, int ny, bool focus);
    // Um painel já aberto passa a receber o teclado, para um campo de texto, ou o devolve.
    void TakeKeys(bool on);
    void Close() {
        if (win.hwnd)
            FadeOut(win);
        shadow = nullptr;
        Forget();
        regs.clear();
        down = {};
        pressed = dragging = false;
        hot = -1;
        mx = my = -1;
    }
};

std::vector<GlassWin> g_fading;

// Depois de um painel sair, o Direct2D e o driver ainda guardam o que usaram para desenhá-lo:
// dezenas de MB depois de rolar o Iniciar. Devolver custa pouco e o próximo painel recria.
static void ReleaseGraphics() {
    if (!G || !G->dev)
        return;
    G->dev->ClearResources(0);
    if (auto d = G->d3d.try_as<IDXGIDevice3>())
        d->Trim();
}

static void CALLBACK EndFade(HWND h, UINT, UINT_PTR id, DWORD) {
    KillTimer(h, id);
    for (size_t i = 0; i < g_fading.size(); i++)
        if (g_fading[i].hwnd == h) {
            GlassWin w = g_fading[i];
            g_fading.erase(g_fading.begin() + i);
            w.Destroy();
            if (g_fading.empty())
                ReleaseGraphics();
            return;
        }
}

static void FadeOut(GlassWin& win) {
    HWND h = win.hwnd;
    SetWindowLongPtrW(h, GWLP_USERDATA, 0);
    SetWindowLongW(h, GWL_EXSTYLE, GetWindowLongW(h, GWL_EXSTYLE) | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE);
    if (GetForegroundWindow() == h)
        SetForegroundWindow(TargetReady() ? g_fg : GetShellWindow());
    if (ReduceMotion()) {
        win.root.Opacity(0);
    } else {
        auto a = G->comp.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(1, 0);
        a.Duration(std::chrono::milliseconds(110));
        win.root.StartAnimation(L"Opacity", a);
    }
    g_fading.push_back(win);
    win = GlassWin();
    SetTimer(h, 99, 130, EndFade);
}

static LRESULT PanelProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    auto* p = (Panel*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (m == WM_NCHITTEST) {
        // A sombra em volta do painel não recebe o mouse. A do Iniciar cai sobre a parte
        // de cima do Dock e, sem isto, ficaria com os cliques dele.
        POINT pt{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
        RECT b = p && p->win.hwnd == h ? p->Bounds() : RECT{};
        return PtInRect(&b, pt) ? HTCLIENT : HTTRANSPARENT;
    }
    if (!p || p->win.hwnd != h)
        return DefWindowProcW(h, m, w, l);
    auto locate = [&](LPARAM pos) {
        p->mx = GET_X_LPARAM(pos) / p->at.scale - kMargin;
        p->my = GET_Y_LPARAM(pos) / p->at.scale - kMargin;
    };
    auto drag = [&] {
        auto f = p->down.drag;
        f(std::clamp((p->mx - p->down.r.left) / (p->down.r.right - p->down.r.left), 0.f, 1.f));
        p->Paint();
    };
    switch (m) {
        case WM_MOUSEACTIVATE:
            return p->key ? MA_ACTIVATE : MA_NOACTIVATE;
        case WM_ACTIVATE:
            if (LOWORD(w) == WA_INACTIVE && p->lost)
                RunLater(p->lost);
            return 0;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            locate(l);
            if (p->dragging)
                drag();
            else
                p->Moved();
            return 0;
        }
        case WM_MOUSELEAVE:
            if (!p->dragging) {
                p->mx = p->my = -1;
                p->Moved();
            }
            return 0;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            locate(l);
            int i = p->Hit();
            p->pressed = i >= 0;
            p->down = i >= 0 ? p->regs[i] : Region{};
            if (p->down.rolls)  // onde a região está agora
                p->down.r.top -= p->slid, p->down.r.bottom -= p->slid;
            if (p->down.drag) {
                p->dragging = true;
                SetCapture(h);
                drag();
            } else {
                p->Paint();
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            locate(l);
            if (p->dragging) {
                p->dragging = false;
                ReleaseCapture();
            }
            auto click = p->pressed && Inside(p->down.r, p->mx, p->my) ? p->down.click : nullptr;
            p->pressed = false;
            p->Paint();
            if (click)
                RunLater(click);
            return 0;
        }
        case WM_RBUTTONUP: {
            locate(l);
            int i = p->Hit();
            if (i >= 0 && p->regs[i].menu)
                RunLater(p->regs[i].menu);
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (p->wheel) {
                p->wheel(GET_WHEEL_DELTA_WPARAM(w) / 120.f);
                if (!p->roll.draw)  // a lista que rola se move sozinha, a cada quadro
                    p->Paint();
            }
            return 0;
        }
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
        case WM_CHAR:
        case WM_TIMER:
            if (p->key)
                p->key(m, w);
            if (m != WM_SYSKEYDOWN)
                return 0;
            break;
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void ForceForeground(HWND h) {
    // Uma entrada nossa libera a troca de janela ativa.
    INPUT in{INPUT_MOUSE};
    SendInput(1, &in, sizeof in);
    if (SetForegroundWindow(h) && GetForegroundWindow() == h)
        return;
    DWORD other = GetWindowThreadProcessId(GetForegroundWindow(), nullptr);
    AttachThreadInput(GetCurrentThreadId(), other, TRUE);
    BringWindowToTop(h);
    SetForegroundWindow(h);
    AttachThreadInput(GetCurrentThreadId(), other, FALSE);
}

void Panel::TakeKeys(bool on) {
    if (!win.hwnd)
        return;
    const LONG ex = GetWindowLongW(win.hwnd, GWL_EXSTYLE);
    SetWindowLongW(win.hwnd, GWL_EXSTYLE, on ? ex & ~WS_EX_NOACTIVATE : ex | WS_EX_NOACTIVATE);
    if (on)
        ForceForeground(win.hwnd);
    else if (GetForegroundWindow() == win.hwnd)
        SetForegroundWindow(TargetReady() ? g_fg : GetShellWindow());
}

void Panel::Show(float nw, float nh, int nx, int ny, bool focus) {
    HWND h_ = MakeWindow(L"MacUI.Panel", SafeProc<PanelProc>, focus ? kOverlayEx & ~WS_EX_NOACTIVATE : kOverlayEx, WS_POPUP, {nx, ny, nx + 1, ny + 1});
    win.Attach(h_);
    win.SetTint(T.panel);
    SetWindowLongPtrW(h_, GWLP_USERDATA, (LONG_PTR)this);
    at = primaryOnly ? g_screens[0] : g_at;
    Forget();
    shadow = G->comp.CreateSpriteVisual();
    win.root.Children().InsertAtBottom(shadow);
    Place(nw, nh, nx, ny);
    Paint();
    if (!ReduceMotion()) {
        auto ease = G->comp.CreateCubicBezierEasingFunction({.2f, .8f}, {.2f, 1});
        auto a = G->comp.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(0, 0);
        a.InsertKeyFrame(1, 1, ease);
        a.Duration(std::chrono::milliseconds(140));
        auto z = G->comp.CreateVector3KeyFrameAnimation();
        z.InsertKeyFrame(0, {.965f, .965f, 1});
        z.InsertKeyFrame(1, {1, 1, 1}, ease);
        z.Duration(std::chrono::milliseconds(190));
        win.root.CenterPoint({(w / 2 + kMargin) * at.scale, (h / 2 + kMargin) * at.scale, 0});
        win.root.StartAnimation(L"Opacity", a);
        win.root.StartAnimation(L"Scale", z);
    }
    SetWindowPos(h_, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    if (focus)
        ForceForeground(h_);
}

////////////////////////////////////////////////////////////////////////////////
// Estado do sistema: rádios, brilho, som e mídia. Tudo o que pode demorar roda em
// uma thread própria, que publica uma cópia do estado para a interface.

static void RefreshSystem(bool scan);
static void RequestParts(unsigned parts);
static unsigned PageParts(int page);
static void OnToggle();
static void MediaCommand(int what);
static void CloseStart();
static void UpdateWidgetVisibility();

// As redes que pedem só uma senha; nas outras (de empresa, abertas com página de entrada),
// quem conecta é o painel do Windows.
enum { AUTH_OTHER, AUTH_WPA, AUTH_WPA2, AUTH_WPA3 };
struct Network {
    std::wstring ssid, profile;
    int bars = 0;
    bool secure = false, connected = false;
    int auth = AUTH_OTHER;
    bool tkip = false;  // cifra antiga, no lugar da AES
    DOT11_SSID id{};    // o nome como o roteador o anuncia
};
struct AudioOut {
    std::wstring id, name;
    bool current = false;
};
// Um app com o som aberto na saída atual, como no mixer de volume do Windows. Sem `path` nem
// `aumid`, são os sons do sistema.
struct AudioApp {
    std::wstring aumid, path;
    float volume = 1;
    bool muted = false;
};
// O que identifica o app de uma sessão de som: o mesmo app, uma linha só.
static std::wstring AudioKey(const AudioApp& a) { return Lower(a.aumid.empty() ? a.path : a.aumid); }
struct BtDevice {
    std::wstring name;
    bool on = false;
    int battery = -1;  // -1: o dispositivo não informa
    PCWSTR glyph = L"\uE702";
};
struct SysState {
    bool wifi = false, wifiOn = false, wifiDenied = false;
    std::wstring ssid;
    std::vector<Network> nets;
    bool bt = false, btOn = false;
    std::vector<BtDevice> devices;
    bool air = false;
    bool quietOk = false, quiet = false;
    int bright = -1;
    std::vector<AudioOut> outs;
    std::vector<AudioApp> apps;
    bool media = false, playing = false;
    bool session = false;  // há uma sessão de mídia, mesmo sem título
    std::wstring title, artist, source;  // source: o app dono da sessão
    std::shared_ptr<IconImage> art;
    unsigned read = 0;  // quais assuntos já foram lidos alguma vez
} Y;

// Assuntos que os painéis mostram. Cada um é lido e publicado por conta própria.
enum { PART_WIFI, PART_NETWORKS, PART_BT, PART_DEVICES, PART_AIR, PART_QUIET, PART_BRIGHT, PART_SOUND, PART_MEDIA, PART_COUNT };

// Filas, cada uma com a própria thread, para um assunto lento não atrasar os outros. As
// mudanças de um assunto ficam na fila da leitura dele, na ordem em que foram pedidas; os
// comandos de mídia têm a sua, para a música obedecer mesmo com uma leitura presa.
enum { LANE_WIFI, LANE_BT, LANE_DEVICES, LANE_RADIO, LANE_BRIGHT, LANE_SOUND, LANE_MEDIA, LANE_COMMAND, LANE_UPDATE, LANE_DRIVE, LANE_NOTE, LANE_JOIN, LANE_COUNT };
static const int kLaneOf[PART_COUNT] = {LANE_WIFI, LANE_WIFI, LANE_BT, LANE_DEVICES, LANE_RADIO, LANE_RADIO, LANE_BRIGHT, LANE_SOUND, LANE_MEDIA};

struct Lane {
    std::mutex lock;
    std::condition_variable ready;
    std::deque<std::function<void()>> jobs;
    HANDLE thread = nullptr;  // criada no primeiro uso
};
Lane* const g_lanes = new Lane[LANE_COUNT];  // nunca destruídas: uma thread presa pode usá-las até o fim
std::atomic<bool> g_working;  // as filas podem criar e manter threads
HANDLE g_stopEvent;           // sinalizado quando o mod está saindo

static DWORD WINAPI LaneThread(void* p) {
    KeepMta();
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Lane& lane = *(Lane*)p;
    for (;;) {
        std::function<void()> f;
        {
            std::unique_lock l(lane.lock);
            lane.ready.wait(l, [&] { return !g_working || !lane.jobs.empty(); });
            if (!g_working)
                break;
            f = std::move(lane.jobs.front());
            lane.jobs.pop_front();
        }
        try {
            f();
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Tarefa: %08X", (int)e.code());
        } catch (...) {
        }
    }
    CoUninitialize();
    return 0;
}

// Com a fila travada.
static void RunLane(Lane& lane) {
    if (g_working && !lane.thread && !lane.jobs.empty())
        lane.thread = CreateThread(nullptr, 0, LaneThread, &lane, 0, nullptr);
}

static void Job(int which, std::function<void()> f) {
    Lane& lane = g_lanes[which];
    {
        std::lock_guard l(lane.lock);
        lane.jobs.push_back(std::move(f));
        RunLane(lane);
    }
    lane.ready.notify_one();
}

// Espera uma chamada assíncrona do Windows sem prender a saída do mod: desiste quando ele
// está saindo ou quando a resposta demora demais.
template <class T>
static auto Await(T const& op, DWORD limit = 20000) {
    auto done = std::make_shared<winrt::handle>(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    op.Completed([done](auto&&, auto&&) { SetEvent(done->get()); });
    HANDLE wait[] = {done->get(), g_stopEvent};
    if (WaitForMultipleObjects(g_stopEvent ? 2 : 1, wait, FALSE, limit) != WAIT_OBJECT_0) {
        op.Cancel();
        throw winrt::hresult_canceled();
    }
    return op.GetResults();
}

namespace media = winrt::Windows::Media::Control;
namespace radios = winrt::Windows::Devices::Radios;
namespace devices = winrt::Windows::Devices::Enumeration;

// Objetos usados apenas pela thread de trabalho.
struct Worker {
    HANDLE wlan = nullptr;  // usado só pela fila do Wi-Fi
    GUID wlanId{};
    media::GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};  // só pela fila de mídia
    media::GlobalSystemMediaTransportControlsSessionManager remote{nullptr};  // só pela de comandos
    // A sessão e o gerenciador vigiados, para a ilha. Só pela fila de mídia.
    media::GlobalSystemMediaTransportControlsSession seen{nullptr};
    winrt::event_token playbackToken, propertiesToken, currentToken, sessionsToken;
    bool watching = false;
    std::wstring artKey;
    std::shared_ptr<IconImage> art;
    radios::Radio radio{nullptr};  // o rádio Bluetooth vigiado
    winrt::event_token radioToken;
};
Worker& K = *new Worker;  // sem destrutor, pelo mesmo motivo de `G`

// Preenche se há Wi-Fi e se está ligado. Devolve verdadeiro quando há o que consultar.
static bool ReadWifiRadio(SysState& s) {
    DWORD v;
    if (!K.wlan && WlanOpenHandle(2, nullptr, &v, &K.wlan)) {
        K.wlan = nullptr;
        return false;
    }
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    if (WlanEnumInterfaces(K.wlan, nullptr, &list) || !list)
        return false;
    if (list->dwNumberOfItems) {
        s.wifi = true;
        K.wlanId = list->InterfaceInfo[0].InterfaceGuid;
    }
    WlanFreeMemory(list);
    if (!s.wifi)
        return false;
    DWORD cb = 0;
    WLAN_RADIO_STATE* rs = nullptr;
    if (!WlanQueryInterface(K.wlan, &K.wlanId, wlan_intf_opcode_radio_state, nullptr, &cb, (void**)&rs, nullptr) && rs) {
        for (DWORD i = 0; i < rs->dwNumberOfPhys; i++)
            s.wifiOn |= rs->PhyRadioState[i].dot11SoftwareRadioState == dot11_radio_state_on && rs->PhyRadioState[i].dot11HardwareRadioState != dot11_radio_state_off;
        WlanFreeMemory(rs);
    }
    return s.wifiOn;
}

static std::wstring SsidText(const DOT11_SSID& d) {
    std::wstring w(33, 0);
    w.resize((size_t)std::max(0, MultiByteToWideChar(CP_UTF8, 0, (const char*)d.ucSSID, (int)d.uSSIDLength, w.data(), 33)));
    return w;
}

// Ligado e em qual rede: o que a página principal mostra.
static void ReadWifi(SysState& s) {
    if (!ReadWifiRadio(s))
        return;
    DWORD cb = 0;
    WLAN_CONNECTION_ATTRIBUTES* ca = nullptr;
    if (!WlanQueryInterface(K.wlan, &K.wlanId, wlan_intf_opcode_current_connection, nullptr, &cb, (void**)&ca, nullptr) && ca) {
        if (ca->isState == wlan_interface_state_connected)
            s.ssid = SsidText(ca->wlanAssociationAttributes.dot11Ssid);
        WlanFreeMemory(ca);
    }
}

std::atomic<bool> g_scan;  // a página de Wi-Fi acabou de abrir: procurar redes novas

static void ReadNetworks(SysState& s) {
    if (!ReadWifiRadio(s))
        return;
    if (g_scan.exchange(false))
        WlanScan(K.wlan, &K.wlanId, nullptr, nullptr, nullptr);
    WLAN_AVAILABLE_NETWORK_LIST* nl = nullptr;
    DWORD e = WlanGetAvailableNetworkList(K.wlan, &K.wlanId, 0, nullptr, &nl);
    s.wifiDenied = e == ERROR_ACCESS_DENIED;  // exige o serviço de localização
    if (e || !nl)
        return;
    std::map<std::wstring, Network> by;
    for (DWORD i = 0; i < nl->dwNumberOfItems; i++) {
        auto& n = nl->Network[i];
        std::wstring ssid = SsidText(n.dot11Ssid);
        if (ssid.empty())
            continue;
        auto& d = by[ssid];
        d.ssid = ssid;
        d.bars = std::max(d.bars, std::clamp((int)n.wlanSignalQuality / 25 + 1, 1, 4));
        d.secure |= !!n.bSecurityEnabled;
        d.connected |= !!(n.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED);
        d.id = n.dot11Ssid;
        const auto a = n.dot11DefaultAuthAlgorithm;
        const auto cipher = n.dot11DefaultCipherAlgorithm;
        const int auth = a == DOT11_AUTH_ALGO_WPA3_SAE ? AUTH_WPA3 : a == DOT11_AUTH_ALGO_RSNA_PSK ? AUTH_WPA2 : a == DOT11_AUTH_ALGO_WPA_PSK ? AUTH_WPA : AUTH_OTHER;
        if (n.bSecurityEnabled && n.bNetworkConnectable && n.dot11BssType == dot11_BSS_type_infrastructure && auth > d.auth &&
            (cipher == DOT11_CIPHER_ALGO_CCMP || cipher == DOT11_CIPHER_ALGO_TKIP)) {
            d.auth = auth;
            d.tkip = cipher == DOT11_CIPHER_ALGO_TKIP;
        }
        if (n.dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE)
            d.profile = n.strProfileName;
    }
    WlanFreeMemory(nl);
    for (auto& i : by)
        s.nets.push_back(i.second);
    std::stable_sort(s.nets.begin(), s.nets.end(), [](const Network& a, const Network& b) {
        auto k = [](const Network& n) { return std::make_tuple(!n.connected, n.profile.empty(), -n.bars); };
        return k(a) < k(b);
    });
}

static void SetWifi(bool on) {
    WLAN_RADIO_STATE* rs = nullptr;
    DWORD cb = 0;
    if (WlanQueryInterface(K.wlan, &K.wlanId, wlan_intf_opcode_radio_state, nullptr, &cb, (void**)&rs, nullptr) || !rs)
        return;
    for (DWORD i = 0; i < rs->dwNumberOfPhys; i++) {
        WLAN_PHY_RADIO_STATE p = rs->PhyRadioState[i];
        p.dot11SoftwareRadioState = on ? dot11_radio_state_on : dot11_radio_state_off;
        if (DWORD e = WlanSetInterface(K.wlan, &K.wlanId, wlan_intf_opcode_radio_state, sizeof p, &p, nullptr))
            Wh_Log(L"Wi-Fi: erro %u", e);
    }
    WlanFreeMemory(rs);
}

static void Command(int lane, unsigned parts, std::function<void()> f);

static void Join(const Network& n) {
    if (n.profile.empty()) {
        Open(L"ms-availablenetworks:");  // o que não se resolve com uma senha é com o Windows
        return;
    }
    Command(LANE_WIFI, 1 << PART_WIFI | 1 << PART_NETWORKS, [p = n.profile] {
        WLAN_CONNECTION_PARAMETERS c{wlan_connection_mode_profile, p.c_str(), nullptr, nullptr, dot11_BSS_type_any, 0};
        WlanConnect(K.wlan, &K.wlanId, &c, nullptr);
        Sleep(1500);  // tempo para conectar antes de ler de novo
    });
}

static radios::Radio BluetoothRadio() {
    for (auto r : Await(radios::Radio::GetRadiosAsync()))
        if (r.Kind() == radios::RadioKind::Bluetooth)
            return r;
    return nullptr;
}

// Categoria anunciada pelo dispositivo ou, na falta dela, o que o nome sugere.
static PCWSTR DeviceGlyph(bool le, int kind, int sub, const std::wstring& name) {
    enum { PHONE, PC, SOUND, HEADPHONES, HEADSET, MIC, KEYBOARD, MOUSE, GAME, PEN, WATCH, DISPLAY, PRINTER, CAMERA, CAR, NONE } t = NONE;
    if (le) {
        switch (kind) {
            case 1: t = PHONE; break;
            case 2: t = PC; break;
            case 3: t = WATCH; break;
            case 5: t = DISPLAY; break;
            case 15: t = sub == 1 ? KEYBOARD : sub == 2 ? MOUSE : sub == 3 || sub == 4 ? GAME : sub == 5 || sub == 7 ? PEN : NONE; break;
            case 33: t = SOUND; break;
            case 37: t = sub == 2 ? HEADSET : HEADPHONES; break;
        }
    } else {
        switch (kind) {
            case 1: t = PC; break;
            case 2: t = PHONE; break;
            case 4: t = sub == 1 || sub == 2 ? HEADSET : sub == 4 ? MIC : sub == 6 ? HEADPHONES : sub == 8 ? CAR : sub == 5 || sub == 7 || sub == 10 ? SOUND : sub >= 11 && sub <= 16 ? DISPLAY : NONE; break;
            case 5: t = sub & 16 ? KEYBOARD : sub & 32 ? MOUSE : (sub & 15) == 1 || (sub & 15) == 2 ? GAME : (sub & 15) == 5 || (sub & 15) == 7 ? PEN : NONE; break;
            case 6: t = sub & 32 ? PRINTER : sub & 8 ? CAMERA : DISPLAY; break;
            case 7: t = sub == 1 ? WATCH : NONE; break;
        }
    }
    if (t == NONE || t == HEADSET) {
        static const struct {
            PCWSTR word;
            int type;
        } words[] = {{L"mouse", MOUSE}, {L"mx master", MOUSE}, {L"mx anywhere", MOUSE}, {L"teclado", KEYBOARD}, {L"keyboard", KEYBOARD}, {L"keys", KEYBOARD}, {L"buds", HEADPHONES}, {L"airpods", HEADPHONES}, {L"fone", HEADPHONES}, {L"headphone", HEADPHONES}, {L"earphone", HEADPHONES}, {L"wh-1000", HEADPHONES}, {L"wf-1000", HEADPHONES}, {L"headset", HEADSET}, {L"xbox", GAME}, {L"controller", GAME}, {L"controle", GAME}, {L"gamepad", GAME}, {L"joy-con", GAME}, {L"caneta", PEN}, {L"stylus", PEN}, {L"watch", WATCH}, {L"speaker", SOUND}, {L"caixa de som", SOUND}, {L"soundbar", SOUND}};
        std::wstring n = Lower(name);
        for (auto& w : words)
            if (n.find(w.word) != n.npos) {
                t = decltype(t)(w.type);
                break;
            }
    }
    static const PCWSTR g[] = {L"\uE8EA", L"\uE7F8", L"\uE7F5", L"\uE7F6", L"\uE95B", L"\uE720", L"\uE92E", L"\uE962", L"\uE7FC", L"\uE70F", L"\uE916", L"\uE7F4", L"\uE749", L"\uE722", L"\uE804", L"\uE702"};
    return g[t];
}

// O Windows guarda a carga em um dos nós do dispositivo. Todos os nós de um mesmo
// aparelho têm o mesmo contêiner.
static std::vector<std::pair<GUID, int>> ReadBatteries() {
    static const DEVPROPKEY level = {{0x104EA319, 0x6EE2, 0x4701, {0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5}}, 2};
    static const DEVPROPKEY container = {{0x8C7ED206, 0x3F8A, 0x4827, {0xB3, 0xAB, 0xAE, 0x9E, 0x1F, 0xAE, 0xFC, 0x6C}}, 2};
    std::vector<std::pair<GUID, int>> r;
    for (PCWSTR e : {L"BTHLE", L"BTHENUM", L"BTHHFENUM", L"BTHLEDEVICE"}) {
        ULONG n = 0, flags = CM_GETIDLIST_FILTER_ENUMERATOR | CM_GETIDLIST_FILTER_PRESENT;
        if (CM_Get_Device_ID_List_SizeW(&n, e, flags) != CR_SUCCESS || !n)
            continue;
        std::vector<WCHAR> ids(n + 1);
        if (CM_Get_Device_ID_ListW(e, ids.data(), n, flags) != CR_SUCCESS)
            continue;
        for (PWSTR p = ids.data(); *p; p += wcslen(p) + 1) {
            DEVINST node;
            DEVPROPTYPE type;
            BYTE v = 0;
            GUID id{};
            ULONG size = sizeof v;
            if (CM_Locate_DevNodeW(&node, p, CM_LOCATE_DEVNODE_NORMAL) != CR_SUCCESS || CM_Get_DevNode_PropertyW(node, &level, &type, &v, &size, 0) != CR_SUCCESS || type != DEVPROP_TYPE_BYTE || v > 100)
                continue;
            size = sizeof id;
            if (CM_Get_DevNode_PropertyW(node, &container, &type, (BYTE*)&id, &size, 0) == CR_SUCCESS)
                r.push_back({id, v});
        }
    }
    return r;
}

static void SetBluetooth(bool on) {
    Await(radios::Radio::RequestAccessAsync());
    if (auto r = BluetoothRadio())
        Await(r.SetStateAsync(on ? radios::RadioState::On : radios::RadioState::Off));
    Sleep(400);
}

// Só o rádio: é o que a página principal mostra, sem procurar aparelhos.
static void ReadBluetoothRadio(SysState& s) {
    auto r = BluetoothRadio();
    s.bt = !!r;
    s.btOn = r && r.State() == radios::RadioState::On;
}

// Os aparelhos pareados, na lista clássica ou na de baixa energia: a mesma consulta para
// ler e para vigiar. `IssueInquiry:=False`: nada de procurar aparelhos novos pelo ar.
static std::vector<winrt::hstring> BtProperties(bool le) {
    std::wstring type = le ? L"System.Devices.Aep.Bluetooth.Le.Appearance." : L"System.Devices.Aep.Bluetooth.Cod.";
    return {L"System.Devices.Aep.IsPaired", L"System.Devices.Aep.IsConnected", L"System.Devices.Aep.ContainerId",
            winrt::hstring(type + (le ? L"Category" : L"Major")), winrt::hstring(type + (le ? L"Subcategory" : L"Minor"))};
}

static std::wstring BtQuery(bool le) {
    return std::wstring(L"System.Devices.DevObjectType:=5 AND System.Devices.Aep.ProtocolId:=\"") + (le ? L"{BB7BB05E-5972-42B5-94FC-76EAA7084D49}" : L"{E0CBF06C-CD8B-4647-BB8A-263B43F0F974}") +
           L"\" AND (System.Devices.Aep.IsPaired:=System.StructuredQueryType.Boolean#True OR System.Devices.Aep.Bluetooth.IssueInquiry:=System.StructuredQueryType.Boolean#False)";
}

static void ReadDevices(SysState& s) {
    ReadBluetoothRadio(s);
    if (!s.btOn)
        return;
    auto batteries = ReadBatteries();
    std::vector<GUID> seen;
    // Fones costumam aparecer duas vezes: pelo Bluetooth clássico e pelo de baixa energia.
    for (bool le : {false, true}) {
        auto want = BtProperties(le);
        for (auto d : Await(devices::DeviceInformation::FindAllAsync(winrt::hstring(BtQuery(le)), std::vector(want), devices::DeviceInformationKind::AssociationEndpoint))) {
            auto props = d.Properties();
            auto get = [&](int i) {
                auto v = props.TryLookup(want[(size_t)i]);
                return v ? v.try_as<winrt::Windows::Foundation::IPropertyValue>() : nullptr;
            };
            auto flag = [&](int i) {
                auto v = get(i);
                return v && v.Type() == winrt::Windows::Foundation::PropertyType::Boolean && v.GetBoolean();
            };
            auto number = [&](int i) {
                auto v = get(i);
                return v && v.Type() == winrt::Windows::Foundation::PropertyType::UInt16 ? v.GetUInt16() : 0;
            };
            if (!flag(0))
                continue;
            GUID id{};
            if (auto v = get(2); v && v.Type() == winrt::Windows::Foundation::PropertyType::Guid)
                id = v.GetGuid();
            BtDevice b;
            b.name = d.Name();
            b.on = flag(1);
            b.glyph = DeviceGlyph(le, number(3), number(4), b.name);
            if (b.on)
                for (auto& i : batteries)
                    if (IsEqualGUID(i.first, id))
                        b.battery = b.battery < 0 ? i.second : std::min(b.battery, i.second);
            size_t at = 0;
            while (at < seen.size() && (!IsEqualGUID(seen[at], id) || IsEqualGUID(id, GUID{})))
                at++;
            if (at == seen.size()) {
                seen.push_back(id);
                s.devices.push_back(b);
            } else if (b.on && !s.devices[at].on) {
                s.devices[at].on = true;
                s.devices[at].battery = b.battery;
            }
        }
    }
    std::stable_sort(s.devices.begin(), s.devices.end(), [](auto& a, auto& b) { return a.on > b.on; });
    if (s.devices.size() > 8)
        s.devices.resize(8);
}

static const CLSID kWbemLocator = {0x4590F811, 0x1D3A, 0x11D0, {0x89, 0x1F, 0x00, 0xAA, 0x00, 0x4B, 0x2E, 0x24}};

using Wmi = com_ptr<IWbemServices>;

static bool Connect(Wmi& wmi) {
    if (wmi)
        return true;
    com_ptr<IWbemLocator> loc;
    if (FAILED(CoCreateInstance(kWbemLocator, nullptr, CLSCTX_ALL, IID_PPV_ARGS(loc.put()))))
        return false;
    BSTR ns = SysAllocString(L"ROOT\\WMI");
    HRESULT hr = loc->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, wmi.put());
    SysFreeString(ns);
    if (FAILED(hr))
        return false;
    CoSetProxyBlanket(wmi.get(), RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
    return true;
}

static com_ptr<IWbemClassObject> WmiFirst(Wmi& wmi, PCWSTR query) {
    com_ptr<IWbemClassObject> o;
    com_ptr<IEnumWbemClassObject> en;
    if (!Connect(wmi))
        return o;
    BSTR lang = SysAllocString(L"WQL"), q = SysAllocString(query);
    ULONG n = 0;
    if (SUCCEEDED(wmi->ExecQuery(lang, q, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, en.put())))
        en->Next(2000, 1, o.put(), &n);
    SysFreeString(lang);
    SysFreeString(q);
    return o;
}

static int ReadBrightness(Wmi& wmi) {
    auto o = WmiFirst(wmi, L"SELECT CurrentBrightness FROM WmiMonitorBrightness WHERE Active=TRUE");
    VARIANT v;
    VariantInit(&v);
    if (!o || FAILED(o->Get(L"CurrentBrightness", 0, &v, nullptr, nullptr)))
        return -1;
    return v.bVal;
}

// O método do Windows que altera o brilho, já localizado para as gravações seguidas.
struct BrightnessMethod {
    com_ptr<IWbemClassObject> in;
    VARIANT path;

    BrightnessMethod() { VariantInit(&path); }
    ~BrightnessMethod() { VariantClear(&path); }
    BrightnessMethod(const BrightnessMethod&) = delete;

    bool Find(Wmi& wmi) {
        auto o = WmiFirst(wmi, L"SELECT * FROM WmiMonitorBrightnessMethods WHERE Active=TRUE");
        if (!o || FAILED(o->Get(L"__RELPATH", 0, &path, nullptr, nullptr)) || path.vt != VT_BSTR)
            return false;
        BSTR cls = SysAllocString(L"WmiMonitorBrightnessMethods");
        com_ptr<IWbemClassObject> def, sig;
        bool ok = SUCCEEDED(wmi->GetObject(cls, 0, nullptr, def.put(), nullptr)) && SUCCEEDED(def->GetMethod(L"WmiSetBrightness", 0, sig.put(), nullptr)) &&
                  SUCCEEDED(sig->SpawnInstance(0, in.put()));
        SysFreeString(cls);
        return ok;
    }
    bool Set(Wmi& wmi, int level) {
        VARIANT v;
        v.vt = VT_I4;
        v.lVal = 0;
        in->Put(L"Timeout", 0, &v, 0);
        v.vt = VT_UI1;
        v.bVal = (BYTE)level;
        in->Put(L"Brightness", 0, &v, 0);
        BSTR method = SysAllocString(L"WmiSetBrightness");
        HRESULT hr = wmi->ExecMethod(path.bstrVal, method, 0, nullptr, in.get(), nullptr, nullptr);
        SysFreeString(method);
        return SUCCEEDED(hr);
    }
};

std::mutex g_brightLock;
std::condition_variable g_brightReady;
int g_brightTarget = -1;  // -1: nada a fazer
ULONGLONG g_brightAt = 0;  // último ajuste feito pelo usuário; só a interface usa
int g_brightShown = 0;     // o brilho no indicador da ilha e no antigo

// Leva o brilho da tela até `g_brightTarget`, em passos curtos e espaçados: mandar cada
// posição do controle sobrecarrega o driver de vídeo, que pode piscar.
static bool MoveBrightness() {
    Wmi wmi;
    BrightnessMethod method;
    if (!method.Find(wmi))
        return false;
    auto target = [] {
        std::lock_guard l(g_brightLock);
        return g_brightTarget;
    };
    int at = ReadBrightness(wmi), checks = 0;
    for (int to; !g_stopping && (to = target()) >= 0;) {
        if (at < 0)
            at = to;
        else if (int d = to - at; d)
            at += std::clamp(d / 2 + (d > 0 ? 1 : -1), -std::min(10, abs(d)), std::min(10, abs(d)));
        if (!method.Set(wmi, at))
            return false;
        Sleep(40);
        if (at != to) {
            checks = 0;
            continue;
        }
        // O driver às vezes descarta uma gravação feita logo após outra: confere e repete.
        for (int i = 0; i < 4 && target() == to; i++)
            Sleep(40);
        if (target() != to)
            continue;
        if (int now = ReadBrightness(wmi); now >= 0 && now != to && checks++ < 5) {
            Wh_Log(L"Brilho: pedido %d, lido %d", to, now);
            continue;
        }
        std::lock_guard l(g_brightLock);
        if (g_brightTarget == to)
            g_brightTarget = -1;
    }
    return true;
}

HANDLE g_brightThread;

static DWORD WINAPI BrightnessThread(void*) {
    KeepMta();
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (;;) {
        {
            std::unique_lock l(g_brightLock);
            g_brightReady.wait(l, [] { return g_brightTarget >= 0 || !g_working; });
        }
        if (g_stopping || !g_working)
            break;
        if (!MoveBrightness()) {
            std::lock_guard l(g_brightLock);
            g_brightTarget = -1;
        }
    }
    CoUninitialize();
    return 0;
}

// Tem uma thread própria: mandar o brilho não pode esperar a leitura de nada.
static void StartBrightness() {
    g_brightThread = CreateThread(nullptr, 0, BrightnessThread, nullptr, 0, nullptr);
}

static void ReadBright(SysState& s) {
    static auto& wmi = *new Wmi;
    s.bright = ReadBrightness(wmi);
}

// As sessões de som da saída padrão. Ficam de fora as encerradas e as de um processo que não dá
// para identificar.
static void ForAudioSessions(const std::function<void(const AudioApp&, ISimpleAudioVolume*)>& f) {
    com_ptr<IMMDeviceEnumerator> e;
    com_ptr<IMMDevice> d;
    com_ptr<IAudioSessionManager2> manager;
    com_ptr<IAudioSessionEnumerator> list;
    int n = 0;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(e.put()))) ||
        FAILED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, d.put())) ||
        FAILED(d->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, manager.put_void())) ||
        FAILED(manager->GetSessionEnumerator(list.put())) || FAILED(list->GetCount(&n)))
        return;
    for (int i = 0; i < n; i++) {
        com_ptr<IAudioSessionControl> c;
        AudioSessionState state;
        if (FAILED(list->GetSession(i, c.put())) || FAILED(c->GetState(&state)) || state == AudioSessionStateExpired)
            continue;
        auto control = c.try_as<IAudioSessionControl2>();
        auto volume = c.try_as<ISimpleAudioVolume>();
        if (!control || !volume)
            continue;
        AudioApp a;
        if (control->IsSystemSoundsSession() != S_OK) {
            DWORD pid = 0;
            control->GetProcessId(&pid);
            if (pid)
                a.path = ProcessPath(pid, &a.aumid);
            if (a.path.empty())
                continue;
        }
        f(a, volume.get());
    }
}

// Um app com várias sessões (um navegador, por exemplo) aparece uma vez, com o volume da mais
// alta, e mudo só quando todas estão.
static void ReadAudioApps(SysState& s) {
    ForAudioSessions([&](const AudioApp& found, ISimpleAudioVolume* v) {
        AudioApp a = found;
        BOOL mute = FALSE;
        if (FAILED(v->GetMasterVolume(&a.volume)) || FAILED(v->GetMute(&mute)))
            return;
        a.muted = mute;
        for (auto& o : s.apps)
            if (AudioKey(o) == AudioKey(a)) {
                o.volume = std::max(o.volume, a.volume);
                o.muted &= a.muted;
                return;
            }
        s.apps.push_back(a);
    });
}

// Muda o volume (`volume` de 0 a 1) ou o mudo (`mute` 0 ou 1) de todas as sessões de um app.
// O que vier negativo fica como está.
static void ApplyAppSound(const std::wstring& key, float volume, int mute) {
    ForAudioSessions([&](const AudioApp& a, ISimpleAudioVolume* v) {
        if (AudioKey(a) != key)
            return;
        if (volume >= 0)
            v->SetMasterVolume(volume, nullptr);
        if (mute >= 0)
            v->SetMute(mute, nullptr);
    });
}

static void ReadOutputs(SysState& s) {
    ReadAudioApps(s);
    com_ptr<IMMDeviceEnumerator> e;
    com_ptr<IMMDeviceCollection> col;
    com_ptr<IMMDevice> def;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(e.put()))) ||
        FAILED(e->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, col.put())))
        return;
    std::wstring current;
    PWSTR id = nullptr;
    if (SUCCEEDED(e->GetDefaultAudioEndpoint(eRender, eMultimedia, def.put())) && SUCCEEDED(def->GetId(&id))) {
        current = id;
        CoTaskMemFree(id);
    }
    UINT n = 0;
    col->GetCount(&n);
    for (UINT i = 0; i < n && i < 8; i++) {
        com_ptr<IMMDevice> d;
        com_ptr<IPropertyStore> ps;
        PROPVARIANT v;
        PropVariantInit(&v);
        id = nullptr;
        if (FAILED(col->Item(i, d.put())) || FAILED(d->GetId(&id)))
            continue;
        if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, ps.put())) && SUCCEEDED(ps->GetValue(kPropDeviceName, &v)) && v.vt == VT_LPWSTR)
            s.outs.push_back({id, v.pwszVal, current == id});
        PropVariantClear(&v);
        CoTaskMemFree(id);
    }
}

static std::shared_ptr<IconImage> DecodeImage(IStream* st, int size) {
    com_ptr<IWICImagingFactory> f;
    com_ptr<IWICBitmapDecoder> d;
    com_ptr<IWICBitmapFrameDecode> fr;
    com_ptr<IWICFormatConverter> cv;
    com_ptr<IWICBitmapScaler> sc;
    UINT w = 0, h = 0;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_ALL, IID_PPV_ARGS(f.put()))) ||
        FAILED(f->CreateDecoderFromStream(st, nullptr, WICDecodeMetadataCacheOnDemand, d.put())) || FAILED(d->GetFrame(0, fr.put())) ||
        FAILED(fr->GetSize(&w, &h)) || !w || !h)
        return nullptr;
    double k = (double)size / std::min(w, h);
    auto r = std::make_shared<IconImage>();
    r->w = std::max(1, (int)(w * k));
    r->h = std::max(1, (int)(h * k));
    r->px.resize((size_t)r->w * r->h);
    r->box = {0, 0, r->w, r->h};
    f->CreateBitmapScaler(sc.put());
    f->CreateFormatConverter(cv.put());
    if (FAILED(sc->Initialize(fr.get(), (UINT)r->w, (UINT)r->h, WICBitmapInterpolationModeFant)) ||
        FAILED(cv->Initialize(sc.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) ||
        FAILED(cv->CopyPixels(nullptr, (UINT)r->w * 4, (UINT)r->px.size() * 4, (BYTE*)r->px.data())))
        return nullptr;
    return r;
}

// A sessão que o Windows considera a atual. Os testes trocam para olhar só a deles.
static media::GlobalSystemMediaTransportControlsSession (*g_pickSession)(media::GlobalSystemMediaTransportControlsSessionManager const&) =
    [](media::GlobalSystemMediaTransportControlsSessionManager const& m) { return m.GetCurrentSession(); };
std::atomic<bool> g_artStale;  // o app trocou as informações: a capa guardada pode ser outra

static void ReadMedia(SysState& s) {
    if (!K.mgr)
        K.mgr = Await(media::GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
    auto ses = g_pickSession(K.mgr);
    if (!ses)
        return;
    s.session = true;
    s.source = ses.SourceAppUserModelId();
    s.playing = ses.GetPlaybackInfo().PlaybackStatus() == media::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
    auto p = Await(ses.TryGetMediaPropertiesAsync());
    s.title = p.Title();
    s.artist = p.Artist();
    s.media = !s.title.empty();
    if (g_artStale.exchange(false))
        K.art = nullptr;
    std::wstring key = s.title + L"\n" + s.artist;
    if (key != K.artKey || !K.art) {
        K.art = nullptr;
        K.artKey = key;
        if (auto t = p.Thumbnail()) {
            auto ras = Await(t.OpenReadAsync());
            com_ptr<IStream> st;
            if (SUCCEEDED(CreateStreamOverRandomAccessStream((IUnknown*)winrt::get_abi(ras), IID_PPV_ARGS(st.put()))))
                K.art = DecodeImage(st.get(), 128);
        }
    }
    s.art = K.art;
}

// Roda na fila de comandos, com o próprio gerenciador: a leitura pode estar presa.
static void SendMedia(int what) {
    if (!K.remote)
        K.remote = Await(media::GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
    auto ses = g_pickSession(K.remote);
    if (!ses)
        return;
    if (what == 0)
        Await(ses.TrySkipPreviousAsync());
    else if (what == 1)
        Await(ses.TryTogglePlayPauseAsync());
    else
        Await(ses.TrySkipNextAsync());
}

static void ReadAirplane(SysState& s) {
    com_ptr<IRadioManager_> m;
    int on = 1, a = 0, b = 0;
    if (SUCCEEDED(CoCreateInstance(kRadioManager, nullptr, CLSCTX_ALL, __uuidof(IRadioManager_), m.put_void())) && SUCCEEDED(m->GetSystemRadioState(&on, &a, &b)))
        s.air = !on;
}

static void ReadQuiet(SysState& s) {
    com_ptr<IQuietHours> q;
    PWSTR p = nullptr;
    if (FAILED(CoCreateInstance(kQuietHours, nullptr, CLSCTX_ALL, __uuidof(IQuietHours), q.put_void())) || FAILED(q->get_UserSelectedProfile(&p)) || !p)
        return;
    s.quietOk = true;
    s.quiet = _wcsicmp(p, L"Microsoft.QuietHoursProfile.Unrestricted") != 0;
    CoTaskMemFree(p);
}

static void SetQuiet(bool on) {
    com_ptr<IQuietHours> q;
    if (SUCCEEDED(CoCreateInstance(kQuietHours, nullptr, CLSCTX_ALL, __uuidof(IQuietHours), q.put_void())))
        q->put_UserSelectedProfile(on ? L"Microsoft.QuietHoursProfile.PriorityOnly" : L"Microsoft.QuietHoursProfile.Unrestricted");
}

////////////////////////////////////////////////////////////////////////////////
// Notificações: a leitura da central do Windows
//
// Do conteúdo, nada é registrado: nas falhas, só o código do erro.

namespace notif = winrt::Windows::UI::Notifications;

// O Windows guarda, por app, se o aviso dele aparece na tela. Só é lido.
static bool AppBanner(const std::wstring& aumid) {
    std::wstring key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings\\" + aumid;
    for (PCWSTR name : {L"ShowBanner", L"Enabled"}) {
        DWORD v = 1, cb = sizeof v;
        if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), name, RRF_RT_REG_DWORD, nullptr, &v, &cb) == ERROR_SUCCESS && !v)
            return false;
    }
    return true;
}

// Não Perturbe, apresentação ou jogo em tela cheia: o Windows não mostraria o aviso.
static bool DoNotDisturb() {
    SysState s;
    ReadQuiet(s);
    QUERY_USER_NOTIFICATION_STATE q;
    bool busy = SUCCEEDED(SHQueryUserNotificationState(&q)) && q != QUNS_ACCEPTS_NOTIFICATIONS && q != QUNS_APP;
    return (s.quietOk && s.quiet) || busy;
}

static std::wstring SingleLine(std::wstring s);

// `known`: as já tratadas, das quais só o número interessa. `ask`: pedir a permissão, se o
// Windows ainda não respondeu. `content`: trazer o título e o texto. `marks`: os resumos
// deles, para reconhecer o mesmo aviso do Windows.
static NoteList ReadNotes(const std::set<uint32_t>& known, bool ask, bool content, bool marks) {
    namespace mgmt = notif::Management;
    NoteList list;
    try {
        auto listener = mgmt::UserNotificationListener::Current();
        auto access = listener.GetAccessStatus();
        if (access == mgmt::UserNotificationListenerAccessStatus::Unspecified && ask) {
            try {  // se o pedido não puder ser feito daqui, vale como sem permissão
                access = Await(listener.RequestAccessAsync());
            } catch (const winrt::hresult_error& e) {
                Wh_Log(L"Pedido de acesso: %08X", (int)e.code());
            }
        }
        if (access != mgmt::UserNotificationListenerAccessStatus::Allowed) {
            list.access = NoteList::Denied;
            return list;
        }
        auto all = Await(listener.GetNotificationsAsync(notif::NotificationKinds::Toast), 5000);
        list.quiet = DoNotDisturb();
        const auto now = winrt::clock::now();
        list.items.reserve(all.Size());
        for (auto const& n : all) {
            NoteItem& i = list.items.emplace_back();
            try {
                i.id = n.Id();
                if (known.contains(i.id))
                    continue;
                i.age = (ULONGLONG)std::max<long long>(0, std::chrono::duration_cast<std::chrono::milliseconds>(now - n.CreationTime()).count());
                try {
                    if (auto app = n.AppInfo()) {
                        i.aumid = app.AppUserModelId();
                        if (auto d = app.DisplayInfo())
                            i.app = SingleLine(std::wstring(d.DisplayName()));
                    }
                } catch (const winrt::hresult_error&) {  // programa sem identidade (80004001)
                }
                i.banner = i.aumid.empty() || AppBanner(i.aumid);
                if (!content && !marks)
                    continue;
                auto visual = n.Notification().Visual();
                auto binding = visual.GetBinding(notif::KnownNotificationBindings::ToastGeneric());
                if (!binding && visual.Bindings().Size())
                    binding = visual.Bindings().GetAt(0);
                if (!binding)
                    continue;
                for (auto const& element : binding.GetTextElements()) {
                    std::wstring raw(element.Text()), text = content ? SingleLine(raw) : std::wstring();
                    if (marks)
                        if (uint64_t h = Veil::Hash(raw))
                            i.marks.push_back(h);
                    if (i.title.empty())
                        i.title = std::move(text);
                    else if (!text.empty())
                        i.text += (i.text.empty() ? L"" : L" ") + text;
                    Wipe(raw);
                    Wipe(text);
                }
            } catch (const winrt::hresult_error& e) {  // uma que não se deixa ler não esconde as outras
                Wh_Log(L"Notificação: %08X", (int)e.code());
            }
        }
        list.access = NoteList::Allowed;
    } catch (const winrt::hresult_canceled&) {
        list.items.clear();
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Notificações: %08X", (int)e.code());
        list.items.clear();
    }
    return list;
}

// Só a pedido da pessoa.
static bool RemoveNote(uint32_t id) {
    try {
        notif::Management::UserNotificationListener::Current().RemoveNotification(id);
        return true;
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Dispensar: %08X", (int)e.code());
        return false;
    }
}

// Há alguém diante do computador, sem pedir para não ser interrompido.
static bool PersonPresent() {
    LASTINPUTINFO last{sizeof last};
    return GetLastInputInfo(&last) && GetTickCount() - last.dwTime < 60000 && !DoNotDisturb();
}

// A janela de aviso do Windows aparecendo é o sinal de que há o que ler. Os ganchos só
// existem com as notificações ligadas, e o de movimento, só com o aviso à vista.
static void ToastWindow(HWND h, bool visible);
static void NoteSignal();
HWINEVENTHOOK g_toastHook, g_toastMove;
std::set<HWND> g_toasts;  // as janelas de aviso à vista

static void ToastMoveOff() {
    if (g_toastMove)
        UnhookWinEvent(g_toastMove);
    g_toastMove = nullptr;
}

static void CALLBACK ToastEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD) {
    if (obj != OBJID_WINDOW || child != CHILDID_SELF || !h)
        return;
    if (ev == EVENT_OBJECT_LOCATIONCHANGE) {  // com um aviso na tela, o seguinte só muda a altura
        if (g_toasts.contains(h))
            NoteSignal();
    } else if (ev == EVENT_OBJECT_CLOAKED) {
        ToastWindow(h, false);
    } else if (ev == EVENT_OBJECT_UNCLOAKED && ClassOf(h) == L"Windows.UI.Core.CoreWindow") {
        // Pelo processo e pela classe: o título muda com o idioma.
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (Lower(PathFindFileNameW(ProcessPath(pid).c_str())) != L"shellexperiencehost.exe")
            return;
        ToastMoveOff();
        g_toastMove = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, ToastEvent, pid, 0, WINEVENT_OUTOFCONTEXT);
        ToastWindow(h, true);
    }
}

static void WatchToasts(bool on) {
    ToastMoveOff();
    if (g_toastHook)
        UnhookWinEvent(g_toastHook);
    g_toastHook = on ? SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, ToastEvent, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS)
                     : nullptr;
}

// As chamadas que podem demorar ou que mudam algo fora do mod. Ficam reunidas para os
// testes trocarem por falsas, inclusive lentas.
// De onde vêm os apps: onde o Windows registra o que é instalado e removido.
struct AppSources {
    std::vector<std::wstring> folders;  // os atalhos do menu Iniciar
    std::wstring packages;              // a chave dos pacotes do usuário (apps da Store)
};

static AppSources ReadAppSources() {
    AppSources out;
    for (const KNOWNFOLDERID* id : {&FOLDERID_Programs, &FOLDERID_CommonPrograms}) {
        PWSTR path = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(*id, 0, nullptr, &path)))
            out.folders.push_back(path);
        CoTaskMemFree(path);
    }
    out.packages = L"Software\\Classes\\Local Settings\\Software\\Microsoft\\Windows\\CurrentVersion\\AppModel\\Repository\\Packages";
    return out;
}

static bool PackagedHandles(const std::wstring& aumid, const std::wstring& ext);
static void ActivateFiles(const std::wstring& aumid, const std::vector<std::wstring>& files);

struct SystemCalls {
    void (*read[PART_COUNT])(SysState&);
    void (*setWifi)(bool on);
    void (*setBluetooth)(bool on);
    void (*media)(int what);
    void (*watchRadio)(bool on);
    void (*watchMedia)(bool on);
    // O que a ilha vigia para os avisos.
    void (*watchDevices)(bool on);
    std::vector<std::pair<GUID, int>> (*batteries)();
    bool (*link)(WifiLink&);
    bool (*output)(AudioEnd&);
    bool (*drive)(wchar_t letter, std::wstring& label);
    // Notificações.
    NoteList (*notes)(const std::set<uint32_t>& known, bool ask, bool content, bool marks);
    bool (*removeNote)(uint32_t id);
    void (*watchToasts)(bool on);
    bool (*present)();
    // A lista de apps e os ícones, lidos em outras threads.
    std::vector<TrashBin> (*bins)();
    AppSources (*sources)();
    AppDb (*apps)();
    std::shared_ptr<IconImage> (*icon)(const App&, int size);
    // Arquivos soltos no Dock.
    bool (*handles)(const std::wstring& aumid, const std::wstring& ext);
    void (*activate)(const std::wstring& aumid, const std::vector<std::wstring>& files);
    void (*recycle)(const std::vector<std::wstring>& files);
    // Volume e mudo de um app.
    void (*appSound)(const std::wstring& key, float volume, int mute);
};
static void WatchRadio(bool on);
static void WatchMedia(bool on);
static void WatchDevices(bool on);
static bool ReadLink(WifiLink& l);
static bool ReadOutput(AudioEnd& o);
static bool ReadDrive(wchar_t letter, std::wstring& label);
static void RecycleDropped(const std::vector<std::wstring>& files);
SystemCalls g_calls = {{ReadWifi, ReadNetworks, ReadBluetoothRadio, ReadDevices, ReadAirplane, ReadQuiet, ReadBright, ReadOutputs, ReadMedia},
                       SetWifi, SetBluetooth, SendMedia, WatchRadio, WatchMedia, WatchDevices, ReadBatteries, ReadLink, ReadOutput, ReadDrive,
                       ReadNotes, RemoveNote, WatchToasts, PersonPresent, ReadTrashBins, ReadAppSources, ReadApps, LoadAppIcon,
                       PackagedHandles, ActivateFiles, RecycleDropped, ApplyAppSound};

// A lixeira: o sistema de arquivos avisa quando algo entra ou sai da unidade do Windows, e o
// ícone muda na hora. A verificação de tempos em tempos continua como era, para as outras
// unidades e para quando o aviso não vem.
struct TrashWatch {
    std::wstring folder;
    HANDLE change = nullptr, wait = nullptr;
};
std::vector<TrashWatch> g_trashWatch;  // só na thread da interface

// Cada vigia avisa uma vez só e é refeita depois da consulta: uma pasta que sumisse ficaria
// avisando sem parar.
static void CALLBACK TrashChanged(void*, BOOLEAN) {
    PostMessageW(g_ctl, WM_APP_BIN, 0, 0);
}

static void WatchTrash(const std::vector<TrashBin>& bins) {
    std::vector<std::wstring> folders;
    for (auto& b : bins)
        if (b.watch)
            folders.push_back(b.folder);
    if (folders.size() == g_trashWatch.size() && std::equal(folders.begin(), folders.end(), g_trashWatch.begin(), [](auto& a, auto& b) { return a == b.folder; }))
        return;
    for (auto& w : g_trashWatch) {
        if (w.wait)
            UnregisterWaitEx(w.wait, INVALID_HANDLE_VALUE);  // espera o que estiver em andamento
        if (w.change)
            FindCloseChangeNotification(w.change);
    }
    g_trashWatch.clear();
    for (auto& folder : folders) {
        TrashWatch w{folder};
        HANDLE c = FindFirstChangeNotificationW(folder.c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME);
        if (c != INVALID_HANDLE_VALUE) {
            w.change = c;
            if (!RegisterWaitForSingleObject(&w.wait, c, TrashChanged, nullptr, INFINITE, WT_EXECUTEONLYONCE))
                w.wait = nullptr;
        }
        g_trashWatch.push_back(std::move(w));
    }
}

static void CheckTrash(bool force) {
    static std::atomic<bool> running, forced;
    static int calls = 0;
    if (force || calls++ % 20 == 0)
        forced = true;
    if (running.exchange(true))
        return;
    std::thread([] {
        static ULONGLONG seen = 0;
        static std::wstring watched;  // as pastas já mandadas para a thread da interface
        auto bins = g_calls.bins();
        ULONGLONG stamp = 1;
        std::wstring folders;
        for (auto& b : bins) {
            stamp = stamp * 31 + b.changed;
            if (b.watch)
                folders += b.folder + L'|';
        }
        bool asked = forced.exchange(false);
        // A interface só é acordada quando há o que vigiar de novo.
        if (asked || folders != watched) {
            watched = folders;
            auto* list = new std::vector<TrashBin>(std::move(bins));
            if (!PostMessageW(g_ctl, WM_APP_BINS, 0, (LPARAM)list))
                delete list;
        }
        SHQUERYRBINFO rb{sizeof rb};
        if ((asked || stamp != seen) && SUCCEEDED(SHQueryRecycleBinW(nullptr, &rb))) {
            seen = stamp;
            PostMessageW(g_ctl, WM_APP_TRASH, rb.i64NumItems > 0, 0);
        }
        running = false;
        if (forced)  // um aviso chegou durante a consulta
            PostMessageW(g_ctl, WM_APP_BIN, 0, 0);
    }).detach();
}

// O que as outras threads descobriram, à espera da thread da interface.
std::mutex g_newsLock;
std::vector<std::function<void()>> g_news;

static void NewsLater(std::function<void()> f) {
    {
        std::lock_guard l(g_newsLock);
        g_news.push_back(std::move(f));
    }
    PostMessageW(g_ctl, WM_APP_NEWS, 0, 0);
}

static void BtFeed(BtSignal s) {
    NewsLater([s = std::move(s)] { g_rules.Bluetooth(s, GetTickCount64()); });
}

// Lê o que veio nas propriedades de um aparelho; a atualização só traz o que mudou.
static void BtRead(winrt::Windows::Foundation::Collections::IMapView<winrt::hstring, winrt::Windows::Foundation::IInspectable> const& props, bool le, BtSignal& s) {
    auto want = BtProperties(le);
    auto get = [&](int i) {
        auto v = props.TryLookup(want[(size_t)i]);
        return v ? v.try_as<winrt::Windows::Foundation::IPropertyValue>() : nullptr;
    };
    using winrt::Windows::Foundation::PropertyType;
    if (auto v = get(0); v && v.Type() == PropertyType::Boolean)
        s.paired = v.GetBoolean();
    if (auto v = get(1); v && v.Type() == PropertyType::Boolean)
        s.on = v.GetBoolean();
    if (auto v = get(2); v && v.Type() == PropertyType::Guid)
        s.container = v.GetGuid();
    int kind = 0, sub = 0;
    if (auto v = get(3); v && v.Type() == PropertyType::UInt16)
        kind = v.GetUInt16();
    if (auto v = get(4); v && v.Type() == PropertyType::UInt16)
        sub = v.GetUInt16();
    if (kind || !s.name.empty())
        s.glyph = DeviceGlyph(le, kind, sub, s.name);
}

// Vigia as conexões nas duas listas. Roda na fila do Bluetooth; com `on` falso, só desfaz.
// Os avisos chegam em threads do Windows e só deixam um recado. Nenhum nome é registrado.
struct DeviceWatch {
    devices::DeviceWatcher watcher{nullptr};
    winrt::event_token added, updated, removed, listed;
};
DeviceWatch* const g_deviceWatch = new DeviceWatch[2];  // nunca destruídas, como as filas
std::mutex g_deviceWatchLock;

static void WatchDevices(bool on) {
    std::lock_guard l(g_deviceWatchLock);
    for (int le = 0; le < 2; le++) {
        DeviceWatch& d = g_deviceWatch[le];
        if (!d.watcher)
            continue;
        try {
            d.watcher.Added(d.added);
            d.watcher.Updated(d.updated);
            d.watcher.Removed(d.removed);
            d.watcher.EnumerationCompleted(d.listed);
            d.watcher.Stop();
            // Parada a vigia, nenhum aviso chega mais: só então o mod pode sair da memória.
            for (int i = 0; i < 100 && d.watcher.Status() == devices::DeviceWatcherStatus::Stopping; i++)
                Sleep(10);
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Vigia do Bluetooth: %08X", (int)e.code());
        }
        d.watcher = nullptr;
    }
    if (!on)
        return;
    for (bool le : {false, true}) {
        DeviceWatch& d = g_deviceWatch[le];
        BtFeed({BtSignal::Reset, le});
        d.watcher = devices::DeviceInformation::CreateWatcher(winrt::hstring(BtQuery(le)), BtProperties(le), devices::DeviceInformationKind::AssociationEndpoint);
        d.added = d.watcher.Added([le](auto&&, devices::DeviceInformation const& info) {
            BtSignal s{BtSignal::Added, le, std::wstring(info.Id())};
            s.name = info.Name();
            BtRead(info.Properties(), le, s);
            BtFeed(std::move(s));
        });
        d.updated = d.watcher.Updated([le](auto&&, devices::DeviceInformationUpdate const& info) {
            BtSignal s{BtSignal::Updated, le, std::wstring(info.Id())};
            BtRead(info.Properties(), le, s);
            BtFeed(std::move(s));
        });
        d.removed = d.watcher.Removed([le](auto&&, devices::DeviceInformationUpdate const& info) {
            BtFeed({BtSignal::Removed, le, std::wstring(info.Id())});
        });
        d.listed = d.watcher.EnumerationCompleted([le](auto&&, auto&&) { BtFeed({BtSignal::Listed, le}); });
        d.watcher.Start();
    }
}

// Conectado a qual rede Wi-Fi. O estado vem do serviço de Wi-Fi e o nome, do perfil de rede
// do Windows: perguntar o nome ao adaptador exigiria o serviço de localização. Roda na fila
// do Wi-Fi.
static bool ReadLink(WifiLink& l) {
    DWORD v;
    if (!K.wlan && WlanOpenHandle(2, nullptr, &v, &K.wlan)) {
        K.wlan = nullptr;
        return false;
    }
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    if (WlanEnumInterfaces(K.wlan, nullptr, &list) || !list)
        return false;
    GUID adapter{};
    for (DWORD i = 0; i < list->dwNumberOfItems && !l.connected; i++)
        if (list->InterfaceInfo[i].isState == wlan_interface_state_connected) {
            l.connected = true;
            adapter = list->InterfaceInfo[i].InterfaceGuid;
        }
    WlanFreeMemory(list);
    if (!l.connected)
        return true;
    com_ptr<INetworkListManager> nlm;
    com_ptr<IEnumNetworkConnections> connections;
    if (FAILED(CoCreateInstance(CLSID_NetworkListManager, nullptr, CLSCTX_ALL, IID_PPV_ARGS(nlm.put()))) || FAILED(nlm->GetNetworkConnections(connections.put())))
        return true;
    for (;;) {
        com_ptr<INetworkConnection> c;
        ULONG n = 0;
        if (connections->Next(1, c.put(), &n) != S_OK || !n)
            break;
        GUID id{};
        com_ptr<INetwork> network;
        BSTR name = nullptr;
        if (SUCCEEDED(c->GetAdapterId(&id)) && IsEqualGUID(id, adapter) && SUCCEEDED(c->GetNetwork(network.put())) && SUCCEEDED(network->GetName(&name)) && name) {
            l.name = name;
            SysFreeString(name);
            break;
        }
    }
    return true;
}

// A saída de som padrão: qual é, o nome e o aparelho dela. Depois de Endpoint.
static bool ReadOutput(AudioEnd& o) {
    static const PROPERTYKEY container = {{0x8C7ED206, 0x3F8A, 0x4827, {0xB3, 0xAB, 0xAE, 0x9E, 0x1F, 0xAE, 0xFC, 0x6C}}, 2};
    static const PROPERTYKEY form = {{0x1DA5D803, 0xD492, 0x4EDD, {0x8C, 0x23, 0xE0, 0xC0, 0xFF, 0xEE, 0x7F, 0x0E}}, 0};
    com_ptr<IMMDevice> d;
    PWSTR id = nullptr;
    if (!g_sound.devices || FAILED(g_sound.devices->GetDefaultAudioEndpoint(eRender, eMultimedia, d.put())) || FAILED(d->GetId(&id)))
        return false;
    o.id = id;
    CoTaskMemFree(id);
    com_ptr<IPropertyStore> ps;
    if (FAILED(d->OpenPropertyStore(STGM_READ, ps.put())))
        return true;
    PROPVARIANT v;
    PropVariantInit(&v);
    if (SUCCEEDED(ps->GetValue(kPropDeviceName, &v)) && v.vt == VT_LPWSTR)
        o.name = v.pwszVal;
    PropVariantClear(&v);
    if (SUCCEEDED(ps->GetValue(container, &v)) && v.vt == VT_CLSID && v.puuid)
        o.container = *v.puuid;
    PropVariantClear(&v);
    if (SUCCEEDED(ps->GetValue(form, &v)) && v.vt == VT_UI4)  // EndpointFormFactor
        o.glyph = v.ulVal == 3 || v.ulVal == 5 ? L"\uE7F6" : v.ulVal == 9 ? L"\uE7F4" : L"\uE7F5";
    PropVariantClear(&v);
    return true;
}

// Uma unidade removível com um volume montado. Partições internas e um leitor de cartão
// vazio não contam; um disco externo ligado pelo USB conta, mesmo que o Windows o chame de
// fixo. Roda em uma fila própria: o disco pode levar um tempo para responder.
static bool ReadDrive(wchar_t letter, std::wstring& label) {
    const wchar_t root[] = {letter, L':', L'\\', 0}, volume[] = {L'\\', L'\\', L'.', L'\\', letter, L':', 0};
    UINT type = GetDriveTypeW(root);
    if (type != DRIVE_REMOVABLE && type != DRIVE_FIXED)
        return false;
    DWORD mode = 0;
    SetThreadErrorMode(SEM_FAILCRITICALERRORS, &mode);  // sem a janela "insira um disco"
    if (type == DRIVE_FIXED) {
        STORAGE_BUS_TYPE bus = BusTypeUnknown;
        HANDLE h = CreateFileW(volume, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h != INVALID_HANDLE_VALUE) {
            STORAGE_PROPERTY_QUERY q{StorageDeviceProperty, PropertyStandardQuery};
            BYTE b[1024]{};
            DWORD got = 0;
            if (DeviceIoControl(h, IOCTL_STORAGE_QUERY_PROPERTY, &q, sizeof q, b, sizeof b, &got, nullptr) && got >= sizeof(STORAGE_DEVICE_DESCRIPTOR))
                bus = ((STORAGE_DEVICE_DESCRIPTOR*)b)->BusType;
            CloseHandle(h);
        }
        if (bus != BusTypeUsb && bus != BusType1394 && bus != BusTypeSd && bus != BusTypeMmc) {
            SetThreadErrorMode(mode, nullptr);
            return false;
        }
    }
    WCHAR name[MAX_PATH + 1]{};
    bool mounted = false;
    for (int i = 0; i < 4 && !mounted && g_working; i++) {  // o volume pode estar montando
        if (i)
            Sleep(400);
        mounted = GetVolumeInformationW(root, name, MAX_PATH, nullptr, nullptr, nullptr, nullptr, 0);
    }
    SetThreadErrorMode(mode, nullptr);
    label = name;
    return mounted;
}

// Uma leitura pronta, à espera da thread da interface.
struct Reading {
    int part;
    unsigned seen;  // g_edits + 1 quando foi pedida
    ULONGLONG at;   // quando começou
    SysState state;
};
std::mutex g_sysLock;
std::vector<Reading> g_readings;
unsigned g_edits[PART_COUNT];  // mudanças feitas em cada assunto; só a interface usa
std::atomic<unsigned> g_asked[PART_COUNT];  // leitura ainda na fila: o seu `seen`, ou 0

// Descarta as leituras pedidas antes: elas podem trazer o estado anterior.
static void Edited(unsigned parts) {
    for (int p = 0; p < PART_COUNT; p++)
        if (parts >> p & 1)
            g_edits[p]++;
}

static void Request(int part) {
    unsigned want = g_edits[part] + 1;
    if (g_asked[part].exchange(want) == want)
        return;  // já está na fila
    Job(kLaneOf[part], [part, want] {
        unsigned expected = want;
        g_asked[part].compare_exchange_strong(expected, 0);
        Reading r{part, want, GetTickCount64(), {}};
        try {
            g_calls.read[part](r.state);
        } catch (const winrt::hresult_canceled&) {
            return;  // o mod está saindo, ou o Windows não respondeu: fica o que havia
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Leitura %d: %08X", part, (int)e.code());
        }
        {
            std::lock_guard l(g_sysLock);
            g_readings.push_back(std::move(r));
        }
        PostMessageW(g_ctl, WM_APP_SYS, 0, 0);
    });
}

// Uma mudança pedida pela pessoa. Ao terminar, o que ela atinge é lido de novo.
static void Command(int lane, unsigned parts, std::function<void()> f) {
    Edited(parts);
    Job(lane, [parts, f = std::move(f)] {
        try {
            f();
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Comando: %08X", (int)e.code());
        }
        PostMessageW(g_ctl, WM_APP_DONE, parts, 0);
    });
}

// O que cada página mostra e, por isso, precisa ler. Calendário e bateria não leem nada daqui.
static unsigned PageParts(int page) {
    switch (page) {
        case PAGE_WIFI:
            return 1 << PART_WIFI | 1 << PART_NETWORKS;
        case PAGE_BLUETOOTH:
            return 1 << PART_BT | 1 << PART_DEVICES;
        case PAGE_SOUND:
            return 1 << PART_SOUND;
        case PAGE_BATTERY:
        case PAGE_CALENDAR:
        case PAGE_WEATHER:
        case PAGE_WIFIKEY:
            return 0;
    }
    return 1 << PART_WIFI | 1 << PART_BT | 1 << PART_AIR | 1 << PART_QUIET | 1 << PART_BRIGHT | 1 << PART_MEDIA;
}

// O Windows avisa, em outra thread, quando o rádio Bluetooth é ligado ou desligado. Roda
// na fila do Bluetooth; com `on` falso, só desfaz.
static void WatchRadio(bool on) {
    if (K.radio)
        K.radio.StateChanged(K.radioToken);
    K.radio = nullptr;
    if (on && (K.radio = BluetoothRadio()))
        K.radioToken = K.radio.StateChanged([](auto&&, auto&&) { PostNotice(WM_APP_BLUETOOTH); });
}

// Avisos da mídia, para a ilha: a sessão atual, a faixa e o estado de reprodução mudam. Roda
// na fila da mídia, a cada leitura, porque a sessão atual pode ter mudado; com `on` falso,
// só desfaz. Os avisos chegam em threads do Windows e só deixam um recado.
static void WatchMedia(bool on) {
    auto drop = [] {
        if (!K.seen)
            return;
        try {
            K.seen.PlaybackInfoChanged(K.playbackToken);
            K.seen.MediaPropertiesChanged(K.propertiesToken);
        } catch (const winrt::hresult_error&) {  // o app já fechou
        }
        K.seen = nullptr;
    };
    if (!on) {
        drop();
        if (K.watching) {
            try {
                K.mgr.CurrentSessionChanged(K.currentToken);
                K.mgr.SessionsChanged(K.sessionsToken);
            } catch (const winrt::hresult_error&) {
            }
            K.watching = false;
        }
        return;
    }
    if (!K.mgr)
        K.mgr = Await(media::GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
    if (!K.watching) {
        K.currentToken = K.mgr.CurrentSessionChanged([](auto&&, auto&&) { PostNotice(WM_APP_MEDIA); });
        K.sessionsToken = K.mgr.SessionsChanged([](auto&&, auto&&) { PostNotice(WM_APP_MEDIA); });
        K.watching = true;
    }
    auto ses = g_pickSession(K.mgr);
    if (ses == K.seen)
        return;
    drop();
    if (!ses)
        return;
    K.playbackToken = ses.PlaybackInfoChanged([](auto&&, auto&&) { PostNotice(WM_APP_MEDIA); });
    K.propertiesToken = ses.MediaPropertiesChanged([](auto&&, auto&&) {
        g_artStale = true;
        PostNotice(WM_APP_MEDIA);
    });
    K.seen = ses;
}

// Um adaptador Bluetooth ligado ou retirado.
static DWORD CALLBACK RadioArrived(HCMNOTIFICATION, PVOID, CM_NOTIFY_ACTION, PCM_NOTIFY_EVENT_DATA, DWORD) {
    PostNotice(WM_APP_RADIO);
    return ERROR_SUCCESS;
}

static const GUID kBluetoothRadio = {0x0850302A, 0xB344, 0x4FDA, {0x9B, 0xE9, 0x90, 0x57, 0x6B, 0x8D, 0x46, 0xF0}};
static const GUID kPowerSource = {0x5D3E9A59, 0xE9D5, 0x4B00, {0xA6, 0xBD, 0xFF, 0x34, 0xFF, 0x51, 0x65, 0x48}};
static const GUID kBatteryLevel = {0xA7AD8041, 0xB45A, 0x4CAE, {0x87, 0xA3, 0xEE, 0xCB, 0xB4, 0x68, 0xA9, 0xE1}};
static const GUID kDisplayState = {0x6FE69556, 0x704A, 0x47A0, {0x8F, 0x24, 0xC2, 0x8D, 0x93, 0x6F, 0xDA, 0x47}};

// O brilho escolhido pela pessoa, nas teclas ou em um controle: o Windows o guarda no plano
// de energia. Escurecer sozinho (inatividade, economia de energia, sensor) não muda esse valor.
static const GUID kBrightness = {0xADED5E82, 0xB909, 0x4619, {0x99, 0x49, 0xF5, 0xD7, 0x1D, 0xAC, 0x0B, 0xCB}};

struct Notices {
    bool session = false;
    HANDLE net = nullptr;
    HPOWERNOTIFY power[4]{}, suspend{};
    HCMNOTIFICATION radio{};
} g_notices;

static void SensesApply();
static void SensesStop();

constexpr DWORD kInviteAfter = 20000;  // o convite das notificações não disputa com a partida
ULONGLONG g_inviteFrom;

// Pede ao Windows para avisar as mudanças, em vez de perguntar a toda hora. O volume e a
// saída de som são pedidos em Endpoint.
static void StartNotices() {
    g_pending = 0;
    NotifyIpInterfaceChange(AF_UNSPEC, NetChanged, nullptr, FALSE, &g_notices.net);
    const GUID* what[] = {&kPowerSource, &kBatteryLevel, &kDisplayState, &kBrightness};
    for (int i = 0; i < 4; i++)
        g_notices.power[i] = RegisterPowerSettingNotification(g_ctl, what[i], DEVICE_NOTIFY_WINDOW_HANDLE);
    g_notices.suspend = RegisterSuspendResumeNotification(g_ctl, DEVICE_NOTIFY_WINDOW_HANDLE);
    CM_NOTIFY_FILTER f{};
    f.cbSize = sizeof f;
    f.FilterType = CM_NOTIFY_FILTER_TYPE_DEVICEINTERFACE;
    f.u.DeviceInterface.ClassGuid = kBluetoothRadio;
    if (CM_Register_Notification(&f, nullptr, RadioArrived, &g_notices.radio) != CR_SUCCESS)
        g_notices.radio = nullptr;
    Job(LANE_BT, [] { g_calls.watchRadio(true); });
    // Bloqueio da sessão: a ilha não mostra nada na tela bloqueada.
    g_notices.session = WTSRegisterSessionNotification(g_ctl, NOTIFY_FOR_THIS_SESSION);
    IslandMediaRefresh();
    g_rules.Start(GetTickCount64());  // o que já está ligado não é notícia
    g_inviteFrom = GetTickCount64() + kInviteAfter;
    SensesApply();
}

// Depois de StopWorkers, para a fila do Bluetooth não refazer o que se desfaz aqui.
static void StopNotices() {
    if (g_notices.net)
        CancelMibChangeNotify2(g_notices.net);
    for (auto p : g_notices.power)
        if (p)
            UnregisterPowerSettingNotification(p);
    if (g_notices.suspend)
        UnregisterSuspendResumeNotification(g_notices.suspend);
    if (g_notices.radio)
        CM_Unregister_Notification(g_notices.radio);
    if (g_notices.session)
        WTSUnRegisterSessionNotification(g_ctl);
    g_notices = {};
    try {
        g_calls.watchRadio(false);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Bluetooth: %08X", (int)e.code());
    }
    try {
        g_calls.watchMedia(false);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Mídia: %08X", (int)e.code());
    }
    SensesStop();
    ReleaseVolume();
    ReleaseDevices();
}

static void StartWorkers() {
    if (!g_stopEvent)
        g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    ResetEvent(g_stopEvent);
    g_working = true;
    for (int i = 0; i < LANE_COUNT; i++) {
        std::lock_guard l(g_lanes[i].lock);
        RunLane(g_lanes[i]);
    }
}

// Encerra as threads e espera por elas: nada pode continuar rodando depois que o mod sai.
static void StopWorkers() {
    g_working = false;
    if (g_stopEvent)
        SetEvent(g_stopEvent);
    std::vector<HANDLE> threads;
    for (int i = 0; i < LANE_COUNT; i++) {
        Lane& lane = g_lanes[i];
        {
            std::lock_guard l(lane.lock);
            lane.jobs.clear();
            if (lane.thread)
                threads.push_back(lane.thread);
            lane.thread = nullptr;
        }
        lane.ready.notify_all();
    }
    if (g_brightThread) {
        { std::lock_guard l(g_brightLock); }
        g_brightReady.notify_all();
        threads.push_back(g_brightThread);
        g_brightThread = nullptr;
    }
    StopFrames();
    if (g_frameThread) {
        threads.push_back(g_frameThread);
        g_frameThread = nullptr;
    }
    if (!threads.empty() && WaitForMultipleObjects((DWORD)threads.size(), threads.data(), TRUE, 3000) == WAIT_TIMEOUT)
        Wh_Log(L"Uma leitura do sistema não terminou a tempo");
    for (HANDLE t : threads)
        CloseHandle(t);
    for (auto& a : g_asked)
        a = 0;
}

// A consulta do aviso de versão nova (o resto está junto dos menus da barra).
static int HoursNow() {
    FILETIME t;
    GetSystemTimeAsFileTime(&t);
    return (int)(((ULONGLONG)t.dwHighDateTime << 32 | t.dwLowDateTime) / 36000000000ULL);
}

// Roda em uma fila própria: a internet pode demorar.
static void AskLatest() {
    const WH_URL_CONTENT* c = Wh_GetUrlContent(kLatestUrl, nullptr);
    // Sem internet ou recusada. O limite de uso do GitHub é por endereço de internet, que
    // muita gente pode dividir: se contasse como a consulta do dia, o aviso poderia nunca vir.
    if (!c || c->statusCode != 200) {
        g_retryAt = GetTickCount64() + 3600000;
        if (c)
            Wh_FreeUrlContent(c);
        return;
    }
    Wh_SetIntValue(L"updateCheckedAt", HoursNow());
    std::wstring tag;
    if (c->data && c->length < 1 << 20) {
        try {
            wdj::JsonObject o{nullptr};
            if (wdj::JsonObject::TryParse(winrt::to_hstring(std::string_view(c->data, c->length)), o))
                tag = o.GetNamedString(L"tag_name", L"");
        } catch (const winrt::hresult_error&) {  // não é texto, ou tag_name não é uma palavra
        }
    }
    Wh_FreeUrlContent(c);
    std::array<int, 4> n;
    if (ParseVersion(tag, n))
        Wh_SetStringValue(L"updateLatest", tag.c_str() + (tag[0] == L'v'));
}

// Chamada a cada minuto; quase sempre não há nada a fazer.
static void CheckUpdate() {
    if (!S.updateCheck || GetTickCount64() < g_retryAt || abs(HoursNow() - Wh_GetIntValue(L"updateCheckedAt", 0)) < 24)
        return;
    if (!g_checking.exchange(true))
        Job(LANE_UPDATE, [] {
            AskLatest();
            g_checking = false;
        });
}

// Volume e mudo de um app. Um arraste pede mais rápido do que o Windows responde: de cada app,
// só o último pedido é aplicado.
std::mutex g_appSoundLock;
std::map<std::wstring, std::pair<float, int>> g_appSound;

static void SetAppSound(const std::wstring& key, float volume, int mute) {
    for (auto& a : Y.apps)
        if (AudioKey(a) == key) {
            if (volume >= 0)
                a.volume = std::min(volume, 1.f);
            if (mute >= 0)
                a.muted = mute;
        }
    {
        std::lock_guard l(g_appSoundLock);
        auto& want = g_appSound.try_emplace(key, -1.f, -1).first->second;
        if (volume >= 0)
            want.first = std::min(volume, 1.f);
        if (mute >= 0)
            want.second = mute;
    }
    Edited(1 << PART_SOUND);  // uma leitura já pedida não desfaz a mudança
    Job(LANE_SOUND, [] {
        decltype(g_appSound) now;
        {
            std::lock_guard l(g_appSoundLock);
            now.swap(g_appSound);
        }
        for (auto& [app, want] : now)
            g_calls.appSound(app, want.first, want.second);
    });
}

static void SetVolume(float v) {
    if (auto e = Endpoint()) {
        e->SetMasterVolumeLevelScalar(std::clamp(v, 0.f, 1.f), nullptr);
        if (v > 0)
            e->SetMute(FALSE, nullptr);
        UpdateVolume();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Rede Wi-Fi nova: a senha é digitada no próprio painel de Wi-Fi.
//
// O MacUI não guarda a senha. Ela fica em um campo de tamanho fixo enquanto é digitada, vai
// para o Windows em um perfil temporário e é apagada da memória. O Windows só grava o perfil
// depois de a conexão dar certo: com a senha errada, ou se o MacUI for fechado no meio, não
// sobra nada.

// Um texto que não pode ficar para trás na memória: de tamanho fixo, para nunca ser copiado
// ao crescer, e apagado quando deixa de ser usado.
struct Secret {
    wchar_t s[65]{};  // a maior senha WPA tem 64 caracteres
    size_t n = 0;

    Secret() = default;
    Secret(const Secret&) = delete;
    void operator=(const Secret&) = delete;
    ~Secret() { Clear(); }
    void Clear() {
        SecureZeroMemory(s, sizeof s);
        n = 0;
    }
    // Só o que uma senha WPA pode ter: as letras, os números e os sinais do ASCII.
    void Add(wchar_t c) {
        if (c >= 32 && c < 127 && n < 64)
            s[n++] = c;
    }
    void Back() {
        if (n)
            s[--n] = 0;
    }
    // A chave pronta, no lugar da senha: 64 dígitos hexadecimais.
    bool Raw() const { return n == 64 && std::all_of(s, s + n, [](wchar_t c) { return iswxdigit(c); }); }
    bool Valid() const { return (n >= 8 && n <= 63) || Raw(); }
    // O que a pessoa colou, lido direto da área de transferência, sem cópia no meio.
    void Paste() {
        if (!OpenClipboard(nullptr))
            return;
        if (HANDLE g = GetClipboardData(CF_UNICODETEXT))
            if (auto* p = (PCWSTR)GlobalLock(g)) {
                for (; *p && *p != L'\r' && *p != L'\n'; p++)
                    Add(*p);
                GlobalUnlock(g);
            }
        CloseClipboard();
    }
};

// O perfil da rede, com a senha dentro. A memória dele é apagada junto.
struct ProfileText {
    std::wstring xml;
    ProfileText() { xml.reserve(2048); }  // cabe tudo: crescer deixaria pedaços da senha para trás
    ~ProfileText() { Clear(); }
    void Clear() {
        xml.resize(xml.capacity());
        SecureZeroMemory(xml.data(), xml.size() * sizeof(wchar_t));
        xml.clear();
    }
    void Escaped(const wchar_t* s, size_t n) {
        for (size_t i = 0; i < n; i++)
            switch (s[i]) {
                case L'&': xml += L"&amp;"; break;
                case L'<': xml += L"&lt;"; break;
                case L'>': xml += L"&gt;"; break;
                case L'"': xml += L"&quot;"; break;
                default: xml += s[i];
            }
    }
};

static void WifiProfile(ProfileText& p, const Network& n, const Secret& key) {
    auto& x = p.xml;
    x += L"<?xml version=\"1.0\"?><WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\"><name>";
    p.Escaped(n.ssid.c_str(), n.ssid.size());
    x += L"</name><SSIDConfig><SSID><hex>";  // os bytes exatos do nome, mesmo fora do UTF-8
    for (ULONG i = 0; i < n.id.uSSIDLength; i++) {
        x += L"0123456789ABCDEF"[n.id.ucSSID[i] >> 4];
        x += L"0123456789ABCDEF"[n.id.ucSSID[i] & 15];
    }
    x += L"</hex><name>";
    p.Escaped(n.ssid.c_str(), n.ssid.size());
    x += L"</name></SSID></SSIDConfig><connectionType>ESS</connectionType><connectionMode>auto</connectionMode><MSM><security><authEncryption><authentication>";
    x += n.auth == AUTH_WPA3 ? L"WPA3SAE" : n.auth == AUTH_WPA2 ? L"WPA2PSK" : L"WPAPSK";
    x += L"</authentication><encryption>";
    x += n.tkip ? L"TKIP" : L"AES";
    x += L"</encryption><useOneX>false</useOneX></authEncryption><sharedKey><keyType>";
    x += key.Raw() ? L"networkKey" : L"passPhrase";
    x += L"</keyType><protected>false</protected><keyMaterial>";  // o Windows cifra ao gravar
    p.Escaped(key.s, key.n);
    x += L"</keyMaterial></sharedKey></security></MSM></WLANProfile>";
}

// Como a tentativa acabou.
enum Joined {
    JOINED,          // conectou, e o Windows guardou a rede
    JOINED_UNSAVED,  // conectou, mas o Windows não deixou guardar
    JOIN_REFUSED,    // a rede não aceitou: quase sempre, a senha
    JOIN_BLOCKED,    // o Windows nem tentou
};

struct JoinWait {
    HANDLE done = nullptr;
    GUID adapter{};
    DOT11_SSID ssid{};
    DWORD reason = ERROR_TIMEOUT;
};

// Chamada pelo serviço de Wi-Fi do Windows, em uma thread dele.
static void WINAPI JoinNote(PWLAN_NOTIFICATION_DATA d, PVOID ctx) {
    auto& w = *(JoinWait*)ctx;
    if (d->NotificationSource != WLAN_NOTIFICATION_SOURCE_ACM || d->NotificationCode != wlan_notification_acm_connection_complete ||
        !IsEqualGUID(d->InterfaceGuid, w.adapter) || d->dwDataSize < offsetof(WLAN_CONNECTION_NOTIFICATION_DATA, strProfileXml) || !d->pData)
        return;
    auto& c = *(const WLAN_CONNECTION_NOTIFICATION_DATA*)d->pData;
    if (c.dot11Ssid.uSSIDLength != w.ssid.uSSIDLength || memcmp(c.dot11Ssid.ucSSID, w.ssid.ucSSID, w.ssid.uSSIDLength))
        return;  // outra rede, que conectou sozinha nesse meio tempo
    w.reason = c.wlanReasonCode;
    SetEvent(w.done);
}

static constexpr DWORD kJoinWait = 30000;

// Roda na fila própria, com um acesso próprio ao Wi-Fi: a espera não segura as leituras.
// O perfil é apagado da memória assim que o Windows o recebe.
static Joined JoinNetwork(const Network& n, ProfileText& profile) {
    DWORD version;
    HANDLE h = nullptr;
    if (WlanOpenHandle(2, nullptr, &version, &h))
        return JOIN_BLOCKED;
    Joined result = JOIN_BLOCKED;
    JoinWait wait;
    wait.ssid = n.id;
    wait.done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    WLAN_INTERFACE_INFO_LIST* list = nullptr;
    if (!WlanEnumInterfaces(h, nullptr, &list) && list && list->dwNumberOfItems && wait.done) {
        wait.adapter = list->InterfaceInfo[0].InterfaceGuid;
        DWORD error = WlanRegisterNotification(h, WLAN_NOTIFICATION_SOURCE_ACM, FALSE, JoinNote, &wait, nullptr, nullptr);
        if (!error) {
            DOT11_SSID ssid = n.id;
            WLAN_CONNECTION_PARAMETERS c{wlan_connection_mode_temporary_profile, profile.xml.c_str(), &ssid, nullptr, dot11_BSS_type_infrastructure, 0};
            error = WlanConnect(h, &wait.adapter, &c, nullptr);
        }
        profile.Clear();
        if (!error) {
            HANDLE either[] = {wait.done, g_stopEvent};
            WaitForMultipleObjects(g_stopEvent ? 2 : 1, either, FALSE, kJoinWait);
            result = JOIN_REFUSED;
        } else {
            Wh_Log(L"Wi-Fi: não conectou (%u)", error);
        }
        WlanRegisterNotification(h, WLAN_NOTIFICATION_SOURCE_NONE, FALSE, nullptr, nullptr, nullptr, nullptr);
        if (!error && WaitForSingleObject(wait.done, 0) == WAIT_OBJECT_0 && wait.reason == WLAN_REASON_CODE_SUCCESS) {
            // Para todas as contas, como o painel do Windows faz; se não puder, só para esta.
            DWORD saved = WlanSaveTemporaryProfile(h, &wait.adapter, n.ssid.c_str(), nullptr, 0, FALSE, nullptr);
            if (saved && saved != ERROR_ALREADY_EXISTS)
                saved = WlanSaveTemporaryProfile(h, &wait.adapter, n.ssid.c_str(), nullptr, WLAN_PROFILE_USER, FALSE, nullptr);
            if (saved)
                Wh_Log(L"Wi-Fi: a rede não foi guardada (%u)", saved);
            result = saved ? JOINED_UNSAVED : JOINED;
        }
    }
    profile.Clear();
    if (list)
        WlanFreeMemory(list);
    WlanCloseHandle(h, nullptr);
    if (wait.done)
        CloseHandle(wait.done);
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Central de Controle e os painéis dos indicadores da barra

struct Control {
    Panel p;
    int page = PAGE_MAIN, from = -1;
    bool sub = false;  // página aberta a partir da principal
    HHOOK mouse{};
    int closedFrom = -1;
    ULONGLONG closedAt = 0;
    std::wstring closedOn;  // em que tela estava
    int month = 0;  // deslocamento em relação ao mês atual
    float scroll = 0, limit = 0;  // a lista de apps da página de som, quando não cabe
} Q;

Panel g_osd, g_alert;

// O ponto único por onde passam as mudanças do sistema: redesenha o que as mostra.
static void Publish(unsigned news) {
    if (!news)
        return;
    PaintBar();
    IslandNews(news);
    if (news & NEWS_DAY)
        PaintWidgets();
    if (!Q.p.Open())
        return;
    unsigned shown = Q.page == PAGE_CALENDAR || Q.page == PAGE_WEATHER ? NEWS_DAY
                     : Q.page == PAGE_BATTERY ? NEWS_POWER
                     : Q.page == PAGE_MAIN || Q.page == PAGE_SOUND ? NEWS_VOLUME
                                                                   : 0;
    if (news & shown && !Q.p.dragging)  // durante um arraste, o painel já se redesenha
        Q.p.Paint();
    if (news & NEWS_OUTPUT && Q.page == PAGE_SOUND)
        RefreshSystem(false);
    if (news & NEWS_BLUETOOTH)
        RequestParts(PageParts(Q.page) & (1 << PART_BT | 1 << PART_DEVICES));
}

static void RequestParts(unsigned parts) {
    for (int p = 0; p < PART_COUNT; p++)
        if (parts >> p & 1)
            Request(p);
}

static void RefreshSystem(bool scan) {
    if (scan)
        g_scan = true;
    RequestParts(PageParts(Q.page));
}

static void OnCommandDone(unsigned parts) {
    Edited(parts);
    if (!Q.p.Open())
        return;
    if (parts & 1 << PART_MEDIA)  // o app demora um instante para informar o estado novo
        Job(LANE_MEDIA, [] { Sleep(250); });
    RequestParts(parts & PageParts(Q.page));
}

static int ControlFrom() { return Q.p.Open() ? Q.from : -1; }
static bool ControlOn(const Screen& s) { return Q.p.Open() && SameScreen(Q.p.at, s); }

// A rede cuja senha está sendo pedida. Nunca destruído, como os outros estados com texto: a
// senha é apagada quando se sai da página.
struct KeyAsk {
    Network net;
    Secret key;
    enum { TYPING, JOINING, REFUSED, BLOCKED } state = TYPING;
    unsigned id = 0;   // cada pedido tem o seu: uma resposta atrasada não cai no seguinte
    bool sub = false;  // o painel de Wi-Fi tinha a volta para a Central
    bool blink = true;
};
KeyAsk& g_key = *new KeyAsk;

// Sair da página da senha: ela é apagada e o painel deixa de tomar o teclado.
static void LeaveKey() {
    g_key.key.Clear();
    g_key.id++;
    Q.p.key = nullptr;
    Q.p.lost = nullptr;
    if (Q.p.Open()) {
        KillTimer(Q.p.win.hwnd, 1);
        Q.p.TakeKeys(false);
    }
}

static void CloseControl() {
    if (!Q.p.Open())
        return;
    if (Q.page == PAGE_WIFIKEY)
        LeaveKey();
    if (Q.mouse)
        UnhookWindowsHookEx(Q.mouse);
    Q.mouse = nullptr;
    Q.closedFrom = Q.from;
    Q.closedAt = GetTickCount64();
    Q.closedOn = Q.p.at.name;
    KillTimer(g_ctl, TIMER_SYS);
    Q.p.Close();
    Q.from = -1;
    PaintBar();
    UpdateWidgetVisibility();
}

static LRESULT CALLBACK ControlMouseHook(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && (w == WM_LBUTTONDOWN || w == WM_RBUTTONDOWN || w == WM_MBUTTONDOWN) && Q.p.Open()) {
        POINT pt = ((MSLLHOOKSTRUCT*)l)->pt;
        RECT b = Q.p.Bounds();
        bool icon = false;  // o ícone que abriu o painel cuida do próprio clique
        if (const BarWin* bar = BarOn(Q.p.at); bar && WindowFromPoint(pt) == bar->win.hwnd)
            for (int i : {B_NET, B_BT, B_BATTERY, B_VOLUME, B_CONTROL, B_CLOCK})
                icon |= Inside(bar->hit[i], (pt.x - bar->at.mon.left) / bar->at.scale, 1);
        icon |= Q.from == FROM_WEATHER && W1.hwnd && WindowFromPoint(pt) == W1.hwnd;  // o widget também
        if (!PtInRect(&b, pt) && !icon && !(P.win.hwnd && PtInRect(&P.rc, pt)))
            RunLater(CloseControl);
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static int DaysIn(int y, int m) {
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return d[m - 1] + (m == 2 && ((y % 4 == 0 && y % 100) || y % 400 == 0));
}

static SIZE_T Rows(size_t n, size_t max) { return std::min(n, max); }

static D2D1_SIZE_F WeatherSize();
static void AppTile(Canvas& c, const AppPtr& a, Rect r);

// A lista de apps da página de som: daí em diante, ela rola.
constexpr float kAppRow = 44;
constexpr size_t kAppRows = 5;

static D2D1_SIZE_F PageSize() {
    switch (Q.page) {
        case PAGE_WIFI: {
            size_t n = Y.wifiOn ? std::max<size_t>(1, Rows(Y.nets.size(), 9)) : 1;
            return {296, 56 + 26 + n * 36.f + 52};
        }
        case PAGE_BLUETOOTH: {
            size_t n = Y.btOn ? std::max<size_t>(1, Y.devices.size()) : 1;
            return {296, 56 + 26 + n * 36.f + 52};
        }
        case PAGE_SOUND: {
            size_t apps = Rows(Y.apps.size(), kAppRows);
            return {296, 56 + 38 + 26 + std::max<size_t>(1, Y.outs.size()) * 36.f + (apps ? 26 + apps * kAppRow : 0) + 52};
        }
        case PAGE_BATTERY:
            return {296, 56 + 92 + 52};
        case PAGE_WIFIKEY:
            return {296, 262};
        case PAGE_CALENDAR:
            return {296, 372};
        case PAGE_WEATHER:
            return WeatherSize();
    }
    return {332, Y.bright >= 0 ? 464.f : 392.f};
}

static void PlaceControl() {
    auto s = PageSize();
    const Screen at = Q.p.Open() ? Q.p.at : g_at;
    const BarWin* bar = BarOn(at);
    const float monW = (at.mon.right - at.mon.left) / at.scale;
    float x = Q.from >= 0 && bar ? (bar->hit[Q.from].left + bar->hit[Q.from].right) / 2 : monW;
    x = std::min(x - s.width / 2, monW - s.width - 10);
    int px = at.mon.left + (int)(x * at.scale), py = at.mon.top + (int)(((bar ? S.barHeight : 0) + 8) * at.scale);
    if (Q.from == FROM_WEATHER) {  // ao lado do widget, alinhado ao topo dele
        px = at.mon.right - (int)((kWidget + 18) * at.scale) - (int)((s.width + 10) * at.scale);
        py = at.mon.top + (int)((S.barHeight + 20) * at.scale);
    }
    if (Q.p.Open() && (Q.p.w != s.width || Q.p.h != s.height || Q.p.x != px))
        Q.p.Place(s.width, s.height, px, py);
    else if (!Q.p.Open())
        Q.p.Show(s.width, s.height, px, py, false);
    UpdateWidgetVisibility();
}

// Enquanto o painel está aberto, relê o que a página mostra. A de bateria só se redesenha.
static void ArmPanelTimer() {
    if (PageParts(Q.page) || Q.page == PAGE_BATTERY)
        SetTimer(g_ctl, TIMER_SYS, 2500, nullptr);
    else
        KillTimer(g_ctl, TIMER_SYS);
}

static void GoPage(int page) {
    if (Q.page == PAGE_WIFIKEY && page != PAGE_WIFIKEY)
        LeaveKey();
    Q.sub = page != PAGE_MAIN;
    Q.page = page;
    Q.scroll = Q.limit = 0;
    PlaceControl();
    Q.p.Paint();
    ArmPanelTimer();
    RefreshSystem(page == PAGE_WIFI);
}

// Leva para `to` só os campos de um assunto.
static void CopyPart(int part, SysState& from, SysState& to) {
    switch (part) {
        case PART_WIFI:
            to.wifi = from.wifi;
            to.wifiOn = from.wifiOn;
            to.ssid = std::move(from.ssid);
            break;
        case PART_NETWORKS:
            to.nets = std::move(from.nets);
            to.wifiDenied = from.wifiDenied;
            break;
        case PART_BT:
            to.bt = from.bt;
            to.btOn = from.btOn;
            break;
        case PART_DEVICES:
            to.devices = std::move(from.devices);
            break;
        case PART_AIR:
            to.air = from.air;
            break;
        case PART_QUIET:
            to.quietOk = from.quietOk;
            to.quiet = from.quiet;
            break;
        case PART_BRIGHT:
            to.bright = from.bright;
            break;
        case PART_SOUND:
            to.outs = std::move(from.outs);
            to.apps = std::move(from.apps);
            break;
        case PART_MEDIA:
            to.media = from.media;
            to.playing = from.playing;
            to.session = from.session;
            to.source = std::move(from.source);
            to.title = std::move(from.title);
            to.artist = std::move(from.artist);
            to.art = std::move(from.art);
            break;
    }
    to.read |= 1u << part;
}

static void OnSystemState() {
    std::vector<Reading> ready;
    {
        std::lock_guard l(g_sysLock);
        ready.swap(g_readings);
    }
    bool changed = false;  // vários recados podem chegar para um mesmo lote de leituras
    for (auto& r : ready) {
        if (r.seen != g_edits[r.part] + 1)
            continue;  // pedida antes da última mudança: não pode desfazê-la
        // Durante um arraste, o brilho mostrado é o do cursor; depois, o Windows ainda
        // demora um pouco a informar o valor novo.
        if (r.part == PART_BRIGHT && (Q.p.dragging || r.at < g_brightAt + 1500))
            continue;
        CopyPart(r.part, r.state, Y);
        changed = true;
    }
    if (changed && Q.p.Open()) {
        PlaceControl();
        Q.p.Paint();
    }
}

static void Tile(Canvas& c, Rect r, bool hot = false, float rad = 15) {
    if (!g_hc.on)
        c.Fill({r.left, r.top + 1, r.right, r.bottom + 1}, rad, C(0x000000, T.dark ? .10f : .05f));
    c.Plate(r, rad, hot ? T.tileHot : T.tile, hot);
}

static void RoundIcon(Canvas& c, float cx, float cy, float rad, PCWSTR glyph, bool on, UINT32 color = AccentColor()) {
    c.Disc(cx, cy, rad, on ? C(color) : T.off, on);
    c.Icon(glyph, {cx - rad, cy - rad, cx + rad, cy + rad}, rad * 1.02f, on ? OnAccent() : T.text);
}

static void Switch(Canvas& c, Rect r, bool on) {
    float h = r.bottom - r.top, rad = h / 2;
    float x = on ? r.right - rad : r.left + rad;
    if (g_hc.on) {
        if (on)
            c.Fill(r, rad, C(AccentColor()));
        else
            c.Plate(r, rad, {});
        c.Dot(x, r.top + rad, rad - 3, on ? OnAccent() : T.text);
        return;
    }
    c.Fill(r, rad, on ? C(AccentColor()) : T.dark ? C(0xFFFFFF, .22f) : C(0x10131A, .16f));
    c.Dot(x, r.top + rad + .7f, rad - 1.6f, C(0x000000, .14f));
    c.Dot(x, r.top + rad, rad - 2, C(0xFFFFFF));
}

static void Slider(Canvas& c, Panel& p, Rect r, float v, PCWSTR glyph, std::function<void(float)> set) {
    float h = r.bottom - r.top, rad = h / 2, knob = r.left + rad + (r.right - r.left - h) * std::clamp(v, 0.f, 1.f);
    if (g_hc.on) {
        c.Plate(r, rad, {});
        c.Fill({r.left, r.top, knob + rad, r.bottom}, rad, C(AccentColor()));
        c.Dot(knob, r.top + rad, rad - .5f, T.text);
    } else {
        c.Fill(r, rad, T.dark ? C(0xFFFFFF, .13f) : C(0x10131A, .10f));
        c.Fill({r.left, r.top, knob + rad, r.bottom}, rad, C(0xFFFFFF, T.dark ? .92f : 1));
        c.Dot(knob, r.top + rad + .8f, rad, C(0x000000, .10f));
        c.Dot(knob, r.top + rad, rad - .5f, C(0xFFFFFF));
        c.Stroke({knob - rad + .5f, r.top + .5f, knob + rad - .5f, r.bottom - .5f}, rad, C(0x000000, .10f), .8f);
    }
    // Com contraste, o ícone fica sobre o botão ou sobre o trecho preenchido.
    const auto mark = !g_hc.on ? C(0x3A3F48) : knob - r.left < rad * 1.6f ? C(g_hc.window) : OnAccent();
    c.Icon(glyph, {r.left + 3, r.top, r.left + 23, r.bottom}, 12.5f, mark);
    // A área útil desconta as metades do botão, para o cursor ficar sobre ele.
    p.Add({r.left + rad, r.top - 5, r.right - rad, r.bottom + 5}, nullptr, set);
    p.Add({r.left, r.top - 5, r.left + rad, r.bottom + 5}, [set] { set(0); Q.p.Paint(); });
    p.Add({r.right - rad, r.top - 5, r.right, r.bottom + 5}, [set] { set(1); Q.p.Paint(); });
}

static PCWSTR VolumeGlyph() {
    return B.volume < 0 || B.muted ? L"\uE74F" : B.volume == 0 ? L"\uE992" : B.volume < 34 ? L"\uE993" : B.volume < 67 ? L"\uE994" : L"\uE995";
}

static void DragBrightness(float v) {
    int to = std::max(1, (int)(v * 100 + .5f));
    g_brightAt = GetTickCount64();
    if (to == Y.bright)
        return;
    Y.bright = to;
    {
        std::lock_guard l(g_brightLock);
        g_brightTarget = to;
    }
    g_brightReady.notify_one();
}

static void ToggleWifi() {
    Y.wifiOn = !Y.wifiOn;
    Command(LANE_WIFI, 1 << PART_WIFI | 1 << PART_NETWORKS, [on = Y.wifiOn] {
        g_calls.setWifi(on);
        Sleep(on ? 1200 : 200);
    });
    OnToggle();
}

static void ToggleBluetooth() {
    Y.btOn = !Y.btOn;
    Command(LANE_BT, 1 << PART_BT | 1 << PART_DEVICES, [on = Y.btOn] { g_calls.setBluetooth(on); });
    OnToggle();
}

static void ToggleAirplane() {
    Y.air = !Y.air;
    constexpr unsigned parts = 1 << PART_AIR | 1 << PART_WIFI | 1 << PART_NETWORKS | 1 << PART_BT | 1 << PART_DEVICES;
    Command(LANE_RADIO, parts, [air = Y.air] {
        com_ptr<IRadioManager_> m;
        if (SUCCEEDED(CoCreateInstance(kRadioManager, nullptr, CLSCTX_ALL, __uuidof(IRadioManager_), m.put_void())))
            m->SetSystemRadioState(!air);
        Sleep(700);
    });
    OnToggle();
}

static void MediaCommand(int what) {
    Command(LANE_COMMAND, 1 << PART_MEDIA, [what] { g_calls.media(what); });
}

// Mostra na hora o que a pessoa pediu; a confirmação vem com a leitura seguinte.
static void OnToggle() {
    PlaceControl();
    Q.p.Paint();
}

static void PaintMain(Canvas& c) {
    Panel& p = Q.p;
    const float W = p.w, pad = 13, gap = 10, half = (W - pad * 2 - gap) / 2;
    float y = pad;
    // Conexões
    Rect net{pad, y, pad + half, y + 150};
    Tile(c, net);
    struct {
        PCWSTR name, glyph;
        std::wstring sub;
        bool on;
        std::function<void()> toggle, open;
    } rows[] = {
        {L"Wi-Fi", L"\uE701", !Y.wifi ? Tr(L"Indisponível", L"Unavailable") : !Y.wifiOn ? Tr(L"Desativado", L"Off") : Y.ssid.empty() ? Tr(L"Não conectado", L"Not Connected") : Y.ssid, Y.wifiOn, ToggleWifi, [] { GoPage(PAGE_WIFI); }},
        {L"Bluetooth", L"\uE702", !Y.bt ? Tr(L"Indisponível", L"Unavailable") : Y.btOn ? Tr(L"Ativado", L"On") : Tr(L"Desativado", L"Off"), Y.btOn, ToggleBluetooth, [] { GoPage(PAGE_BLUETOOTH); }},
        {Tr(L"Modo Avião", L"Airplane Mode"), L"\uE709", Y.air ? Tr(L"Ativado", L"On") : Tr(L"Desativado", L"Off"), Y.air, ToggleAirplane, ToggleAirplane},
    };
    for (int i = 0; i < 3; i++) {
        auto& r = rows[i];
        float cy = net.top + 28 + i * 47.f;
        Rect text{net.left + 46, cy - 20, net.right - 4, cy + 20};
        if (p.Hover(text))
            c.Plate({text.left - 3, text.top + 2, text.right, text.bottom - 2}, 9, T.hover, true);
        RoundIcon(c, net.left + 27, cy, 15, r.glyph, r.on, i == 2 ? 0xFF9F0A : AccentColor());
        c.Text(r.name, {text.left + 2, cy - 17, text.right - 4, cy}, 13, T.text, 600);
        c.Text(r.sub, {text.left + 2, cy - 1, text.right - 4, cy + 15}, 11, T.dim);
        p.Add(text, r.open);
        p.Add({net.left + 10, cy - 17, net.left + 44, cy + 17}, r.toggle);
    }
    // Não perturbe, modo escuro e captura
    float x2 = net.right + gap;
    Rect dnd{x2, y, W - pad, y + 70};
    Tile(c, dnd, p.Hover(dnd));
    RoundIcon(c, dnd.left + 28, dnd.top + 35, 15, L"\uE708", Y.quiet, 0x5E5CE6);
    c.Wrap(Tr(L"Não Perturbe", L"Do Not Disturb"), {dnd.left + 52, dnd.top + (Y.quietOk ? 19.f : 19.f), dnd.right - 6, dnd.bottom}, 13, T.text, 600, false);
    c.Text(Y.quiet ? Tr(L"Ativado", L"On") : Tr(L"Desativado", L"Off"), {dnd.left + 52, dnd.top + 36, dnd.right - 6, dnd.top + 53}, 11, T.dim);
    p.Add(dnd, [] {
        if (!Y.quietOk) {
            Open(L"ms-settings:quiethours");
            return;
        }
        Y.quiet = !Y.quiet;
        Command(LANE_RADIO, 1 << PART_QUIET, [on = Y.quiet] { SetQuiet(on); });
        OnToggle();
    });
    float sq = (half - gap) / 2;
    auto small = [&](Rect r, PCWSTR glyph, PCWSTR a, PCWSTR b, bool on, std::function<void()> f) {
        Tile(c, r, p.Hover(r));
        float cx = (r.left + r.right) / 2;
        if (on)
            c.Dot(cx, r.top + 22, 14, C(AccentColor()));
        c.Icon(glyph, {r.left, r.top + 8, r.right, r.top + 36}, 17, on ? OnAccent() : T.text);
        c.Center(a, {r.left, r.top + (b ? 38.f : 43.f), r.right, r.top + (b ? 52.f : 57.f)}, 10.5f, T.text, 500);
        if (b)
            c.Center(b, {r.left, r.top + 50, r.right, r.top + 64}, 10.5f, T.text, 500);
        p.Add(r, f);
    };
    small({x2, y + 80, x2 + sq, y + 150}, L"\uE793", Tr(L"Modo", L"Dark"), Tr(L"Escuro", L"Mode"), T.system, [] {
        ToggleDark();
    });
    small({x2 + sq + gap, y + 80, W - pad, y + 150}, L"\uE722", Tr(L"Captura", L"Screen"), Tr(L"de Tela", L"Capture"), false, [] {
        CloseControl();
        std::thread([] { Sleep(200); SendChord({VK_LWIN, VK_SHIFT, 'S'}); }).detach();
    });
    y += 150 + gap;
    // Brilho e som
    if (Y.bright >= 0) {
        Rect r{pad, y, W - pad, y + 62};
        Tile(c, r);
        c.Text(Tr(L"Tela", L"Display"), {r.left + 14, r.top + 7, r.right, r.top + 25}, 13, T.text, 600);
        Slider(c, p, {r.left + 12, r.top + 29, r.right - 12, r.top + 51}, Y.bright / 100.f, L"\uE706", DragBrightness);
        y += 62 + gap;
    }
    Rect snd{pad, y, W - pad, y + 62};
    Tile(c, snd);
    c.Text(Tr(L"Som", L"Sound"), {snd.left + 14, snd.top + 7, snd.right, snd.top + 25}, 13, T.text, 600);
    Slider(c, p, {snd.left + 12, snd.top + 29, snd.right - 46, snd.top + 51}, B.muted ? 0 : std::max(0, B.volume) / 100.f, VolumeGlyph(), SetVolume);
    Rect out{snd.right - 38, snd.top + 27, snd.right - 12, snd.top + 53};
    const bool overOut = p.Hover(out);
    c.Disc((out.left + out.right) / 2, (out.top + out.bottom) / 2, 13, overOut ? T.hover : T.off, overOut);
    c.Icon(L"\uE7F5", out, 13, overOut && g_hc.on ? OnAccent() : T.text);
    p.Add(out, [] { GoPage(PAGE_SOUND); });
    y += 62 + gap;
    // Mídia
    Rect med{pad, y, W - pad, y + 66};
    Tile(c, med);
    Rect art{med.left + 11, med.top + 11, med.left + 55, med.top + 55};
    if (Y.media && Y.art)
        c.Clip(art, 7, [&] { DrawBitmap(c, *Y.art, art, true); });
    else {
        c.Plate(art, 7, T.off);
        c.Icon(L"\uE8D6", art, 20, T.dim);
    }
    if (Y.media) {
        c.Text(Y.title, {art.right + 11, med.top + 15, med.right - 100, med.top + 33}, 13, T.text, 600);
        c.Text(Y.artist, {art.right + 11, med.top + 32, med.right - 100, med.top + 50}, 11.5f, T.dim);
        const PCWSTR g[] = {L"\uEB9E", Y.playing ? L"\uE769" : L"\uE768", L"\uEB9D"};
        for (int i = 0; i < 3; i++) {
            Rect b{med.right - 98 + i * 30.f, med.top + 18, med.right - 68 + i * 30.f, med.top + 48};
            if (p.Hover(b))
                c.Plate(b, 8, T.hover, true);
            c.Icon(g[i], b, i == 1 ? 18.f : 15.f, T.text);
            p.Add(b, [i] { MediaCommand(i); });
        }
    } else {
        c.Text(Tr(L"Nada em Reprodução", L"Nothing Playing"), {art.right + 11, med.top, med.right - 10, med.bottom}, 13, T.dim, 500);
    }
    y += 66 + gap;
    // Atalhos
    float w4 = (W - pad * 2 - gap * 3) / 4;
    const struct {
        PCWSTR glyph, name;
        void (*act)();
    } links[] = {
        {L"\uEBC6", Tr(L"Projetar", L"Project"), [] { SendChord({VK_LWIN, 'P'}); }},
        {L"\uEC15", Tr(L"Transmitir", L"Cast"), [] { SendChord({VK_LWIN, 'K'}); }},
        {L"\uE776", Tr(L"Acesso", L"Access"), [] { Open(L"ms-settings:easeofaccess"); }},
        {L"\uE713", Tr(L"Ajustes", L"Settings"), [] { Open(L"ms-settings:"); }},
    };
    for (int i = 0; i < 4; i++) {
        Rect r{pad + i * (w4 + gap), y, pad + i * (w4 + gap) + w4, y + 58};
        Tile(c, r, p.Hover(r));
        c.Icon(links[i].glyph, {r.left, r.top + 8, r.right, r.top + 34}, 17, T.text);
        c.Center(links[i].name, {r.left, r.top + 35, r.right, r.top + 51}, 10.5f, T.text, 500);
        p.Add(r, [f = links[i].act] {
            CloseControl();
            f();
        });
    }
}

// Cabeçalho das páginas internas. Devolve a altura ocupada.
static void PageHead(Canvas& c, const std::wstring& title, int state, std::function<void()> toggle, std::function<void()> back = {}) {
    Panel& p = Q.p;
    float x = 16;
    if (Q.sub) {
        Rect b{10, 14, 38, 42};
        if (p.Hover(b))
            c.Plate(b, 8, T.hover, true);
        c.Icon(L"\uE76B", b, 13, T.text);
        p.Add(b, back ? back : [] { GoPage(PAGE_MAIN); });
        x = 44;
    }
    c.Text(title, {x, 14, p.w - 70, 42}, 15, T.text, 700);
    if (state >= 0) {
        Rect s{p.w - 54, 17, p.w - 14, 40};
        Switch(c, s, state);
        p.Add(s, toggle);
    }
    c.HLine(14, p.w - 14, 53, T.line);
}

static void PageLink(Canvas& c, PCWSTR text, PCWSTR target) {
    Panel& p = Q.p;
    c.HLine(14, p.w - 14, p.h - 45, T.line);
    Rect r{8, p.h - 39, p.w - 8, p.h - 8};
    if (p.Hover(r))
        c.Fill(r, 9, C(AccentColor()));
    c.Text(text, {18, r.top, r.right - 8, r.bottom}, 13, p.Hover(r) ? OnAccent() : T.text);
    p.Add(r, [t = std::wstring(target)] {
        CloseControl();
        Open(t);
    });
}

static Rect PageRow(Canvas& c, float y, PCWSTR glyph, bool on, const std::wstring& name, std::function<void()> act, float right = 54) {
    Panel& p = Q.p;
    Rect r{8, y, p.w - 8, y + 34};
    if (act && p.Hover(r))
        c.Plate(r, 9, T.hover, true);
    RoundIcon(c, 28, y + 17, 12.5f, glyph, on);
    c.Text(name, {49, y, p.w - 8 - right, y + 34}, 13, T.text, on ? 600 : 400);
    if (act)
        p.Add(r, act);
    return r;
}

static void BackToNetworks() {
    const bool sub = g_key.sub;
    GoPage(PAGE_WIFI);
    Q.sub = sub;
    Q.p.Paint();
}

static void JoinDone(unsigned id, Joined how) {
    if (!Q.p.Open() || Q.page != PAGE_WIFIKEY || id != g_key.id)
        return;
    if (how == JOINED || how == JOINED_UNSAVED)
        return BackToNetworks();
    g_key.state = how == JOIN_BLOCKED ? KeyAsk::BLOCKED : KeyAsk::REFUSED;
    Q.p.Paint();
}

static void SendKey() {
    if (g_key.state == KeyAsk::JOINING || !g_key.key.Valid())
        return;
    auto profile = std::make_shared<ProfileText>();
    WifiProfile(*profile, g_key.net, g_key.key);
    g_key.key.Clear();
    g_key.state = KeyAsk::JOINING;
    Command(LANE_JOIN, 1 << PART_WIFI | 1 << PART_NETWORKS, [profile, n = g_key.net, id = g_key.id] {
        const Joined how = JoinNetwork(n, *profile);
        NewsLater([how, id] { JoinDone(id, how); });
    });
    Q.p.Paint();
}

static void KeyPageKey(UINT m, WPARAM w) {
    if (m == WM_TIMER) {  // só a camada do cursor
        g_key.blink = !g_key.blink;
        Q.p.Blink(g_key.blink);
        return;
    }
    if (m == WM_KEYDOWN && w == VK_ESCAPE)
        return BackToNetworks();
    if (g_key.state == KeyAsk::JOINING)
        return;
    const bool ctrl = GetKeyState(VK_CONTROL) < 0 && GetKeyState(VK_MENU) >= 0;  // AltGr é Ctrl+Alt
    if (m == WM_KEYDOWN) {
        if (w == VK_RETURN)
            return SendKey();
        if (w == VK_BACK && ctrl)
            g_key.key.Clear();
        else if (w == VK_BACK)
            g_key.key.Back();
        else if ((w == 'V' && ctrl) || (w == VK_INSERT && GetKeyState(VK_SHIFT) < 0))
            g_key.key.Paste();
        else
            return;
    } else if (m == WM_CHAR && w >= 32 && w != 127) {
        g_key.key.Add((wchar_t)w);
    } else {
        return;
    }
    g_key.state = KeyAsk::TYPING;
    g_key.blink = true;
    Q.p.Paint();
}

// Pede a senha de uma rede que o Windows ainda não conhece.
static void AskKey(const Network& n) {
    g_key.net = n;
    g_key.key.Clear();
    g_key.state = KeyAsk::TYPING;
    g_key.blink = true;
    g_key.id++;
    g_key.sub = Q.sub;
    GoPage(PAGE_WIFIKEY);
    Q.p.key = KeyPageKey;
    Q.p.lost = [] {  // outra janela tomou o teclado: a senha pela metade não fica na tela
        if (Q.p.Open() && GetForegroundWindow() != Q.p.win.hwnd)
            CloseControl();
    };
    Q.p.TakeKeys(true);
    SetTimer(Q.p.win.hwnd, 1, GetCaretBlinkTime() == INFINITE ? 530 : GetCaretBlinkTime(), nullptr);
}

static void PaintWifiKey(Canvas& c) {
    Panel& p = Q.p;
    PageHead(c, g_key.net.ssid, -1, {}, BackToNetworks);
    c.Text(Tr(L"Digite a senha da rede", L"Enter the network password"), {16, 62, p.w - 16, 82}, 12, T.dim, 600);

    // Só pontos: a senha nunca é desenhada.
    const Rect f{16, 88, p.w - 16, 122}, in{f.left + 11, f.top, f.right - 11, f.bottom};
    c.Plate(f, 8, T.dark ? C(0xFFFFFF, .08f) : C(0x000000, .05f));
    c.Stroke({f.left + .75f, f.top + .75f, f.right - .75f, f.bottom - .75f}, 7.25f, C(AccentColor(), .8f), 1.5f);
    const float cy = (f.top + f.bottom) / 2, step = 9;
    const float x0 = in.left - std::max(0.f, g_key.key.n * step + 3 - (in.right - in.left));  // o fim fica à vista
    c.dc->PushAxisAlignedClip(in, D2D1_ANTIALIAS_MODE_ALIASED);
    for (size_t i = 0; i < g_key.key.n; i++)
        c.Dot(x0 + i * step + step / 2, cy, 3, T.text);
    c.dc->PopAxisAlignedClip();
    const float x = x0 + g_key.key.n * step + 1;
    if (g_key.state != KeyAsk::JOINING)
        p.caretAt = {{x, cy - 9, x + 1.6f, cy + 9}, in, g_key.blink};
    p.Add(f, [] {});  // um clique no campo traz o teclado de volta

    const bool valid = g_key.key.Valid(), joining = g_key.state == KeyAsk::JOINING;
    PCWSTR status = joining ? Tr(L"Conectando…", L"Connecting…")
                    : g_key.state == KeyAsk::REFUSED ? Tr(L"Não conectou. Confira a senha.", L"Couldn't connect. Check the password.")
                    : g_key.state == KeyAsk::BLOCKED ? Tr(L"O Windows não aceitou a conexão.", L"Windows didn't accept the connection.")
                    : valid ? L"" : Tr(L"Pelo menos 8 caracteres", L"At least 8 characters");
    c.Text(status, {16, 128, p.w - 16, 148}, 11.5f,
           g_key.state == KeyAsk::REFUSED || g_key.state == KeyAsk::BLOCKED ? Ink(T.dark ? C(0xFF6B61) : C(0xC9251B)) : T.dim);

    const float mid = p.w / 2;
    const Rect cancel{16, 154, mid - 4, 184}, join{mid + 4, 154, p.w - 16, 184};
    c.Plate(cancel, 8, p.Hover(cancel) ? T.tileHot : T.off, p.Hover(cancel));
    c.Center(Tr(L"Cancelar", L"Cancel"), cancel, 13, T.text, 600);
    p.Add(cancel, BackToNetworks);
    const bool ready = valid && !joining;
    if (ready)
        c.Fill(join, 8, C(p.Hover(join) && !g_hc.on ? Blend(AccentColor(), 0xFFFFFF, .13f) : AccentColor()));
    else
        c.Plate(join, 8, T.off);
    if (g_hc.on && ready && p.Hover(join))
        c.Plate(join, 8, {});
    c.Center(Tr(L"Conectar", L"Connect"), join, 13, ready ? OnAccent() : T.gray, 600);
    if (ready)
        p.Add(join, SendKey);

    c.Text(Tr(L"O Windows guarda a senha para reconectar.", L"Windows keeps the password to reconnect."), {16, 192, p.w - 16, 210}, 11, T.dim);
    PageLink(c, Tr(L"Ajustes de Rede…", L"Network Settings…"), L"ms-settings:network-wifi");
}

static void PaintWifi(Canvas& c) {
    PageHead(c, L"Wi-Fi", Y.wifi ? Y.wifiOn : -1, ToggleWifi);
    float y = 60;
    c.Text(Tr(L"Redes", L"Networks"), {16, y, 200, y + 20}, 11.5f, T.dim, 600);
    y += 23;
    if (!Y.wifiOn || Y.nets.empty()) {
        c.Text(!Y.wifi ? Tr(L"Nenhum adaptador Wi-Fi", L"No Wi-Fi adapter") : !Y.wifiOn ? Tr(L"O Wi-Fi está desativado", L"Wi-Fi is off") : Y.wifiDenied ? Tr(L"Ative a localização para ver as redes", L"Turn on location to see networks") : Tr(L"Buscando redes…", L"Looking for networks…"), {16, y, Q.p.w - 16, y + 34}, 13, T.dim);
    } else {
        const PCWSTR g[] = {L"\uE872", L"\uE872", L"\uE873", L"\uE874", L"\uE701"};
        auto faint = T.text;
        faint.a = .28f;
        for (size_t i = 0; i < Rows(Y.nets.size(), 9); i++, y += 36) {
            auto& n = Y.nets[i];
            Rect r = PageRow(c, y, g[n.bars], n.connected, n.ssid, [n] {
                if (!n.connected && n.profile.empty() && n.auth != AUTH_OTHER)
                    return AskKey(n);
                if (!n.connected)
                    Join(n);
                CloseControl();
            });
            if (n.bars < 4 && !g_hc.on)  // o sinal que falta aparece apagado
                c.Icon(L"\uE701", {15.5f, r.top + 4.5f, 40.5f, r.top + 29.5f}, 12.75f, n.connected ? C(0xFFFFFF, .4f) : faint);
            if (n.secure)
                c.Icon(L"\uE72E", {r.right - 34, r.top, r.right - 10, r.bottom}, 11.5f, T.dim);
        }
    }
    PageLink(c, Tr(L"Ajustes de Rede…", L"Network Settings…"), L"ms-settings:network-wifi");
}

// Anel com a carga: verde, ou vermelho quando está acabando.
static void BatteryRing(Canvas& c, float x, float y, int level) {
    auto col = Ink(level <= 20 ? C(0xFF3B30) : T.dark ? C(0x30D158) : C(0x34C759)), track = col;
    track.a = .24f;
    if (g_hc.on)
        track = T.gray;
    c.Arc(x, y, 9.5f, 1, track, 3.4f);
    c.Arc(x, y, 9.5f, std::max(level, 2) / 100.f, col, 3.4f);
}

static void PaintBluetooth(Canvas& c) {
    PageHead(c, L"Bluetooth", Y.bt ? Y.btOn : -1, ToggleBluetooth);
    float y = 60;
    c.Text(Tr(L"Dispositivos", L"Devices"), {16, y, 200, y + 20}, 11.5f, T.dim, 600);
    y += 23;
    if (!Y.btOn || Y.devices.empty())
        c.Text(Y.bt && Y.btOn ? Y.read & 1 << PART_DEVICES ? Tr(L"Nenhum dispositivo emparelhado", L"No paired devices") : Tr(L"Buscando dispositivos…", L"Looking for devices…")
               : Y.bt ? Tr(L"O Bluetooth está desativado", L"Bluetooth is off") : Tr(L"Nenhum adaptador Bluetooth", L"No Bluetooth adapter"),
               {16, y, Q.p.w - 16, y + 34}, 13, T.dim);
    else
        for (auto& d : Y.devices) {
            float right = d.battery >= 0 ? 74.f : d.on ? 76.f : 14.f;
            Rect r = PageRow(c, y, d.glyph, d.on, d.name, [] {
                CloseControl();
                Open(L"ms-settings:bluetooth");
            }, right);
            if (d.battery >= 0) {
                BatteryRing(c, r.right - 20, (r.top + r.bottom) / 2, d.battery);
                c.Right(std::to_wstring(d.battery) + L"%", {r.left, r.top, r.right - 38, r.bottom}, 12, d.battery <= 20 ? Ink(C(0xFF3B30)) : T.dim, 600);
            } else if (d.on) {
                c.Right(Tr(L"Conectado", L"Connected"), {r.left, r.top, r.right - 10, r.bottom}, 11, T.dim);
            }
            y += 36;
        }
    PageLink(c, Tr(L"Ajustes de Bluetooth…", L"Bluetooth Settings…"), L"ms-settings:bluetooth");
}

// O app de uma sessão de som, na lista de apps instalados ou pelo programa.
static AppPtr AudioAppOf(const AudioApp& a) {
    if (!a.aumid.empty())
        if (auto app = FindAumid(a.aumid))
            return app;
    return a.path.empty() ? nullptr : AppFromExe(a.path);
}

// Uma linha por app com som: o ícone liga e desliga o mudo, e o controle muda só o volume dele.
// Os sons do sistema ficam por último, os outros em ordem de nome.
static void PaintAudioApps(Canvas& c, float top) {
    struct Row {
        std::wstring name;
        AudioApp a;
        AppPtr app;
        bool system;
    };
    std::vector<Row> rows;
    for (auto& a : Y.apps) {
        Row r{L"", a, nullptr, a.path.empty() && a.aumid.empty()};
        r.app = AudioAppOf(a);
        if (r.app) {
            r.name = r.app->name;
        } else if (r.system) {
            r.name = Tr(L"Sons do Sistema", L"System Sounds");
        } else {
            r.name = PathFindFileNameW((a.path.empty() ? a.aumid : a.path).c_str());
            if (r.name.size() > 4 && Lower(r.name).ends_with(L".exe"))
                r.name.resize(r.name.size() - 4);
        }
        rows.push_back(std::move(r));
    }
    std::stable_sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
        if (a.system != b.system)
            return b.system;
        return CompareStringEx(LOCALE_NAME_USER_DEFAULT, LINGUISTIC_IGNORECASE, a.name.c_str(), -1, b.name.c_str(), -1, nullptr, nullptr, 0) == CSTR_LESS_THAN;
    });
    auto draw = [](Canvas& c, const std::vector<Row>& rows, float y) {
        Panel& p = Q.p;
        for (auto& r : rows) {
            const std::wstring key = AudioKey(r.a);
            Rect hit{12, y + 4, 48, y + 40}, icon{16, y + 8, 44, y + 36};
            p.Light(hit, 9, true);
            if (r.app) {
                AppTile(c, r.app, icon);
            } else {
                c.Plate(icon, 7, T.off);
                c.Icon(r.system ? L"\uE770" : L"\uECAA", icon, 15, T.text);
            }
            if (r.a.muted) {  // o selo de mudo, no canto do ícone
                c.Disc(42, y + 34, 8.5f, T.dark ? C(0x3A3F4A) : C(0xFFFFFF));
                c.Icon(L"\uE74F", {34, y + 26, 50, y + 42}, 10, T.text);
            }
            p.Add(hit, [key, mute = !r.a.muted] {
                SetAppSound(key, -1, mute);
                Q.p.Paint();
            });
            c.Text(r.name, {55, y + 2, p.w - 16, y + 22}, 12.5f, r.a.muted ? T.dim : T.text);
            Slider(c, p, {55, y + 23, p.w - 16, y + 39}, r.a.muted ? 0 : r.a.volume, L"", [key](float v) { SetAppSound(key, v, v > 0 ? 0 : -1); });
            y += kAppRow;
        }
    };
    if (rows.size() <= kAppRows) {
        draw(c, rows, top);
        return;
    }
    Q.p.Roll({0, top, Q.p.w, top + kAppRows * kAppRow}, Q.scroll, Q.limit, [rows = std::move(rows), top, draw](Canvas& c, float, float) {
        draw(c, rows, top - Q.scroll);
        return rows.size() * kAppRow;
    });
}

static void PaintSound(Canvas& c) {
    Q.limit = 0;
    PageHead(c, Tr(L"Som", L"Sound"), -1, nullptr);
    Slider(c, Q.p, {16, 66, Q.p.w - 16, 88}, B.muted ? 0 : std::max(0, B.volume) / 100.f, VolumeGlyph(), SetVolume);
    float y = 98;
    c.Text(Tr(L"Saída", L"Output"), {16, y, 200, y + 20}, 11.5f, T.dim, 600);
    y += 23;
    if (Y.outs.empty())
        c.Text(Tr(L"Nenhuma saída de áudio", L"No audio output"), {16, y, Q.p.w - 16, y + 34}, 13, T.dim);
    for (auto& o : Y.outs) {
        PageRow(c, y, L"\uE7F5", o.current, o.name, [id = o.id] {
            for (auto& i : Y.outs)
                i.current = i.id == id;
            Command(LANE_SOUND, 1 << PART_SOUND, [id] {
                com_ptr<IPolicyConfig_> pc;
                if (SUCCEEDED(CoCreateInstance(kPolicyConfig, nullptr, CLSCTX_ALL, __uuidof(IPolicyConfig_), pc.put_void())))
                    for (ERole r : {eConsole, eMultimedia, eCommunications})
                        pc->SetDefaultEndpoint(id.c_str(), r);
            });
            OnToggle();
        });
        y += 36;
    }
    if (!Y.apps.empty()) {
        if (Y.outs.empty())
            y += 36;  // a linha do aviso de que não há saída
        c.Text(Tr(L"Apps", L"Apps"), {16, y + 1, 200, y + 21}, 11.5f, T.dim, 600);
        PaintAudioApps(c, y + 23);
    }
    PageLink(c, Tr(L"Ajustes de Som…", L"Sound Settings…"), L"ms-settings:sound");
}

static void PaintBattery(Canvas& c) {
    SYSTEM_POWER_STATUS ps{};
    GetSystemPowerStatus(&ps);
    PageHead(c, Tr(L"Bateria", L"Battery"), -1, nullptr);
    c.Right(B.battery >= 0 ? std::to_wstring(B.battery) + L"%" : L"—", {0, 14, Q.p.w - 16, 42}, 14, T.dim, 600);
    Rect bar{16, 68, Q.p.w - 16, 78};
    c.Plate(bar, 5, T.off);
    float w = (bar.right - bar.left) * std::max(0, B.battery) / 100;
    c.Fill({bar.left, bar.top, bar.left + std::max(10.f, w), bar.bottom}, 5, Ink(B.battery <= 20 && !B.charging ? C(0xFF3B30) : C(0x34C759)));
    c.Text(std::wstring(Tr(L"Fonte de alimentação: ", L"Power source: ")) + (B.charging ? Tr(L"Adaptador", L"Power Adapter") : Tr(L"Bateria", L"Battery")), {16, 86, Q.p.w - 12, 108}, 13, T.text);
    std::wstring t = B.charging ? (B.battery >= 99 ? Tr(L"Totalmente carregada", L"Fully charged") : ps.BatteryFlag & 8 ? Tr(L"Carregando", L"Charging") : Tr(L"Conectada, sem carregar", L"Plugged in, not charging")) : Tr(L"Calculando o tempo restante…", L"Calculating time remaining…");
    if (!B.charging && ps.BatteryLifeTime != (DWORD)-1)
        t = FillIn(Tr(L"Restam {0} h {1} min", L"{0} h {1} min remaining"), std::to_wstring(ps.BatteryLifeTime / 3600), std::to_wstring(ps.BatteryLifeTime / 60 % 60));
    c.Text(t, {16, 107, Q.p.w - 12, 128}, 12, T.dim);
    PageLink(c, Tr(L"Ajustes de Bateria…", L"Battery Settings…"), L"ms-settings:batterysaver");
}



static D2D1_SIZE_F WeatherSize() {
    Weather v;
    {
        std::lock_guard l(g_weatherLock);
        v = g_weather;
    }
    size_t n = NextDays(v).size();
    return {332, !v.ok ? 134.f : 152 + n * 32.f};
}

static void PaintWeather(Canvas& c) {
    Panel& p = Q.p;
    Weather v;
    {
        std::lock_guard l(g_weatherLock);
        v = g_weather;
    }
    std::wstring name = !v.city.empty() ? v.city : !S.city.empty() ? S.city : Tr(L"Clima", L"Weather");
    c.Text(name, {18, 12, p.w - 18, 36}, 15, T.text, 700);
    if (!v.ok) {
        c.Text(Tr(L"Sem previsão no momento", L"No forecast right now"), {18, 44, p.w - 18, 68}, 13, T.dim);
    } else {
        const auto days = NextDays(v);
        SYSTEMTIME now;
        GetLocalTime(&now);
        c.Text(Degrees(v.temp), {17, 38, 120, 90}, 40, T.text, 300);
        DrawWeatherIcon(c, p.w - 40, 42, v.code, v.day, !T.dark);
        c.Right(WeatherText(v.code, v.day), {110, 44, p.w - 48, 64}, 13, T.text, 600);
        if (!days.empty() && DayKey(days[0].date) == DayKey(now))
            c.Right(std::wstring(Tr(L"Máx ", L"H ")) + Degrees(days[0].max) + Tr(L"  Mín ", L"  L ") + Degrees(days[0].min),
                    {110, 66, p.w - 18, 86}, 12, T.dim);
        c.HLine(14, p.w - 14, 96, T.line);
        float y = 102;
        for (auto& d : days) {
            std::wstring label = DayKey(d.date) == DayKey(now) ? std::wstring(Tr(L"Hoje", L"Today")) : Replace(DateText(d.date, L"ddd", L"ddd", L"ddd"), L".", L"");
            c.Text(label, {18, y, 68, y + 32}, 13, T.text, 500);
            DrawWeatherIcon(c, 70, y + 5, d.code, true, !T.dark);
            c.Text(WeatherText(d.code, true), {100, y, p.w - 94, y + 32}, 12, T.dim);
            c.Right(Degrees(d.min), {p.w - 94, y, p.w - 56, y + 32}, 13, T.dim);
            c.Right(Degrees(d.max), {p.w - 56, y, p.w - 18, y + 32}, 13, T.text, 600);
            y += 32;
        }
    }
    PageLink(c, Tr(L"Abrir o app Clima…", L"Open the Weather app…"), L"msnweather:");
}

static void PaintCalendar(Canvas& c) {
    Panel& p = Q.p;
    SYSTEMTIME now;
    GetLocalTime(&now);
    int m0 = now.wYear * 12 + now.wMonth - 1 + Q.month;
    SYSTEMTIME first{(WORD)(m0 / 12), (WORD)(m0 % 12 + 1), 0, 1, 12};
    FILETIME ft;
    SystemTimeToFileTime(&first, &ft);
    FileTimeToSystemTime(&ft, &first);
    c.Text(DateText(now, L"dddd", L"dddd", L"dddd"), {18, 13, p.w, 33}, 13, Ink(C(AccentColor())), 600);
    c.Text(DateText(now, L"d 'de' MMMM", L"MMMM d", L"d MMMM"), {18, 31, p.w, 58}, 20, T.text, 700);
    c.HLine(14, p.w - 14, 67, T.line);
    c.Text(DateText(first, L"MMMM 'de' yyyy", L"MMMM yyyy", L"MMMM yyyy"), {18, 75, p.w - 96, 99}, 13.5f, T.text, 600);
    const PCWSTR nav[] = {L"\uE76B", nullptr, L"\uE76C"};
    for (int i = 0; i < 3; i++) {
        Rect r{p.w - 92 + i * 27.f, 75, p.w - 66 + i * 27.f, 99};
        if (p.Hover(r))
            c.Plate(r, 7, T.hover, true);
        if (nav[i])
            c.Icon(nav[i], r, 11, T.text);
        else
            c.Dot((r.left + r.right) / 2, 87, 3.2f, T.text);
        p.Add(r, [i] {
            Q.month = i == 1 ? 0 : Q.month + i - 1;
            Q.p.Paint();
        });
    }
    const float x0 = 14, cw = (p.w - 28) / 7, y0 = 126, rh = 31;
    const int week = FirstWeekday();
    for (int i = 0; i < 7; i++)
        c.Center(WeekdayLetter((i + week) % 7), {x0 + i * cw, 104, x0 + (i + 1) * cw, 124}, 11, T.dim, 600);
    int off = (first.wDayOfWeek - week + 7) % 7, n = DaysIn(first.wYear, first.wMonth), prev = DaysIn(first.wMonth == 1 ? first.wYear - 1 : first.wYear, (first.wMonth + 10) % 12 + 1);
    for (int i = 0; i < 42; i++) {
        int d = i - off + 1;
        bool in = d >= 1 && d <= n, today = in && !Q.month && d == now.wDay;
        int column = i % 7, row = i / 7;
        Rect r{x0 + column * cw, y0 + row * rh, x0 + (column + 1) * cw, y0 + (row + 1) * rh};
        if (today)
            c.Dot((r.left + r.right) / 2, (r.top + r.bottom) / 2, 13.5f, g_hc.on ? C(AccentColor()) : C(0xFF3B30));
        int weekday = (i + week) % 7;
        auto col = today ? OnAccent() : !in ? (g_hc.on ? T.gray : D2D1_COLOR_F{T.text.r, T.text.g, T.text.b, .25f}) : weekday == 0 || weekday == 6 ? T.dim : T.text;
        c.Center(std::to_wstring(in ? d : d < 1 ? prev + d : d - n), {r.left, r.top - 1, r.right, r.bottom}, 13, col, today ? 700 : 400);
    }
    c.HLine(14, p.w - 14, p.h - 45, T.line);
    Rect r{8, p.h - 39, p.w - 8, p.h - 8};
    if (p.Hover(r))
        c.Fill(r, 9, C(AccentColor()));
    c.Text(Tr(L"Mostrar Notificações…", L"Show Notifications…"), {18, r.top, r.right - 8, r.bottom}, 13, p.Hover(r) ? OnAccent() : T.text);
    p.Add(r, [] {
        CloseControl();
        SendChord({VK_LWIN, 'N'});
    });
}

static void ToggleControl(int page, int from) {
    if (Q.p.Open() && !SameScreen(Q.p.at, g_at))  // aberto em outra tela: vem para esta
        CloseControl();
    else if (Q.p.Open() ? Q.from == from : Q.closedFrom == from && Q.closedOn == g_at.name && GetTickCount64() - Q.closedAt < 300) {
        CloseControl();
        return;
    }
    ClosePopup();
    CloseStart();
    IslandYield(true);
    if (Q.p.Open() && Q.page == PAGE_WIFIKEY)
        LeaveKey();
    bool open = Q.p.Open();
    Q.page = page;
    Q.from = from;
    Q.sub = false;
    Q.month = 0;
    Q.scroll = Q.limit = 0;
    Q.p.paint = [](Canvas& c) {
        switch (Q.page) {
            case PAGE_WIFI:
                return PaintWifi(c);
            case PAGE_WIFIKEY:
                return PaintWifiKey(c);
            case PAGE_BLUETOOTH:
                return PaintBluetooth(c);
            case PAGE_SOUND:
                return PaintSound(c);
            case PAGE_BATTERY:
                return PaintBattery(c);
            case PAGE_CALENDAR:
                return PaintCalendar(c);
            case PAGE_WEATHER:
                return PaintWeather(c);
        }
        PaintMain(c);
    };
    Q.p.wheel = [](float d) {
        // Rodas de alta resolução e touchpads mandam frações de passo.
        static float turn = 0;
        if (Q.page == PAGE_CALENDAR) {
            if (turn += d; fabsf(turn) >= 1) {
                Q.month -= turn > 0 ? 1 : -1;
                turn = 0;
            }
        } else if (Q.page == PAGE_SOUND && Q.limit > 0 && Inside(Q.p.roll.view, Q.p.mx, Q.p.my)) {
            Q.scroll = std::clamp(Q.scroll - d * kAppRow, 0.f, Q.limit);
            Q.p.Scrolled();
        } else if (Q.page == PAGE_MAIN || Q.page == PAGE_SOUND)
            SetVolume(std::max(0, B.volume) / 100.f + d * .02f);
    };
    PlaceControl();
    if (open)
        Q.p.Paint();
    else
        Q.mouse = SetWindowsHookExW(WH_MOUSE_LL, ControlMouseHook, g_inst, 0);
    PaintBar();
    ArmPanelTimer();
    RefreshSystem(page == PAGE_WIFI);
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: janelas, forma e conteúdo
//
// São duas janelas, como no Dock: uma que só desenha, sem receber o mouse, e outra do
// tamanho da cápsula, para os cliques; assim a área em volta não rouba cliques dos apps. A
// forma muda por molas do compositor, que acompanham a taxa da tela. O conteúdo de cada
// estado é desenhado já no tamanho final, em uma camada própria, que aparece e some por
// transparência: o texto nunca é esticado.

constexpr float kIslandIdle = 96, kIslandEvent = 292, kIslandCard = 348, kIslandCardH = 136;
constexpr float kNoteTall = 200;  // o maior cartão de notificações, em DIP
constexpr float kIslandTop = 3;  // o mesmo respiro dos itens da barra
constexpr int kBars = 5;         // barras da onda

// Mola do compositor com amortecimento menor que 1. Segue w0 = 1/período e aparece na tela
// cerca de 13,5 ms depois do comando (medido). Saber onde ela está e a que velocidade é o
// que permite trocar o destino no meio do movimento sem tranco.
constexpr double kSpringPeriod = .06, kSpringLag = 13.5;

struct Spring {
    float from = 0, to = 0, v0 = 0, damping = .8f;
    double start = 0;  // ms; 0: parada em `to`

    void At(double ms, float& x, float& v) const {
        x = to;
        v = 0;
        double t = (ms - start - kSpringLag) / 1000;
        if (start <= 0 || t > 2)
            return;
        t = std::max(t, 0.);
        double w0 = 1 / kSpringPeriod, z = damping, wd = w0 * sqrt(1 - z * z);
        double a = from - to, b = (v0 + z * w0 * a) / wd, e = exp(-z * w0 * t), co = cos(wd * t), se = sin(wd * t);
        x = (float)(to + e * (a * co + b * se));
        v = (float)(e * (-z * w0 * (a * co + b * se) - a * wd * se + b * wd * co));
    }
};

struct IslandLayer {
    wuc::SpriteVisual vis{nullptr};
    Surface surf;
    wuc::SpriteVisual bars[kBars]{nullptr, nullptr, nullptr, nullptr, nullptr};
    bool hasBars = false;
    bool secret = false;  // desenhou o conteúdo de uma notificação
    Rect rect{};  // onde está, em pixels da janela
};

struct Isle {
    HWND win{}, input{};
    wucd::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr}, body{nullptr};
    wuc::ShapeVisual back{nullptr};
    wuc::CompositionRoundedRectangleGeometry geo{nullptr};
    wuc::CompositionSpriteShape shape{nullptr};
    wuc::CompositionPropertySet anim{nullptr};  // o tamanho animado; o resto sai dele
    IslandLayer layers[2];
    int front = 0, waving = -1;
    std::wstring key;  // o que está na camada da frente
    IslandView view = IslandView::Hidden;
    D2D1_SIZE_F size{};  // o tamanho pedido à mola
    Spring w, h;
    int W = 0, H = 0, top = 0;  // janela e topo da cápsula, em pixels
    POINT pos{};                // canto da janela na tela
    RECT hit{};                 // área da janela do mouse, em pixels da tela
    std::vector<Region> regs;   // áreas clicáveis, em DIP dentro do conteúdo
    int hot = -1;
    bool dragging = false;
} I;

// A música mostrada. Sobrevive à recriação da interface.
struct IslandTrack {
    std::wstring title, artist, source;
    std::shared_ptr<IconImage> art;
    D2D1_COLOR_F tint{1, 1, 1, .9f};
} g_track;

std::mutex g_islandLock;
std::optional<SysState> g_islandRead;
std::atomic<bool> g_islandAsked;

// Lê a mídia na fila dela e, antes, revê os avisos: a sessão atual pode ser outra.
static void IslandMediaRefresh() {
    if (!IslandOn() || g_islandAsked.exchange(true))
        return;
    Job(LANE_MEDIA, [] {
        g_islandAsked = false;
        SysState s;
        try {
            g_calls.watchMedia(true);
            g_calls.read[PART_MEDIA](s);
        } catch (const winrt::hresult_canceled&) {
            return;
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Mídia da ilha: %08X", (int)e.code());  // nunca o título
        }
        {
            std::lock_guard l(g_islandLock);
            g_islandRead = std::move(s);
        }
        PostMessageW(g_ctl, WM_APP_ISLAND, 0, 0);
    });
}

// Cor da onda: a mais viva da capa, clareada para se ver sobre o preto.
static D2D1_COLOR_F ArtTint(const IconImage* im) {
    double r = 0, g = 0, b = 0, n = 0;
    if (im)
        for (size_t i = 0; i < im->px.size(); i += 7) {
            UINT32 p = im->px[i];
            int R = p >> 16 & 255, G_ = p >> 8 & 255, B_ = p & 255;
            int most = std::max({R, G_, B_}), chroma = most - std::min({R, G_, B_});
            double k = chroma > 40 ? (double)chroma * chroma : 0;
            r += R * k;
            g += G_ * k;
            b += B_ * k;
            n += k;
        }
    if (n <= 0)
        return C(0xFFFFFF, .9f);
    double most = std::max({r, g, b}) / n;
    float k = (float)(1 / std::max(most, 1.)), white = .28f;
    return {(float)(r / n) * k * (1 - white) + white, (float)(g / n) * k * (1 - white) + white, (float)(b / n) * k * (1 - white) + white, 1};
}

static std::wstring SingleLine(std::wstring s) {
    if (s.size() > 200)
        s.resize(200);
    for (auto& ch : s)
        if (ch < 32)
            ch = L' ';
    return s;
}

// Uma leitura chegou: guarda a faixa e diz à fila o que está acontecendo.
static void IslandMedia(SysState& s) {
    bool has = s.media || (s.session && s.playing);
    if (has) {
        g_track.title = SingleLine(s.title);
        g_track.artist = SingleLine(s.artist);
        if (g_track.title.empty()) {  // sem título, vale o nome do app
            AppPtr a = s.source.empty() ? nullptr : FindAumid(s.source);
            g_track.title = a ? a->name : Tr(L"Mídia em reprodução", L"Now Playing");
        }
        g_track.source = s.source;
        if (g_track.art != s.art)
            g_track.tint = ArtTint(s.art.get());
        g_track.art = s.art;
    }
    g_island.Media(has, has && s.playing, GetTickCount64());
}

// Texto na direção dele: um título em árabe ou hebraico começa pela direita, mas continua
// alinhado à esquerda como o resto.
static void IslandText(Canvas& c, const std::wstring& s, Rect r, float size, D2D1_COLOR_F col, int weight, bool wrap = false) {
    bool rtl = false;
    for (WCHAR ch : s) {
        WORD type = 0;
        GetStringTypeW(CT_CTYPE2, &ch, 1, &type);
        if (type == C2_LEFTTORIGHT || type == C2_RIGHTTOLEFT) {
            rtl = type == C2_RIGHTTOLEFT;
            break;
        }
    }
    com_ptr<IDWriteTextLayout> l;
    if ((!rtl && !wrap) || FAILED(G->dw->CreateTextLayout(s.c_str(), (UINT32)s.size(), G->Format(size, weight, false), r.right - r.left, r.bottom - r.top, l.put())))
        return c.Text(s, r, size, col, weight);
    if (rtl)
        l->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
    l->SetTextAlignment(rtl ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);  // à esquerda nos dois sentidos
    l->SetParagraphAlignment(wrap ? DWRITE_PARAGRAPH_ALIGNMENT_NEAR : DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    if (wrap)  // o que não couber na última linha termina em reticências
        l->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
    c.dc->DrawTextLayout({r.left, r.top}, l.get(), c.Brush(col).get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
}

// A ilha é preta, e o que vai nela é branco em vários tons. Com um tema de contraste ela é da
// cor de fundo do sistema: os textos passam à cor do texto, e os blocos, a contornos.
static D2D1_COLOR_F Lit(float a) { return Ink(C(0xFFFFFF, a)); }

static void IslandArt(Canvas& c, Rect r, float radius) {
    if (g_track.art) {
        c.Clip(r, radius, [&] { DrawBitmap(c, *g_track.art, r, true); });
        return;
    }
    c.Plate(r, radius, C(0xFFFFFF, .14f));
    c.Icon(L"\uE8D6", r, (r.right - r.left) * .5f, Lit(.8f));
}

// Onde a onda fica em cada estado, em DIP dentro do conteúdo.
static Rect IslandWaveArea(IslandView v, D2D1_SIZE_F size) {
    float w = kBars * 2.4f + (kBars - 1) * 1.8f;
    if (v == IslandView::Card)
        return {size.width - 20 - w, 24, size.width - 20, 40};
    float h = std::min(14.f, size.height - 10);
    return {size.width - 11 - w, (size.height - h) / 2, size.width - 11, (size.height + h) / 2};
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: o cartão das notificações e as perguntas

struct NoteText {
    std::wstring head, title, text;
    ~NoteText() {
        Wipe(title);
        Wipe(text);
    }
};

static std::wstring NoteCount(int n) { return std::to_wstring(n) + Tr(L" notificações", L" notifications"); }

static bool NoteBare(const NoteCard& c) { return c.title.empty() && c.text.empty(); }

// O que o cartão escreve. Sem o conteúdo (escondido pela opção), sobra o app.
static std::wstring NoteName(const NoteCard& c) { return c.app.empty() ? std::wstring(Tr(L"Notificação", L"Notification")) : c.app; }

static NoteText NoteWords(const NoteCard& c, int same) {
    if (NoteBare(c))
        return {L"", NoteName(c), same > 1 ? NoteCount(same) : std::wstring(Tr(L"Nova notificação", L"New notification"))};
    return {NoteName(c), c.title.empty() ? c.text : c.title, c.title.empty() ? L"" : c.text};
}

// Uma notificação só, ou várias de um app com o conteúdo escondido: linhas iguais não dizem nada.
static bool NoteAlone(const NoteCards& cards) {
    return cards.size() == 1 || (OneApp(cards) && std::all_of(cards.begin(), cards.end(), [](auto& c) { return NoteBare(*c); }));
}

static D2D1_SIZE_F NoteSize(const IslandEvent& e) {
    if (NoteAlone(e.cards)) {
        NoteText w = NoteWords(*e.cards.front(), (int)e.cards.size());
        if (w.head.empty())
            return {kIslandCard, 64};
        int lines = w.text.empty() ? 0 : TextWidth(w.text, 12.5f) > kIslandCard - 76 ? 2 : 1;
        return {kIslandCard, lines ? 56.f + lines * 17 : 64};
    }
    auto rows = NoteRows(e.cards);
    return {kIslandCard, 34.f + rows.size() * 42 + (NoteMore(e.cards, rows) ? 28 : 8)};
}

static float PromptTextHeight(const std::wstring& s) {
    return Canvas{nullptr}.Wrap(s, {0, 0, kIslandCard - 36, 100}, 12.5f, {}, 400, false);
}

static D2D1_SIZE_F PromptSize(const IslandEvent& e) { return {kIslandCard, std::min(kNoteTall, ceilf(PromptTextHeight(e.text)) + 98)}; }

static void NoteOpen(uint32_t id);
static void IslandOpenPlayer();
static void NoteDismiss(uint32_t id);
static void NoteCenter();

static void NoteIcon(Canvas& c, const NoteCard& n, Rect r) {
    if (n.entry)
        if (auto& icon = n.entry->small ? n.entry->small : n.entry->icon) {
            DrawBitmap(c, *icon, r);
            return;
        }
    float x = (r.left + r.right) / 2, y = (r.top + r.bottom) / 2, radius = (r.right - r.left) / 2;
    c.Disc(x, y, radius, C(0xFFFFFF, .14f));
    c.Icon(L"\uEA8F", r, radius, Lit(.92f));
}

// O botão de dispensar. Vem antes da área que abre o app, para vencer no clique.
static void NoteClose(Canvas& c, float x, float y, uint32_t id) {
    bool hot = I.hot == (int)I.regs.size();
    c.Disc(x, y, 10, C(0xFFFFFF, hot ? .30f : .12f), hot);
    c.Icon(L"\uE711", {x - 10, y - 10, x + 10, y + 10}, 9, hot && g_hc.on ? OnAccent() : Lit(hot ? .96f : .70f));
    I.regs.push_back({{x - 12, y - 12, x + 12, y + 12}, [id] { NoteDismiss(id); }, {}, {}});
}

static void DrawNotes(Canvas& c, const IslandEvent& e, D2D1_SIZE_F size) {
    const float W = size.width, H = size.height;
    const D2D1_COLOR_F white = Lit(.96f), soft = Lit(.62f);
    if (NoteAlone(e.cards)) {
        const NoteCard& n = *e.cards.front();
        NoteText w = NoteWords(n, (int)e.cards.size());
        NoteIcon(c, n, {14, 14, 50, 50});
        if (w.head.empty()) {
            IslandText(c, w.title, {62, 12, W - 40, 33}, 13.5f, white, 600);
            IslandText(c, w.text, {62, 33, W - 16, 52}, 12.5f, soft, 400);
        } else if (w.text.empty()) {
            IslandText(c, w.head, {62, 11, W - 40, 29}, 11.5f, soft, 600);
            IslandText(c, w.title, {62, 31, W - 16, 52}, 13.5f, white, 600);
        } else {
            IslandText(c, w.head, {62, 8, W - 40, 26}, 11.5f, soft, 600);
            IslandText(c, w.title, {62, 26, W - 16, 46}, 13.5f, white, 600);
            IslandText(c, w.text, {62, 47, W - 14, H - 6}, 12.5f, Lit(.74f), 400, true);
        }
        NoteClose(c, W - 22, 20, n.id);
        I.regs.push_back({{0, 0, W, H}, [id = n.id] { NoteOpen(id); }, {}, {}});
        return;
    }
    const bool one = OneApp(e.cards);
    auto rows = NoteRows(e.cards);
    const std::wstring& app = e.cards.front()->app;
    IslandText(c, (one && !app.empty() ? app + L"  ·  " : std::wstring()) + NoteCount((int)e.cards.size()), {17, 9, W - 16, 29}, 12, soft, 600);
    float y = 34;
    for (auto& r : rows) {
        NoteText w = NoteWords(*r.card, r.same);
        // O botão de dispensar e a linha, nesta ordem.
        if (I.hot == (int)I.regs.size() || I.hot == (int)I.regs.size() + 1)
            c.Plate({8, y, W - 8, y + 40}, 12, C(0xFFFFFF, .10f), true);
        NoteClose(c, W - 24, y + 20, r.card->id);
        I.regs.push_back({{8, y, W - 8, y + 40}, [id = r.card->id] { NoteOpen(id); }, {}, {}});
        NoteIcon(c, *r.card, {16, y + 8, 40, y + 32});
        float right = W - 42;
        if (r.same > 1 && !NoteBare(*r.card)) {
            Rect pill{right - 24, y + 4, right - 2, y + 20};
            c.Plate(pill, 8, C(0xFFFFFF, .18f));
            c.Center(std::to_wstring(r.same), {pill.left, pill.top - 1, pill.right, pill.bottom}, 11, white, 600);
            right = pill.left - 4;
        }
        std::wstring title = !one && !w.head.empty() && !r.card->app.empty() ? w.head + L"  ·  " + w.title : w.title;
        float top = w.text.empty() ? y + 10 : y + 2;  // sem texto, o título fica no meio da linha
        IslandText(c, title, {49, top, right, top + 19}, 13, white, 600);
        IslandText(c, w.text, {49, y + 20, W - 42, y + 38}, 12, soft, 400);
        Wipe(title);
        y += 42;
    }
    if (int more = NoteMore(e.cards, rows)) {
        Rect r{16, y, W - 16, y + 22};
        std::wstring s = FillIn(Tr(L"Mais {0} na central de notificações", L"{0} more in the notification center"), std::to_wstring(more));
        c.Center(s, r, 12, C(AccentLink(), I.hot == (int)I.regs.size() ? 1.f : .85f), 600);
        I.regs.push_back({r, [] { NoteCenter(); }, {}, {}});
    }
}

// Uma pergunta: o que vai acontecer, escrito por inteiro, e dois botões.
static void DrawPrompt(Canvas& c, const IslandEvent& e, D2D1_SIZE_F size) {
    const float W = size.width, H = size.height;
    const D2D1_COLOR_F white = Lit(.96f);
    c.Disc(31, 27, 15, C(0xFFFFFF, .14f));
    c.Icon(e.glyph, {16, 12, 46, 42}, 15, white);
    IslandText(c, e.title, {56, 15, W - 16, 40}, 14, white, 600);
    // 18,2 e não 18: assim nenhuma letra cai no meio de um pixel a 150%, onde o arredondamento varia.
    IslandText(c, e.text, {18.2f, 48, W - 17.8f, H - 46}, 12.5f, Lit(.74f), 400, true);
    // `main`: o botão que faz o que a pergunta propõe, na cor de destaque.
    auto button = [&](float right, PCWSTR label, bool main, const std::function<void()>& click) {
        Rect r{right - TextWidth(label, 12.5f, 600) - 30, H - 42, right, H - 14};
        if (main)
            c.Fill(r, 14, C(AccentColor()));
        else
            c.Plate(r, 14, C(0xFFFFFF, .17f));
        if (I.hot == (int)I.regs.size()) {
            if (g_hc.on)
                c.Plate(r, 14, {}, !main);
            else
                c.Fill(r, 14, C(0xFFFFFF, .14f));
        }
        c.Center(label, {r.left, r.top - 1, r.right, r.bottom}, 12.5f, main && g_hc.on ? OnAccent() : white, 600);
        I.regs.push_back({r, click, {}, {}});
        return r.left - 8;
    };
    float left = button(W - 14, e.ok, true, e.act);
    button(left, e.no, false, e.refuse);
}

static D2D1_SIZE_F IslandSize(IslandView v) {
    float h = std::max(18.f, S.barHeight - 6.f);
    switch (v) {
        case IslandView::Idle:
            return {kIslandIdle, h};
        case IslandView::Compact:
            return {kIslandCompact, h};
        case IslandView::Event:
            if (g_island.now && !g_island.now->cards.empty())
                return NoteSize(*g_island.now);
            if (g_island.now && g_island.now->ok)
                return PromptSize(*g_island.now);
            return {kIslandEvent, std::max(56.f, h + 30)};
        case IslandView::Card:
            return {kIslandCard, kIslandCardH};
        default:
            return {h * 2.2f, h};
    }
}

static void DragIndicator(float x);
static void NoticeBattery(const std::vector<std::pair<GUID, int>>& found);

// Um aviso do sistema: ícone, duas linhas e, à direita, a bateria ou um botão.
static void DrawNotice(Canvas& c, const IslandEvent& e, D2D1_SIZE_F size) {
    const float W = size.width, H = size.height, mid = H / 2;
    const D2D1_COLOR_F white = Lit(.96f), soft = Lit(.62f), red = Ink(C(0xFF453A));
    c.Disc(31, mid, 17, e.warn ? C(0xFF453A, .24f) : C(0xFFFFFF, .14f));
    c.Icon(e.glyph, {14, mid - 17, 48, mid + 17}, 17, e.warn ? red : e.dim ? soft : white);
    float right = W - 16;
    if (e.act) {
        Rect r{W - 72, mid - 13, W - 15, mid + 13};
        c.Plate(r, 13, C(0xFFFFFF, I.hot == (int)I.regs.size() ? .30f : .17f), I.hot == (int)I.regs.size());
        c.Center(Tr(L"Abrir", L"Open"), {r.left, r.top - 1, r.right, r.bottom}, 12.5f, white, 600);
        I.regs.push_back({r, e.act, {}, {}});
        right = r.left - 8;
    } else if (e.level >= 0) {
        BatteryRing(c, W - 29, mid, e.level);
        c.Right(std::to_wstring(e.level) + L"%", {W - 100, 0, W - 46, H - 1}, 13, e.level <= 20 ? red : soft, 600);
        right = W - 92;
    }
    if (e.text.empty()) {
        IslandText(c, e.title, {58, 0, right, H - 1}, 13.5f, white, 600);
        return;
    }
    IslandText(c, e.title, {58, mid - 19, right, mid + 1}, 13.5f, white, 600);
    IslandText(c, e.text, {58, mid - 1, right, mid + 18}, 12, soft, 400);
}

static void DrawIsland(Canvas& c, IslandView v, D2D1_SIZE_F size) {
    const float W = size.width, H = size.height;
    const D2D1_COLOR_F white = Lit(.96f), soft = Lit(.62f);
    auto add = [&](Rect r, std::function<void()> click, std::function<void(float)> drag = {}) {
        I.regs.push_back({r, std::move(click), std::move(drag), {}});
    };
    if (v == IslandView::Compact) {
        float a = H - 8;
        IslandArt(c, {6, 4, 6 + a, 4 + a}, a * .28f);
    } else if (v == IslandView::Event && g_island.now && !g_island.now->cards.empty()) {
        DrawNotes(c, *g_island.now, size);
    } else if (v == IslandView::Event && g_island.now && g_island.now->ok) {
        DrawPrompt(c, *g_island.now, size);
    } else if (v == IslandView::Event && g_island.now && g_island.now->glyph) {
        DrawNotice(c, *g_island.now, size);
    } else if (v == IslandView::Event) {  // o indicador de volume ou de brilho
        bool bright = g_island.now && g_island.now->group == L"brightness";
        int level = bright ? g_brightShown : B.muted ? 0 : std::max(0, B.volume);
        c.Icon(bright ? L"\uE706" : VolumeGlyph(), {14, 0, 46, H}, 20, white);
        Rect r{56, H / 2 - 3, W - 70, H / 2 + 3};
        c.Plate(r, 3, C(0xFFFFFF, .24f));
        if (level)
            c.Fill({r.left, r.top, r.left + std::max(6.f, (r.right - r.left) * level / 100), r.bottom}, 3, white);
        bool muted = !bright && (B.muted || B.volume < 0);
        c.Right(muted ? std::wstring(Tr(L"Mudo", L"Muted")) : std::to_wstring(level), {W - 66, 0, W - 18, H - 1}, muted ? 12.5f : 13.5f, muted ? soft : white, 600);
        add({r.left, 0, r.right, H}, {}, bright ? DragIndicator : [](float x) { SetVolume(x); });
    } else if (v == IslandView::Card) {
        IslandArt(c, {18, 18, 74, 74}, 12);
        float right = IslandWaveArea(v, size).left - 10;
        IslandText(c, g_track.title, {86, g_track.artist.empty() ? 32.f : 23.f, right, g_track.artist.empty() ? 60.f : 46.f}, 15, white, 600);
        if (!g_track.artist.empty())
            IslandText(c, g_track.artist, {86, 46, W - 20, 68}, 13, soft, 400);
        const PCWSTR glyphs[] = {L"\uEB9E", g_island.playing ? L"\uE769" : L"\uE768", L"\uEB9D"};  // os da Central
        for (int i = 0; i < 3; i++) {
            float cx = W / 2 + (i - 1) * 64.f, cy = 106;
            Rect r{cx - 24, cy - 20, cx + 24, cy + 20};
            const bool over = I.hot == (int)I.regs.size();
            if (over)
                c.Disc(cx, cy, 20, C(0xFFFFFF, .14f), true);
            c.Icon(glyphs[i], r, i == 1 ? 24.f : 19.f, over && g_hc.on ? OnAccent() : white);
            add(r, [i] {
                if (i == 1) {  // mostra na hora; a confirmação vem com o aviso do Windows
                    g_island.Media(true, !g_island.playing, GetTickCount64());
                    IslandUpdate(true);
                }
                MediaCommand(i);
            });
        }
        add({0, 0, W, H}, [] { IslandOpenPlayer(); });  // depois dos botões: fora deles, leva ao app
    }
}

// A onda é animada pelo compositor: nenhum quadro passa pelo processo do mod. Ela só se
// move com música tocando, à vista e com a tela ligada.
static void IslandWave() {
    bool shown = I.view == IslandView::Compact || I.view == IslandView::Card;
    bool on = shown && g_island.media && g_island.playing && !g_screenOff && !ReduceMotion();
    int want = on ? I.front : -1;
    if (want == I.waving)
        return;
    auto rest = [](IslandLayer& l) {
        const float still[] = {.45f, .8f, 1, .65f, .4f};
        for (int i = 0; i < kBars; i++) {
            l.bars[i].StopAnimation(L"Scale.Y");
            l.bars[i].Scale({1, g_island.playing ? still[i] : .18f, 1});
        }
    };
    if (I.waving >= 0)
        rest(I.layers[I.waving]);
    I.waving = want;
    if (want < 0)
        return;
    const float beat[kBars][3] = {{.35f, 1, .55f}, {.8f, .3f, .95f}, {1, .5f, .3f}, {.5f, .9f, .4f}, {.3f, .65f, 1}};
    const int period[kBars] = {1050, 900, 1200, 980, 1120};
    for (int i = 0; i < kBars; i++) {
        auto a = G->comp.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(0, beat[i][0]);
        a.InsertKeyFrame(.33f, beat[i][1]);
        a.InsertKeyFrame(.66f, beat[i][2]);
        a.InsertKeyFrame(1, beat[i][0]);
        a.Duration(std::chrono::milliseconds(period[i]));
        a.IterationBehavior(wuc::AnimationIterationBehavior::Forever);
        I.layers[want].bars[i].StartAnimation(L"Scale.Y", a);
    }
}

static void IslandFade(wuc::Visual const& v, float to, int ms, int delay = 0) {
    if (ReduceMotion()) {
        v.StopAnimation(L"Opacity");
        v.Opacity(to);
        return;
    }
    auto a = G->comp.CreateScalarKeyFrameAnimation();
    a.InsertKeyFrame(1, to);
    a.Duration(std::chrono::milliseconds(ms));
    a.DelayTime(std::chrono::milliseconds(delay));
    v.StartAnimation(L"Opacity", a);
}

// Desenha o estado na camada da frente e acerta as barras da onda.
static void IslandPaint(IslandView v) {
    IslandLayer& l = I.layers[I.front];
    D2D1_SIZE_F size = IslandSize(v);
    // Largura com a mesma paridade da janela, para o conteúdo cair em pixels inteiros.
    int pw = (int)(size.width * g_scale + .5f), ph = (int)(size.height * g_scale + .5f);
    pw += (I.W - pw) & 1;
    D2D1_SIZE_F dip{pw / g_scale, ph / g_scale};
    int x = (I.W - pw) / 2, y = I.top;
    I.regs.clear();
    l.surf.Draw(pw, ph, g_scale, [&](Canvas& c) { DrawIsland(c, v, dip); });
    l.secret = v == IslandView::Event && g_island.now && !g_island.now->cards.empty();
    l.vis.Offset({(float)x, (float)y, 0});
    l.vis.Size({(float)pw, (float)ph});
    l.rect = {(float)x, (float)y, (float)(x + pw), (float)(y + ph)};
    bool bars = v == IslandView::Compact || v == IslandView::Card;
    Rect area = bars ? IslandWaveArea(v, dip) : Rect{};
    l.hasBars = bars;
    float bw = std::max(1.f, floorf(2.4f * g_scale)), step = (area.right - area.left - 2.4f) / (kBars - 1) * g_scale;
    float bh = (area.bottom - area.top) * g_scale;
    const D2D1_COLOR_F tint = Ink(g_track.tint);
    auto brush = G->comp.CreateColorBrush({255, (BYTE)(tint.r * 255 + .001f), (BYTE)(tint.g * 255 + .001f), (BYTE)(tint.b * 255 + .001f)});
    const float still[] = {.45f, .8f, 1, .65f, .4f};
    for (int i = 0; i < kBars; i++) {
        auto& b = l.bars[i];
        b.IsVisible(bars);
        b.Brush(brush);
        b.Size({bw, bh});
        b.Offset({floorf(area.left * g_scale + i * step), floorf(area.top * g_scale), 0});
        b.CenterPoint({bw / 2, bh / 2, 0});
        if (I.waving != I.front)
            b.Scale({1, g_island.playing ? still[i] : .18f, 1});
    }
}

// Identifica o conteúdo: quando muda, o novo aparece enquanto o antigo some.
static std::wstring IslandKey(IslandView v) {
    switch (v) {
        case IslandView::Idle:
            return L"idle";
        case IslandView::Compact:
            return L"compact\n" + g_track.title + L"\n" + g_track.artist;
        case IslandView::Event: {
            std::wstring key = L"event\n" + (g_island.now ? g_island.now->group + L"\n" + g_island.now->title + L"\n" + g_island.now->text : L"");
            if (g_island.now)
                for (auto& n : g_island.now->cards)  // pelos números: o texto não fica guardado aqui
                    key += L" " + std::to_wstring(n->id);
            return key;
        }
        case IslandView::Card:
            return L"card\n" + g_track.title + L"\n" + g_track.artist;
        default:
            return L"";
    }
}

// Coloca a janela do mouse do tamanho que a cápsula tem agora. Devolve se ela já parou.
static bool IslandHitArea() {
    float w, vw, h, vh;
    double now = Millis();
    I.w.At(now, w, vw);
    I.h.At(now, h, vh);
    bool settled = fabsf(w - I.w.to) < .6f && fabsf(h - I.h.to) < .6f && fabsf(vw) < 12 && fabsf(vh) < 12;
    if (settled)
        w = I.w.to, h = I.h.to;
    bool show = I.view != IslandView::Hidden;
    int pw = (int)(w + .5f), ph = (int)(h + .5f);
    RECT r{I.pos.x + (I.W - pw) / 2, I.pos.y + I.top, 0, 0};
    r.right = r.left + pw;
    r.bottom = r.top + ph;
    if (!EqualRect(&r, &I.hit)) {
        I.hit = r;
        SetWindowPos(I.input, nullptr, r.left, r.top, pw, ph, SWP_NOZORDER | SWP_NOACTIVATE);
        int round = std::min(ph, (int)(52 * g_scale));  // os cantos também deixam o clique passar
        SetWindowRgn(I.input, CreateRoundRectRgn(0, 0, pw + 1, ph + 1, round, round), FALSE);
    }
    if (show != !!IsWindowVisible(I.input))
        ShowWindow(I.input, show ? SW_SHOWNOACTIVATE : SW_HIDE);
    return settled;
}

// Muda o tamanho da cápsula. Com movimento, o comando da mola é o último trabalho: o
// compositor só o recebe quando a thread volta ao laço de mensagens.
static void IslandShape(D2D1_SIZE_F size, bool animate) {
    float tw = floorf(size.width * g_scale + .5f), th = floorf(size.height * g_scale + .5f);
    I.size = size;
    float radius = 26 * g_scale;
    double now = Millis();
    float w, vw, h, vh;
    I.w.At(now, w, vw);
    I.h.At(now, h, vh);
    if (!animate) {
        I.w = {tw, tw, 0, .8f, 0};
        I.h = {th, th, 0, .8f, 0};
        I.anim.StopAnimation(L"Size");
        I.anim.InsertVector2(L"Size", {tw, th});
        for (PCWSTR p : {L"Size", L"Offset", L"CornerRadius"})
            I.geo.StopAnimation(p);
        float r = std::min(th / 2, radius);
        I.geo.Size({tw, th});
        I.geo.Offset({(I.W - tw) / 2, (float)I.top});
        I.geo.CornerRadius({r, r});
        return;
    }
    // Crescendo, um leve quique; encolhendo, quase sem.
    float damping = tw * th > w * h ? .78f : .92f;
    I.w = {w, tw, vw, damping, now};
    I.h = {h, th, vh, damping, now};
    auto follow = [&](PCWSTR property, PCWSTR formula) {
        auto e = G->comp.CreateExpressionAnimation(formula);
        e.SetReferenceParameter(L"a", I.anim);
        e.SetScalarParameter(L"w", (float)I.W);
        e.SetScalarParameter(L"t", (float)I.top);
        e.SetScalarParameter(L"r", radius);
        I.geo.StartAnimation(property, e);
    };
    follow(L"Size", L"a.Size");
    follow(L"Offset", L"Vector2((w - a.Size.X) * 0.5, t)");
    follow(L"CornerRadius", L"Vector2(Min(a.Size.Y * 0.5, r), Min(a.Size.Y * 0.5, r))");
    auto spring = G->comp.CreateSpringVector2Animation();
    spring.DampingRatio(damping);
    spring.Period(std::chrono::milliseconds((int)(kSpringPeriod * 1000)));
    spring.FinalValue(winrt::Windows::Foundation::Numerics::float2{tw, th});
    spring.InitialVelocity({vw, vh});
    I.anim.StartAnimation(L"Size", spring);
}

static void IslandTimer() {
    ULONGLONG t = GetTickCount64(), due = g_island.Due(t);
    if (due)
        SetTimer(g_ctl, TIMER_ISLAND, (UINT)std::max<ULONGLONG>(due - t, 10), nullptr);
    else
        KillTimer(g_ctl, TIMER_ISLAND);
}

// O desenho de uma notificação que saiu da tela é apagado, para não ficar na memória.
static void IslandWipe() {
    KillTimer(g_ctl, TIMER_NOTE_WIPE);
    for (auto& l : I.layers)
        if (l.secret && (I.view == IslandView::Hidden || &l != &I.layers[I.front])) {
            l.surf.Draw(1, 1, 1, [](Canvas&) {});
            l.secret = false;
        }
}

static HWND StartWindow();

// Leva a ilha ao estado que a fila pede agora. `repaint`: o conteúdo do estado mudou.
static void IslandUpdate(bool repaint) {
    ULONGLONG t = GetTickCount64();
    g_island.Advance(t);
    IslandTimer();
    if (!I.win)
        return;
    IslandView v = g_fullscreen || g_locked ? IslandView::Hidden : g_island.View(t, S.islandAlways);
    std::wstring key = IslandKey(v);
    bool moved = v != I.view, swapped = key != I.key;
    D2D1_SIZE_F size = IslandSize(v);  // um aviso pode ser maior que o outro
    bool resized = v != IslandView::Hidden && (size.width != I.size.width || size.height != I.size.height);
    if (!moved && (v == IslandView::Hidden || (!swapped && !repaint))) {
        IslandWave();
        return;
    }
    IslandView before = I.view;
    I.view = v;
    // Sem movimento quando a tela cheia ou o bloqueio escondem a ilha.
    bool animate = !ReduceMotion() && !g_fullscreen && !g_locked;
    if (moved)
        I.hot = -1;
    if (v == IslandView::Hidden) {
        g_island.hover = false;  // some de baixo do mouse, sem aviso de que ele saiu
        I.regs.clear();
        I.key.clear();
        IslandWave();
        if (!animate) {
            I.root.StopAnimation(L"Opacity");
            I.root.Opacity(0);
            IslandShape(IslandSize(v), false);
            ShowWindow(I.win, SW_HIDE);
            IslandHitArea();
            IslandWipe();
            return;
        }
        SetTimer(g_ctl, TIMER_NOTE_WIPE, 500, nullptr);
        IslandFade(I.root, 0, 160, 40);
        IslandShape(IslandSize(v), true);
        IslandHitArea();
        SetTimer(g_ctl, TIMER_ISLAND_SHAPE, USER_TIMER_MINIMUM, nullptr);
        return;
    }
    if (before == IslandView::Hidden) {
        // Nasce pequena no lugar e cresce; o conteúdo antigo não aparece junto.
        if (!IsWindowVisible(I.win))
            IslandShape(IslandSize(IslandView::Hidden), false);
        for (auto& l : I.layers) {
            l.vis.StopAnimation(L"Opacity");
            l.vis.Opacity(0);
        }
    }
    if (swapped) {
        IslandLayer& old = I.layers[I.front];
        I.front ^= 1;
        I.waving = I.waving == I.front ? -1 : I.waving;
        for (auto& b : I.layers[I.front].bars)
            b.StopAnimation(L"Scale.Y");
        I.key = key;
        IslandPaint(v);
        IslandLayer& next = I.layers[I.front];
        if (animate) {
            next.vis.StopAnimation(L"Opacity");
            next.vis.Opacity(0);
            IslandFade(next.vis, 1, 170, moved ? 50 : 0);
            IslandFade(old.vis, 0, 90);
        } else {
            for (auto* l : {&next, &old}) {
                l->vis.StopAnimation(L"Opacity");
                l->vis.Opacity(l == &next ? 1.f : 0.f);
            }
        }
    } else {
        IslandPaint(v);
        if (I.waving == I.front && !g_island.playing)
            IslandWave();
    }
    IslandWave();
    if (before == IslandView::Hidden) {
        // Só se ergue ao surgir: um menu ou painel aberto continua por cima.
        ShowWindow(I.win, SW_SHOWNOACTIVATE);
        SetWindowPos(I.win, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        SetWindowPos(I.input, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        for (HWND above : {StartWindow(), Q.p.win.hwnd, g_alert.win.hwnd, P.win.hwnd})  // o cartão alto não os cobre
            if (above)
                SetWindowPos(above, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    if (std::any_of(std::begin(I.layers), std::end(I.layers), [](auto& l) { return l.secret; }))
        SetTimer(g_ctl, TIMER_NOTE_WIPE, 500, nullptr);  // depois que o antigo sumir
    if (animate)
        IslandFade(I.root, 1, 120);
    else {
        I.root.StopAnimation(L"Opacity");
        I.root.Opacity(1);
    }
    if (moved || resized) {
        IslandShape(IslandSize(v), animate);
        if (!IslandHitArea())
            SetTimer(g_ctl, TIMER_ISLAND_SHAPE, USER_TIMER_MINIMUM, nullptr);
    }
}

// Enquanto a mola se move, a janela do mouse acompanha.
static void IslandFollow() {
    if (!I.win || !IslandHitArea())
        return;
    KillTimer(g_ctl, TIMER_ISLAND_SHAPE);
    if (I.view == IslandView::Hidden)
        ShowWindow(I.win, SW_HIDE);
}

// O indicador com a barra: volume (`volume`) ou brilho (`brightness`).
static bool Indicating(PCWSTR group) {
    return g_island.now && g_island.now->group == group;
}

// Uma ação da pessoa: o indicador aparece, ou só se atualiza se já estiver à mostra.
static void IslandIndicator(PCWSTR group) {
    IslandEvent e;
    e.kind = Notice::User;
    e.group = group;
    e.ms = 1600;
    g_island.Publish(std::move(e), GetTickCount64());
    IslandUpdate(true);
}
static void IslandVolume() { IslandIndicator(L"volume"); }

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: os avisos do sistema, das regras para a tela

// Com a tela cheia ou a sessão bloqueada, o que é passageiro se perde; o alerta de bateria
// fraca espera a ilha voltar.
std::optional<IslandEvent> g_heldLow;
bool g_btWatching;
std::atomic<bool> g_linkAsked;

static void LinkRefresh() {
    if (!IslandOn() || !S.islandConnections || g_linkAsked.exchange(true))
        return;
    Job(LANE_WIFI, [] {
        g_linkAsked = false;
        WifiLink l;
        if (g_calls.link(l))
            NewsLater([l] { g_rules.Link(l, GetTickCount64()); });
    });
}

// Leva o que as regras decidiram para a fila e marca a próxima hora de olhar.
static void NoticeFlush() {
    ULONGLONG t = GetTickCount64();
    g_rules.showBt = S.islandBluetooth;
    g_rules.showPower = S.islandPower;
    g_rules.showOther = S.islandConnections;
    g_rules.Advance(t);
    bool changed = false;
    for (auto& [group, about] : g_rules.retract) {
        changed |= g_island.Remove([&](const IslandEvent& e) { return NoticeRules::Matches(e, group, about); }, t);
        if (g_heldLow && NoticeRules::Matches(*g_heldLow, group, about))
            g_heldLow.reset();
    }
    g_rules.retract.clear();
    for (auto& e : g_rules.out) {
        if (!IslandOn())
            break;
        if (Q.p.Open() && (e.group == L"wifi" || e.group == L"output"))
            continue;  // a Central já mostra a rede e a saída, e quase sempre foi ela quem trocou
        if (!g_fullscreen && !g_locked) {
            g_island.Publish(std::move(e), t);
            changed = true;
        } else if (e.kind == Notice::Alert) {
            g_heldLow = std::move(e);
        }
    }
    g_rules.out.clear();
    if (g_rules.readLink) {
        g_rules.readLink = false;
        LinkRefresh();
    }
    bool ask = false;
    for (auto& group : g_rules.DueAsks(t)) {
        if (g_island.Find(group))
            ask = true;
        else
            g_rules.StopAsking(group);  // o aviso já saiu: a carga não o traz de volta
    }
    if (ask)
        Job(LANE_DEVICES, [] {
            auto found = g_calls.batteries();
            NewsLater([found] { NoticeBattery(found); });
        });
    if (changed)
        IslandUpdate(true);
    if (ULONGLONG due = g_rules.Due(t))
        SetTimer(g_ctl, TIMER_NOTICE, (UINT)std::max<ULONGLONG>(due - t, 10), nullptr);
    else
        KillTimer(g_ctl, TIMER_NOTICE);
}

// A carga chegou: completa o aviso do aparelho, se ele ainda estiver aberto ou na fila.
static void NoticeBattery(const std::vector<std::pair<GUID, int>>& found) {
    std::map<std::wstring, int> levels;  // cada aparelho pode informar em vários nós
    for (auto& [id, level] : found) {
        std::wstring about = GuidText(id);
        if (about.empty())
            continue;
        auto [i, fresh] = levels.try_emplace(about, level);
        if (!fresh)
            i->second = std::min(i->second, level);
    }
    bool changed = false;
    auto apply = [&](IslandEvent& e) {
        auto i = levels.find(e.about);
        if (!e.group.starts_with(L"bt:") || e.dim || i == levels.end() || e.level == i->second)
            return;
        e.level = i->second;
        g_island.Keep(&e, GetTickCount64() + 2500);  // tempo para ler o anel
        changed = true;
    };
    if (g_island.now)
        apply(*g_island.now);
    for (auto& w : g_island.waiting)
        apply(w);
    if (changed)
        IslandUpdate(true);
}

static void RunNews() {
    std::vector<std::function<void()>> news;
    {
        std::lock_guard l(g_newsLock);
        news.swap(g_news);
    }
    for (auto& f : news)
        f();
    NoticeFlush();
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: notificações
//
// `NotificationChanged` não funciona sem pacote. O sinal é a janela de aviso do Windows
// aparecendo (ou mudando de altura, com outra já na tela): só então a lista é lida, e de
// novo a cada segundo enquanto ela estiver à vista. Com a janela escondida, nada acorda.
// Com o Não Perturbe o Windows não a mostra, e a ilha também não.

enum { INVITE_NONE, INVITE_SEEN, INVITE_YES, INVITE_NO };

NoteRules g_notes;
bool g_noteWatching, g_noteDue;
unsigned g_noteTurn;  // muda ao ligar e desligar: uma leitura antiga não vale
std::atomic<bool> g_noteAsked;
bool g_noteHidden;  // a ilha estava escondida (tela cheia ou bloqueada)
bool g_noteOk, g_noteQuiet;  // o que a última leitura disse
struct Handled {             // avisos em que a pessoa já agiu pela ilha
    std::vector<uint64_t> marks;
    ULONGLONG until;
};
std::vector<Handled> g_handled;

static void Launch(const std::wstring& what, PCWSTR verb);
static void FlightEnd();

// A opção manda; em "perguntar uma vez", vale a resposta dada no convite. Assim o convite
// nunca apaga o que foi escolhido nas opções.
static bool NotesOn() { return IslandOn() && (S.notes == L"on" || (S.notes == L"invite" && S.invite == INVITE_YES)); }

static DWORD NoteMs() {
    ULONG seconds = 5;  // a acessibilidade do Windows deixa a pessoa pedir mais tempo
    SystemParametersInfoW(SPI_GETMESSAGEDURATION, 0, &seconds, 0);
    return (DWORD)std::clamp<ULONGLONG>(seconds * 1000ull + 2000, 7000, 30000);
}

static void NotesArrived(const NoteList& list, unsigned turn);

// O número no Dock só precisa de quem mandou cada notificação: nada do que ela diz é lido.
static void BadgeNotes(const NoteList& list) {
    if (list.access == NoteList::Failed)
        return;
    std::map<uint32_t, std::wstring> now;
    if (list.access == NoteList::Allowed)
        for (auto& i : list.items) {
            auto old = g_noteApps.find(i.id);
            now[i.id] = old != g_noteApps.end() ? old->second : i.aumid;
        }
    if (now == g_noteApps)
        return;
    g_noteApps = std::move(now);
    BadgeApply();
}

// Uma leitura só para a contagem: não anuncia nada na ilha nem marca nada como visto.
static void BadgeRefresh() {
    static std::atomic<bool> asked;
    if (!S.badges || !D.win.hwnd || !g_noteWatching || g_fullscreen || g_locked || g_screenOff || asked.exchange(true))
        return;
    std::set<uint32_t> known;
    for (auto& [id, app] : g_noteApps)
        known.insert(id);
    Job(LANE_NOTE, [known, turn = g_noteTurn] {
        asked = false;
        auto list = std::make_shared<NoteList>(g_calls.notes(known, false, false, false));
        NewsLater([list, turn] {
            if (turn == g_noteTurn && NotesOn())
                BadgeNotes(*list);
        });
    });
}

static void BadgeForget() {
    if (g_noteApps.empty())
        return;
    g_noteApps.clear();
    BadgeApply();
}

static void NoteRefresh() {
    if (!NotesOn() || g_noteAsked.exchange(true))
        return;
    // A permissão só é pedida na primeira leitura depois de ligar.
    Job(LANE_NOTE, [known = g_notes.seen, ask = g_notes.baseline, content = !S.hideContent, marks = S.hideToast, turn = g_noteTurn] {
        g_noteAsked = false;
        auto list = std::make_shared<NoteList>(g_calls.notes(known, ask, content, marks));
        NewsLater([list, turn] { NotesArrived(*list, turn); });
    });
}

// Várias mensagens seguidas do sistema viram uma leitura só.
static void NoteSignal() {
    if (g_noteWatching && !g_noteDue) {
        g_noteDue = true;
        SetTimer(g_ctl, TIMER_NOTE, 40, nullptr);
    }
}

static void ToastWindow(HWND h, bool visible) {
    if (!g_noteWatching)
        return;
    if (visible) {
        g_toasts.insert(h);
        SetTimer(g_ctl, TIMER_NOTE_AGAIN, 1000, nullptr);
        NoteSignal();
    } else if (g_toasts.erase(h) && g_toasts.empty()) {
        KillTimer(g_ctl, TIMER_NOTE_AGAIN);
        ToastMoveOff();
    }
}

static void NoteAgain() {
    std::erase_if(g_toasts, [](HWND h) { return !IsWindowVisible(h) || IsCloaked(h); });
    if (!g_toasts.empty())
        return NoteRefresh();
    KillTimer(g_ctl, TIMER_NOTE_AGAIN);
    ToastMoveOff();
}

static void NoteRemove(PCWSTR group) {
    if (g_island.Remove([group](const IslandEvent& e) { return e.group == group; }, GetTickCount64()))
        IslandUpdate(true);
}

// A pessoa agiu neste aviso: o do Windows, se estiver escondido, não precisa voltar.
static void NoteHandled(uint32_t id) {
    ULONGLONG t = GetTickCount64();
    std::erase_if(g_handled, [t](const Handled& h) { return t >= h.until; });
    if (g_island.now)
        for (auto& n : g_island.now->cards)
            if (n->id == id && !n->marks.empty())
                g_handled.push_back({n->marks, t + 60000});
}

// A ilha está mostrando agora o aviso com estes textos? É o que a DLL pergunta antes de
// esconder o do Windows, e de novo enquanto o mantém escondido.
static bool VeilConfirm(const Veil::Ask& a, ULONGLONG t) {
    if (a.magic != Veil::kMagic || a.protocol != Veil::kProtocol || a.build != Veil::Build() || a.count > Veil::kMax)
        return false;
    if (!S.hideToast || !g_noteWatching || !g_noteOk || g_noteQuiet || g_fullscreen || g_locked || g_screenOff)
        return false;
    auto same = [&](const std::vector<uint64_t>& marks) {
        return !marks.empty() && std::all_of(marks.begin(), marks.end(), [&](uint64_t m) { return std::find(a.hash, a.hash + a.count, m) != a.hash + a.count; });
    };
    if (std::any_of(g_handled.begin(), g_handled.end(), [&](const Handled& h) { return t < h.until && same(h.marks); }))
        return true;
    // Só o que está à vista: a ilha na tela, sem painel aberto por cima dela.
    if (I.view != IslandView::Event || !g_island.now || !IsWindowVisible(I.win) || StartOpen() || Q.p.Open() || g_alert.Open())
        return false;
    const NoteCards& cards = g_island.now->cards;
    if (cards.empty())
        return false;
    if (NoteAlone(cards))
        return std::any_of(cards.begin(), cards.end(), [&](auto& c) { return same(c->marks); });
    auto rows = NoteRows(cards);
    return std::any_of(rows.begin(), rows.end(), [&](auto& r) { return same(r.card->marks); });
}

static void NoteDismiss(uint32_t id) {
    NoteHandled(id);
    Job(LANE_NOTE, [id] { g_calls.removeNote(id); });
    g_island.DropCards([id](const NoteCard& c) { return c.id == id; }, GetTickCount64());
    IslandUpdate(true);
    if (g_noteApps.erase(id))
        BadgeApply();
}

// Abre o app. A notificação sai da ilha, mas continua na central do Windows.
static void NoteOpen(uint32_t id) {
    if (!g_island.now)
        return;
    for (auto& n : g_island.now->cards)
        if (n->id == id) {
            NoteHandled(id);
            if (n->entry)
                Launch(n->entry->parse, nullptr);
            else  // sem identidade, não há o que abrir: a central mostra o aviso
                SendChord({VK_LWIN, 'N'});
            g_island.DropCards([id](const NoteCard& c) { return c.id == id; }, GetTickCount64());
            IslandUpdate(true);
            return;
        }
}

static void NoteCenter() {
    SendChord({VK_LWIN, 'N'});
    NoteRemove(L"note");
}

// Sem permissão: explica uma vez e deixa os avisos do Windows como estão.
static void NoteDenied() {
    if (Wh_GetIntValue(L"noteDeniedTold", 0) || g_fullscreen || g_locked || g_screenOff || !I.win)
        return;
    IslandEvent e;
    e.kind = Notice::Notification;
    e.group = L"denied";
    e.glyph = L"\uEA8F";
    e.title = Tr(L"Sem acesso às notificações", L"No access to notifications");
    e.text = Tr(L"O Windows não deixa o MacUI lê-las. Os avisos do Windows continuam como antes. A permissão fica em Configurações > Privacidade e segurança > Notificações.",
                L"Windows does not let MacUI read them. Windows notifications work as before. The permission is in Settings > Privacy & security > Notifications.");
    e.ok = Tr(L"Abrir Ajustes", L"Open Settings");
    e.no = Tr(L"Fechar", L"Close");
    e.act = [] {
        Launch(L"ms-settings:privacy-notifications", nullptr);
        NoteRemove(L"denied");
    };
    e.refuse = [] { NoteRemove(L"denied"); };
    e.ms = 30000;
    g_island.Publish(std::move(e), GetTickCount64());
    Wh_SetIntValue(L"noteDeniedTold", 1);
    IslandUpdate(true);
}

// Os ícones que ainda não foram carregados chegam depois do texto.
static void NoteIcons(const NoteCards& cards) {
    for (auto& n : cards)
        if (n->entry && !n->entry->icon && !n->entry->small)
            Job(LANE_NOTE, [app = n->entry, copy = *n->entry] {
                auto icon = LoadAppIcon(copy, 128);
                NewsLater([app, icon] {
                    app->small = icon;
                    IslandUpdate(true);
                });
            });
}

static void NotesArrived(const NoteList& list, unsigned turn) {
    if (turn != g_noteTurn || !NotesOn())
        return;
    if (list.access == NoteList::Allowed && Wh_GetIntValue(L"noteDeniedTold", 0)) {
        Wh_SetIntValue(L"noteDeniedTold", 0);  // permitido: se um dia for negado, explica de novo
        NoteRemove(L"denied");
    }
    g_noteOk = list.access == NoteList::Allowed;
    g_noteQuiet = list.quiet;
    BadgeNotes(list);
    ULONGLONG t = GetTickCount64();
    std::vector<uint32_t> gone;
    auto fresh = g_notes.Take(list, g_fullscreen || g_locked || g_screenOff, t, gone);
    if (list.access == NoteList::Denied)
        return NoteDenied();
    bool changed = !gone.empty() && g_island.DropCards([&](const NoteCard& c) { return std::find(gone.begin(), gone.end(), c.id) != gone.end(); }, t);
    if (!fresh.empty()) {
        IslandEvent e;
        e.kind = Notice::Notification;
        e.group = L"note";
        for (auto i = fresh.rbegin(); i != fresh.rend(); ++i) {
            auto n = std::make_shared<NoteCard>();
            n->id = i->id;
            n->aumid = i->aumid;
            n->marks = i->marks;
            n->entry = i->aumid.empty() ? nullptr : FindAumid(i->aumid);
            n->app = !i->app.empty() ? i->app : n->entry ? n->entry->name : std::wstring();
            if (!S.hideContent) {
                n->title = i->title;
                n->text = i->text;
            }
            e.cards.push_back(std::move(n));
        }
        NoteCards added = e.cards;
        e.ms = NoteMs() + (added.size() > 1 || g_island.Find(L"note") ? 2000 : 0);
        g_island.Publish(std::move(e), t);
        NoteIcons(added);
        changed = true;
    }
    if (changed)
        IslandUpdate(true);
}

// Liga ou desliga conforme a opção e o convite, e desfaz o que não vale mais.
static void NotesApply() {
    const bool on = NotesOn();
    // A DLL, dentro do ShellExperienceHost, só consegue perguntar com a opção ligada.
    if (g_ctl)
        ChangeWindowMessageFilterEx(g_ctl, WM_COPYDATA, on && S.hideToast ? MSGFLT_ALLOW : MSGFLT_RESET, nullptr);
    if (S.notes != L"invite" || !IslandOn())
        NoteRemove(L"invite");
    if (S.hideContent && g_island.DropCards([](const NoteCard& c) { return !NoteBare(c); }, GetTickCount64()))
        IslandUpdate(true);
    if (on == g_noteWatching)
        return;
    g_noteWatching = on;
    g_noteTurn++;
    g_noteAsked = g_noteDue = g_noteOk = false;
    g_handled.clear();
    g_notes = {};  // o que já existe ao ligar não é notícia
    g_toasts.clear();
    BadgeForget();
    KillTimer(g_ctl, TIMER_NOTE);
    KillTimer(g_ctl, TIMER_NOTE_AGAIN);
    g_calls.watchToasts(on);
    if (on) {
        NoteRefresh();
    } else {
        NoteRemove(L"note");
        NoteRemove(L"denied");
    }
}

static void NotesStop() {
    if (g_noteWatching)
        g_calls.watchToasts(false);
    g_noteWatching = g_noteDue = g_noteOk = false;
    g_handled.clear();
    g_noteAsked = false;
    g_noteTurn++;
    g_notes = {};
    g_toasts.clear();
    BadgeForget();
    if (g_ctl)
        for (UINT id : {TIMER_NOTE, TIMER_NOTE_AGAIN, TIMER_INVITE})
            KillTimer(g_ctl, id);
    g_island.Remove([](const IslandEvent& e) { return e.kind == Notice::Notification; }, GetTickCount64());
}

// Algo pode ter chegado sem ser visto: a próxima leitura só anota.
static void NotesAbsorb() {
    if (!g_noteWatching)
        return;
    g_notes.baseline = true;
    g_noteAsked = false;
    NoteRefresh();
}

static void InviteSave(int answer) {
    S.invite = answer;
    Wh_SetIntValue(L"noteInvite", answer);
}

static void InviteAnswer(int answer) {
    InviteSave(answer);
    NoteRemove(L"invite");
    NotesApply();
}

// O convite, uma única vez: só quando há alguém olhando.
static void NoteInvite() {
    if (S.notes != L"invite" || S.invite != INVITE_NONE || !IslandOn() || !I.win || g_fullscreen || g_locked || g_screenOff || GetTickCount64() < g_inviteFrom ||
        StartOpen() || Q.p.Open() || g_alert.Open() || g_island.now || g_island.expanded || !g_calls.present())
        return;
    IslandEvent e;
    e.kind = Notice::Notification;
    e.group = L"invite";
    e.glyph = L"\uEA8F";
    e.title = Tr(L"Notificações na ilha", L"Notifications in the island");
    e.text = Tr(L"Para mostrá-las aqui, o MacUI passa a ler o app, o título e o texto das notificações do Windows. Nada é guardado nem sai do computador. Dá para mudar nas opções do mod.",
                L"To show them here, MacUI will read the app, title and text of your Windows notifications. Nothing is stored or leaves the computer. You can change this in the mod settings.");
    e.ok = Tr(L"Ativar", L"Turn On");
    e.no = Tr(L"Agora não", L"Not Now");
    e.act = [] { InviteAnswer(INVITE_YES); };
    e.refuse = [] { InviteAnswer(INVITE_NO); };
    e.ms = 30000;
    g_island.Publish(std::move(e), GetTickCount64());
    IslandUpdate(true);
    SetTimer(g_ctl, TIMER_INVITE, 5000, nullptr);
}

// Ficou alguns segundos à vista: conta como visto, mesmo sem resposta. Coberto pelo volume
// ou outro aviso, olha de novo depois.
static void InviteShown() {
    const bool shown = I.view == IslandView::Event && g_island.now && g_island.now->group == L"invite";
    if (!shown && g_island.Find(L"invite"))
        return;
    KillTimer(g_ctl, TIMER_INVITE);
    if (shown && S.invite == INVITE_NONE)
        InviteSave(INVITE_SEEN);
}

static void NoticeSleep() {
    g_rules.Sleep();
    NoticeFlush();
}

static void NoticeWake() {
    ULONGLONG t = GetTickCount64();
    g_rules.Wake(t);
    g_notes.quietUntil = t + kWakeQuiet;
    NotesAbsorb();
    NoticeFlush();
}

// A tela cheia ou o bloqueio começaram ou acabaram. Antes de IslandUpdate.
static void NoticeVisibility() {
    ULONGLONG t = GetTickCount64();
    // Também é chamada a cada troca de janela: o que interessa é a volta da tela cheia ou bloqueada.
    const bool back = g_noteHidden && !g_fullscreen && !g_locked;
    g_noteHidden = g_fullscreen || g_locked;
    if (g_fullscreen || g_locked) {
        g_island.Remove([](const IslandEvent& e) {
            if (e.kind == Notice::Alert)
                g_heldLow = e;
            return e.kind != Notice::User;
        }, t);
    } else {
        if (g_heldLow) {
            if (IslandOn() && !g_rules.plugged)
                g_island.Publish(std::move(*g_heldLow), t);
            g_heldLow.reset();
        }
        if (back)
            NotesAbsorb();  // o que chegou na tela cheia ou bloqueada fica só na central
    }
}

static void OutputSeen() {
    AudioEnd o;
    if (IslandOn() && S.islandConnections && g_calls.output(o))
        g_rules.Output(o, GetTickCount64());
}

// Liga e desliga as vigias conforme as opções, e anota o estado atual como ponto de partida.
static void SensesApply() {
    ULONGLONG t = GetTickCount64();
    g_rules.Power(B.battery, B.charging, t);
    g_rules.Radio(B.bt);
    bool bt = IslandOn() && S.islandBluetooth;
    if (bt != g_btWatching) {
        g_btWatching = bt;
        Job(LANE_BT, [bt] { g_calls.watchDevices(bt); });
        if (!bt)
            g_rules.ends.clear(), g_rules.devs.clear();
    }
    if (IslandOn() && S.islandConnections) {
        OutputSeen();
        LinkRefresh();
    } else {
        g_rules.haveOutput = g_rules.haveLink = false;
        g_rules.drives.clear();
    }
    NotesApply();
    NoticeFlush();
}

// Depois de StopWorkers, como o resto de StopNotices.
static void SensesStop() {
    if (g_ctl)
        KillTimer(g_ctl, TIMER_NOTICE);
    NotesStop();
    g_btWatching = false;
    try {
        g_calls.watchDevices(false);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Vigia do Bluetooth: %08X", (int)e.code());
    }
    std::lock_guard l(g_newsLock);
    g_news.clear();
    g_linkAsked = false;
    g_rules = {};
    g_heldLow.reset();
}

// Uma unidade apareceu ou saiu. `mask`: um bit por letra.
static void VolumesChanged(DWORD mask, bool arrived) {
    if (!IslandOn() || !S.islandConnections)
        return;
    for (int i = 0; i < 26; i++) {
        if (!(mask >> i & 1))
            continue;
        wchar_t letter = (wchar_t)(L'A' + i);
        if (!arrived) {
            g_rules.DriveOut(letter, GetTickCount64());
        } else {
            Job(LANE_DRIVE, [letter] {
                std::wstring label;
                if (g_calls.drive(letter, label))
                    NewsLater([letter, label] { g_rules.DriveIn(letter, label, GetTickCount64()); });
            });
        }
    }
    NoticeFlush();
}

// Os avisos do sistema passam por aqui, vindos de Publish. Mudança de volume feita por
// outro app não abre nada: só atualiza o indicador que já estiver aberto.
static void IslandNews(unsigned news) {
    if (news & (NEWS_VOLUME | NEWS_OUTPUT) && I.view == IslandView::Event && Indicating(L"volume"))
        IslandUpdate(true);
    if (news & NEWS_POWER)
        g_rules.Power(B.battery, B.charging, GetTickCount64());
    if (news & NEWS_BLUETOOTH)
        g_rules.Radio(B.bt);
    if (news & NEWS_OUTPUT)
        OutputSeen();
    if (news & NEWS_NETWORK)
        LinkRefresh();
    if (news & (NEWS_POWER | NEWS_BLUETOOTH | NEWS_OUTPUT))
        NoticeFlush();
}

// Um painel ou menu vai abrir: o cartão fecha, e o indicador também se for a Central.
static void IslandYield(bool volumeToo) {
    bool indicator = volumeToo && (Indicating(L"volume") || Indicating(L"brightness"));
    if (!g_island.expanded && !indicator)
        return;
    ULONGLONG t = GetTickCount64();
    if (indicator)
        g_island.Dismiss(t);
    g_island.Expand(false, t);
    KillTimer(g_ctl, TIMER_ISLAND_HOVER);
    IslandUpdate(false);
}

// O mouse parado sobre a ilha abre o cartão; saindo, ele fecha.
static void IslandHoverTimer() {
    KillTimer(g_ctl, TIMER_ISLAND_HOVER);
    ULONGLONG t = GetTickCount64();
    if (g_island.hover && I.view == IslandView::Compact)
        g_island.Expand(true, t);
    else if (!g_island.hover && g_island.expanded)
        g_island.Expand(false, t);
    else
        return;
    IslandUpdate(false);
}

// Ponto do mouse em DIP dentro do conteúdo.
static D2D1_POINT_2F IslandPoint(LPARAM l) {
    const Rect& r = I.layers[I.front].rect;
    return {(I.hit.left + GET_X_LPARAM(l) - I.pos.x - r.left) / g_scale, (I.hit.top + GET_Y_LPARAM(l) - I.pos.y - r.top) / g_scale};
}

static int IslandHit(D2D1_POINT_2F p) {
    for (int i = 0; i < (int)I.regs.size(); i++)
        if (Inside(I.regs[i].r, p.x, p.y))
            return i;
    return -1;
}

static LRESULT IslandProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            D2D1_POINT_2F p = IslandPoint(l);
            if (I.dragging) {
                if (!I.regs.empty() && I.regs[0].drag) {
                    const Rect& r = I.regs[0].r;
                    I.regs[0].drag(std::clamp((p.x - r.left) / (r.right - r.left), 0.f, 1.f));
                }
                return 0;
            }
            if (!g_island.hover) {
                g_island.Hover(true, GetTickCount64());
                IslandTimer();
                KillTimer(g_ctl, TIMER_ISLAND_HOVER);
                if (I.view == IslandView::Compact)
                    SetTimer(g_ctl, TIMER_ISLAND_HOVER, 450, nullptr);
            }
            if (int i = IslandHit(p); i != I.hot) {
                I.hot = i;
                if (I.view != IslandView::Compact)
                    IslandUpdate(true);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (I.dragging)
                return 0;
            g_island.Hover(false, GetTickCount64());
            IslandTimer();
            KillTimer(g_ctl, TIMER_ISLAND_HOVER);
            if (g_island.expanded)
                SetTimer(g_ctl, TIMER_ISLAND_HOVER, 350, nullptr);
            if (I.hot >= 0) {
                I.hot = -1;
                if (I.view != IslandView::Compact)
                    IslandUpdate(true);
            }
            return 0;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            D2D1_POINT_2F p = IslandPoint(l);
            int i = IslandHit(p);
            if (i >= 0 && I.regs[i].drag) {
                I.dragging = true;
                SetCapture(h);
                const Rect& r = I.regs[i].r;
                I.regs[i].drag(std::clamp((p.x - r.left) / (r.right - r.left), 0.f, 1.f));
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (I.dragging) {
                I.dragging = false;
                ReleaseCapture();
                return 0;
            }
            ULONGLONG t = GetTickCount64();
            if (I.view == IslandView::Compact) {  // o cartão abre com o mouse parado; o clique vai ao app
                RunLater(IslandOpenPlayer);
            } else if (I.view == IslandView::Event && g_island.now && (!g_island.now->cards.empty() || g_island.now->ok)) {
                if (int i = IslandHit(IslandPoint(l)); i >= 0 && I.regs[i].click)
                    RunLater(I.regs[i].click);
            } else if (I.view == IslandView::Event) {
                if (int i = IslandHit(IslandPoint(l)); i >= 0 && I.regs[i].click)
                    RunLater(I.regs[i].click);  // o botão do aviso
                g_island.Dismiss(t);            // tira o aviso da frente do app
                IslandUpdate(false);
            } else if (int i = IslandHit(IslandPoint(l)); i >= 0 && I.regs[i].click) {
                RunLater(I.regs[i].click);
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            I.dragging = false;
            return 0;
        case WM_MOUSEWHEEL:
            if (I.view == IslandView::Event && Indicating(L"volume"))
                SetVolume(std::max(0, B.volume) / 100.f + GET_WHEEL_DELTA_WPARAM(w) / 120.f * .02f);
            else if (I.view == IslandView::Event && Indicating(L"brightness"))
                DragIndicator(g_brightShown / 100.f + GET_WHEEL_DELTA_WPARAM(w) / 120.f * .02f);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void IslandTheme() {
    if (!I.shape)
        return;
    // Preta nos dois modos; com um tema de contraste, o fundo dele com o contorno do texto.
    I.shape.FillBrush(G->comp.CreateColorBrush(Opaque(g_hc.on ? g_hc.window.load() : 0)));
    // Sobre um fundo escuro, um fio claro separa o preto do que está atrás.
    I.shape.StrokeBrush(G->comp.CreateColorBrush(g_hc.on ? Opaque(g_hc.text) : winrt::Windows::UI::Color{(BYTE)(T.dark ? 40 : 22), 255, 255, 255}));
}

static void CreateIsland() {
    if (!IslandOn())
        return;
    int monW = g_mon.right - g_mon.left;
    I.top = (int)(kIslandTop * g_scale + .5f);
    I.W = (int)((kIslandCard + 40) * g_scale);
    I.W += (monW - I.W) & 1;
    I.H = I.top + (int)((std::max(kIslandCardH, kNoteTall) + 16) * g_scale);
    I.pos = {g_mon.left + (monW - I.W) / 2, g_mon.top};
    RECT r{I.pos.x, I.pos.y, I.pos.x + I.W, I.pos.y + I.H};
    I.win = MakeWindow(L"MacUI.Island", SafeProc<PlainProc>, kOverlayEx | WS_EX_LAYERED | WS_EX_TRANSPARENT, WS_POPUP, r);
    auto& c = G->comp;
    winrt::check_hresult(c.as<ICompDesktopInterop>()->CreateDesktopWindowTarget(I.win, TRUE, winrt::put_abi(I.target)));
    I.root = c.CreateContainerVisual();
    I.body = c.CreateContainerVisual();
    I.back = c.CreateShapeVisual();
    I.geo = c.CreateRoundedRectangleGeometry();
    I.anim = c.CreatePropertySet();
    I.anim.InsertVector2(L"Size", {0, 0});
    I.shape = c.CreateSpriteShape(I.geo);
    I.shape.StrokeThickness(std::max(1.f, floorf(g_scale)));
    IslandTheme();
    I.back.Size({(float)I.W, (float)I.H});
    I.back.Shapes().Append(I.shape);
    I.body.Size({(float)I.W, (float)I.H});
    I.body.Clip(c.CreateGeometricClip(I.geo));  // o conteúdo nunca sai da forma
    for (auto& l : I.layers) {
        l.vis = c.CreateSpriteVisual();
        l.vis.Opacity(0);
        for (auto& b : l.bars) {
            b = c.CreateSpriteVisual();
            l.vis.Children().InsertAtTop(b);
        }
        I.body.Children().InsertAtTop(l.vis);
    }
    I.root.Children().InsertAtTop(I.back);
    I.root.Children().InsertAtTop(I.body);
    I.root.Opacity(0);
    I.target.Root(I.root);
    for (auto& l : I.layers) {
        l.surf.Draw(1, 1, 1, [](Canvas&) {});
        l.vis.Brush(c.CreateSurfaceBrush(l.surf.s));
    }
    // Alfa 1: invisível, mas ainda recebe o mouse.
    I.input = MakeWindow(L"MacUI.IslandInput", SafeProc<IslandProc>, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, WS_POPUP, {0, 0, 1, 1});
    SetLayeredWindowAttributes(I.input, 0, 1, LWA_ALPHA);
    IslandShape(IslandSize(IslandView::Hidden), false);
    g_island.hover = false;
    // Recriada no meio de uma atividade, volta direto ao estado dela, sem animação.
    ULONGLONG t = GetTickCount64();
    g_island.Advance(t);
    if (IslandView v = g_fullscreen || g_locked ? IslandView::Hidden : g_island.View(t, S.islandAlways); v != IslandView::Hidden) {
        I.view = v;
        I.key = IslandKey(v);
        IslandPaint(v);
        I.layers[I.front].vis.Opacity(1);
        I.root.Opacity(1);
        IslandShape(IslandSize(v), false);
        ShowWindow(I.win, SW_SHOWNOACTIVATE);
        IslandHitArea();
        IslandWave();
    }
    IslandTimer();
}

static void DestroyIsland() {
    FlightEnd();
    if (g_ctl)
        for (UINT id : {TIMER_ISLAND, TIMER_ISLAND_HOVER, TIMER_ISLAND_SHAPE, TIMER_NOTE_WIPE})
            KillTimer(g_ctl, id);
    HWND win = I.win, input = I.input;
    if (I.target)
        I.target.Close();
    I = Isle();
    if (input)
        DestroyWindow(input);
    if (win)
        DestroyWindow(win);
}

// Desligada nas opções: para de vigiar a mídia e esquece o que havia.
static void IslandForget() {
    g_island = {};
    g_heldLow.reset();
    g_track = {};
    if (g_working)
        Job(LANE_MEDIA, [] { g_calls.watchMedia(false); });
}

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

////////////////////////////////////////////////////////////////////////////////
// Menu Iniciar e busca

struct Recent {
    std::wstring name, path, when;
    std::shared_ptr<IconImage> icon;
    std::wstring link;  // o atalho em Recentes, para poder tirar da lista
};
struct Hit {
    AppPtr app;                 // quando for um app
    std::wstring title, kind, target;
    PCWSTR glyph = nullptr;
    std::shared_ptr<IconImage> icon;
    std::wstring copy;       // contas e conversões: o que Enter copia
    PCWSTR group = nullptr;  // o título do grupo, quando não é o de costume
};
struct IconMsg {
    AppPtr app;
    std::shared_ptr<IconImage> icon;
    int size;
};
struct FileMsg {
    int gen;
    std::vector<Hit> hits;
};
enum { DATA_ICON, DATA_PINS, DATA_RECENT, DATA_FILES, DATA_APPS };

struct Start {
    Panel p;
    TextField q;
    bool spot = false, all = false;
    float scroll = 0, target = 0, limit = 0;
    int sel = -1;                 // item selecionado pelo teclado
    float selY = 0;
    double scrolledAt = 0;  // o último quadro da rolagem
    std::vector<AppPtr> pins, apps;
    std::vector<Recent> recent;
    std::vector<Hit> hits, files;
    std::shared_ptr<IconImage> face;
    std::wstring user;
    ULONGLONG closedAt = 0;
    std::wstring closedOn;  // em que tela estava
} N;

std::atomic<int> g_searchGen;
// Os ícones do Dock e do Iniciar são lidos por uma fila com até duas threads, para um que
// demore não segurar os outros. Elas saem depois de um tempo sem pedidos.
struct IconJob {
    AppPtr app;
    int size;
};
std::mutex g_iconLock;
std::condition_variable g_iconReady;
std::deque<IconJob> g_iconQueue;
int g_iconThreads;  // com g_iconLock


constexpr float kStartW = 668, kStartMin = 560, kStartMax = 860, kCell = 104, kCellH = 97, kSpotW = 620;

static bool StartOpen() { return N.p.Open(); }
static bool PanelsOpen() { return StartOpen() || Q.p.Open() || g_alert.Open(); }
static HWND StartWindow() { return N.p.win.hwnd; }
static bool StartOn(const Screen& s) { return StartOpen() && SameScreen(N.p.at, s); }
static void LaunchApp(const AppPtr& a, PCWSTR verb = nullptr);

// Os widgets saem de cena enquanto um painel ocupa o lugar deles.
static void UpdateWidgetVisibility() {
    static float shown[2] = {1, 1};
    static HWND last[2];
    GlassWin* w[] = {&W1, &W2};
    for (int i = 0; i < 2; i++) {
        if (!w[i]->hwnd)
            continue;
        if (last[i] != w[i]->hwnd) {
            last[i] = w[i]->hwnd;
            shown[i] = 1;
        }
        RECT r, x;
        GetWindowRect(w[i]->hwnd, &r);
        bool covered = false;
        for (Panel* p : {&N.p, &Q.p, &g_osd}) {
            RECT b = p->Bounds();
            covered |= p->Open() && IntersectRect(&x, &r, &b);
        }
        float to = covered ? 0.f : 1.f;
        if (to == shown[i])
            continue;
        shown[i] = to;
        if (ReduceMotion()) {
            w[i]->root.Opacity(to);
            continue;
        }
        auto a = G->comp.CreateScalarKeyFrameAnimation();
        a.InsertKeyFrame(1, to);
        a.Duration(std::chrono::milliseconds(covered ? 120 : 220));
        w[i]->root.StartAnimation(L"Opacity", a);
    }
}

// Sem acentos e em minúsculas, para a busca.
static std::wstring Fold(const std::wstring& s) {
    WCHAR b[512];
    int n = FoldStringW(MAP_COMPOSITE, s.c_str(), (int)std::min<size_t>(s.size(), 250), b, 512);
    std::wstring r(b, (size_t)std::max(n, 0));
    std::erase_if(r, [](WCHAR c) { return c >= 0x300 && c < 0x370; });
    return Lower(r);
}

static void IconThread() {
    ComThread com;
    for (;;) {
        IconJob job;
        {
            std::unique_lock l(g_iconLock);
            if (!g_iconReady.wait_for(l, std::chrono::seconds(10), [] { return !g_iconQueue.empty(); })) {
                g_iconThreads--;
                return;
            }
            job = std::move(g_iconQueue.front());
            g_iconQueue.pop_front();
        }
        if (g_stopping)
            return;
        std::shared_ptr<IconImage> icon;
        try {
            icon = g_calls.icon(*job.app, job.size);
        } catch (...) {
        }
        // A referência vai junto: o app só pode ser desfeito na thread da interface.
        auto* m = new IconMsg{std::move(job.app), std::move(icon), job.size};
        if (!PostMessageW(g_ctl, WM_APP_ICONS, DATA_ICON, (LPARAM)m))
            delete m;
    }
}

static void AskIcon(const AppPtr& a, int size) {
    {
        std::lock_guard l(g_iconLock);
        // Os do Dock, que está à vista, passam à frente dos do Iniciar.
        auto at = size == kDockIconPx ? std::find_if(g_iconQueue.begin(), g_iconQueue.end(), [](const IconJob& j) { return j.size != kDockIconPx; })
                                      : g_iconQueue.end();
        g_iconQueue.insert(at, {a, size});
        if (g_iconThreads < 2) {
            g_iconThreads++;
            std::thread(IconThread).detach();
        }
    }
    g_iconReady.notify_one();
}

static IconImage* SmallIcon(const AppPtr& a) {
    if (a->small)
        return a->small.get();
    if (a->icon)
        return a->icon.get();
    if (!a->asked) {
        a->asked = true;
        AskIcon(a, kStartIconPx);
    }
    return nullptr;
}

// Desenha o bloco de um app em qualquer área.
static void AppTile(Canvas& c, const AppPtr& a, Rect r) {
    D2D1_MATRIX_3X2_F old;
    c.dc->GetTransform(&old);
    float k = (r.right - r.left) / 100;
    c.dc->SetTransform(D2D1::Matrix3x2F::Scale(k, k) * D2D1::Matrix3x2F::Translation(r.left, r.top) * *(D2D1::Matrix3x2F*)&old);
    if (!DrawKnownApp(c, a->key)) {
        IconImage* im = SmallIcon(a);
        if (im)
            DrawAppTile(c, im);
        else
            c.Plate(kTile, kTileR, T.off);
    }
    c.dc->SetTransform(old);
}

static void CloseStart() {
    if (!N.p.Open())
        return;
    g_searchGen++;
    ClosePopup();
    N.closedOn = N.p.at.name;
    N.p.Close();
    N.closedAt = GetTickCount64();
    PaintBar();
    UpdateDockVisibility();
    UpdateWidgetVisibility();
}

static void Launch(const std::wstring& what, PCWSTR verb = nullptr) {
    CloseStart();
    Open(what, nullptr, verb);
}

////////////////////////////////////////////////////////////////////////////////
// Dados do menu

static void StorePins() {
    std::vector<std::wstring> v;
    for (auto& a : N.pins)
        v.push_back(a->aumid.empty() ? a->parse : a->aumid);
    StoreList(L"startPins", v);
}

// Lê os fixados do Iniciar original, na primeira vez, pelo comando oficial de
// exportação do layout. Os apps que estavam em pastas aparecem soltos.
static void ImportPins() {
    std::thread([] {
        ComThread com;
        WCHAR tmp[MAX_PATH], win[MAX_PATH];
        GetTempPathW(MAX_PATH, tmp);
        GetWindowsDirectoryW(win, MAX_PATH);
        std::wstring file = std::wstring(tmp) + L"macui-start.json", ps = std::wstring(win) + L"\\Sysnative\\WindowsPowerShell\\v1.0\\powershell.exe";
        if (!PathFileExistsW(ps.c_str()))  // já é um processo de 64 bits
            ps = std::wstring(win) + L"\\System32\\WindowsPowerShell\\v1.0\\powershell.exe";
        std::wstring quoted;  // o nome do usuário pode ter um apóstrofo
        for (WCHAR c : file)
            quoted += c == L'\'' ? L"''" : std::wstring(1, c);
        std::wstring cmd = L"\"" + ps + L"\" -NoProfile -NonInteractive -Command \"Export-StartLayout -Path '" + quoted + L"'\"";
        STARTUPINFOW si{sizeof si};
        PROCESS_INFORMATION pi{};
        std::string json;
        if (CreateProcessW(ps.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            WaitForSingleObject(pi.hProcess, 20000);
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            HANDLE f = CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
            if (f != INVALID_HANDLE_VALUE) {
                DWORD n = 0;
                json.resize(std::min<DWORD>(GetFileSize(f, nullptr), 1 << 20));
                ReadFile(f, json.data(), (DWORD)json.size(), &n, nullptr);
                json.resize(n);
                CloseHandle(f);
                DeleteFileW(file.c_str());
            }
        }
        auto* out = new std::vector<std::wstring>;
        for (size_t i = 0; (i = json.find("\":\"", i)) != json.npos;) {
            size_t k = json.rfind('"', i - 1);
            std::string key = json.substr(k + 1, i - k - 1), val;
            for (i += 3; i < json.size() && json[i] != '"'; i++) {
                if (json[i] == '\\' && i + 1 < json.size())
                    i++;
                val += json[i];
            }
            std::wstring w((size_t)MultiByteToWideChar(CP_UTF8, 0, val.c_str(), (int)val.size(), nullptr, 0), 0);
            MultiByteToWideChar(CP_UTF8, 0, val.c_str(), (int)val.size(), w.data(), (int)w.size());
            if (key == "packagedAppId") {
                out->push_back(w);
            } else if (key == "desktopAppLink") {
                WCHAR path[MAX_PATH]{};
                ExpandEnvironmentStringsW(w.c_str(), path, MAX_PATH);
                com_ptr<IShellItem2> it;
                if (FAILED(SHCreateItemFromParsingName(path, nullptr, IID_PPV_ARGS(it.put()))))
                    continue;
                std::wstring t = PropStr(it.get(), kPropAumid);
                out->push_back(t.empty() ? PropStr(it.get(), kPropTarget) : t);
            }
        }
        if (!PostMessageW(g_ctl, WM_APP_ICONS, DATA_PINS, (LPARAM)out))
            delete out;
    }).detach();
}

static void LoadStartPins() {
    N.apps.clear();
    for (auto& i : Db.byAumid)
        if (!i.second->name.empty())
            N.apps.push_back(i.second);
    for (auto& a : N.apps)
        if (a->find.empty())
            a->find = Fold(a->name);
    std::sort(N.apps.begin(), N.apps.end(), [](const AppPtr& a, const AppPtr& b) {
        return CompareStringEx(LOCALE_NAME_USER_DEFAULT, LINGUISTIC_IGNORECASE | SORT_DIGITSASNUMBERS, a->name.c_str(), -1, b->name.c_str(), -1, nullptr, nullptr, 0) == CSTR_LESS_THAN;
    });
    N.pins.clear();
    auto add = [](AppPtr a) {
        if (a && std::find(N.pins.begin(), N.pins.end(), a) == N.pins.end())
            N.pins.push_back(a);
    };
    for (auto& t : StoredList(L"startPins"))
        add(AppFromToken(t));
    if (N.pins.empty())
        for (auto& t : S.dockApps)
            if (Lower(t) != L"start")
                add(AppFromToken(t));
    static bool asked = false;
    // Só com a lista de apps: sem ela, os fixados importados seriam descartados.
    if (S.startMenu && !asked && !Db.byAumid.empty() && !Wh_GetIntValue(L"startImported", 0)) {
        asked = true;
        ImportPins();
    }
}

static void LoadRecent() {
    if (!RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"Start_TrackDocs", 1)) {
        N.recent.clear();
        return;
    }
    std::thread([] {
        ComThread com;
        WCHAR dir[MAX_PATH];
        auto* out = new std::vector<Recent>;
        std::vector<std::pair<ULONGLONG, std::wstring>> links;
        if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_RECENT, nullptr, 0, dir))) {
            WIN32_FIND_DATAW fd;
            HANDLE f = FindFirstFileW((std::wstring(dir) + L"\\*.lnk").c_str(), &fd);
            if (f != INVALID_HANDLE_VALUE) {
                do
                    links.push_back({(ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32 | fd.ftLastWriteTime.dwLowDateTime, std::wstring(dir) + L"\\" + fd.cFileName});
                while (FindNextFileW(f, &fd));
                FindClose(f);
            }
        }
        std::sort(links.rbegin(), links.rend());
        FILETIME nf;
        GetSystemTimeAsFileTime(&nf);
        ULONGLONG now = (ULONGLONG)nf.dwHighDateTime << 32 | nf.dwLowDateTime;
        for (size_t i = 0; i < links.size() && i < 40 && out->size() < 6; i++) {
            com_ptr<IShellLinkW> sl;
            WCHAR path[MAX_PATH]{};
            if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_ALL, IID_PPV_ARGS(sl.put()))) ||
                FAILED(sl.as<IPersistFile>()->Load(links[i].second.c_str(), STGM_READ)) || sl->GetPath(path, MAX_PATH, nullptr, SLGP_RAWPATH) != S_OK || !path[0] ||
                PathIsNetworkPathW(path))
                continue;
            DWORD at = GetFileAttributesW(path);
            if (at == INVALID_FILE_ATTRIBUTES || at & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_HIDDEN))
                continue;
            ULONGLONG min = (now - links[i].first) / 600000000ull;
            auto ago = [](ULONGLONG v, PCWSTR unit) { return FillIn(Tr(L"Há {0}{1}", L"{0}{1} ago"), std::to_wstring(v), unit); };
            std::wstring when = min < 2 ? Tr(L"Agora", L"Now") : min < 60 ? ago(min, L" min") : min < 1440 ? ago(min / 60, L" h") : min < 2880 ? Tr(L"Ontem", L"Yesterday") : ago(min / 1440, Tr(L" dias", L" days"));
            out->push_back({PathFindFileNameW(path), path, when, LoadIconImage(path, 64, true), links[i].second});
        }
        if (!PostMessageW(g_ctl, WM_APP_ICONS, DATA_RECENT, (LPARAM)out))
            delete out;
    }).detach();
}

static void LoadUser() {
    if (!N.user.empty())
        return;
    WCHAR b[256]{};
    ULONG n = 256;
    if (!GetUserNameExW(3 /*NameDisplay*/, b, &n) || !b[0]) {
        n = 256;
        GetUserNameW(b, &n);
    }
    N.user = b;
    // Foto da conta: o caminho fica no registro, por SID.
    std::wstring pic = RegStringLM((L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AccountPicture\\Users\\" + UserSid()).c_str(), L"Image96");
    com_ptr<IStream> st;
    if (!pic.empty() && SUCCEEDED(SHCreateStreamOnFileEx(pic.c_str(), STGM_READ, 0, FALSE, nullptr, st.put())))
        N.face = DecodeImage(st.get(), 96);
}

////////////////////////////////////////////////////////////////////////////////
// Busca

static const struct {
    PCWSTR name, uri, glyph, words;
} kPages[] = {
    {L"Wi-Fi", L"ms-settings:network-wifi", L"\uE701", L"rede internet sem fio wireless network internet"},
    {L"Bluetooth", L"ms-settings:bluetooth", L"\uE702", L"dispositivos fone emparelhar devices headphones pair"},
    {Tr(L"Rede e Internet", L"Network & Internet"), L"ms-settings:network-status", L"\uE774", L"ethernet proxy ip connection"},
    {L"VPN", L"ms-settings:network-vpn", L"\uE705", L"rede privada private network"},
    {Tr(L"Telas", L"Displays"), L"ms-settings:display", L"\uE7F4", L"monitor resolucao escala brilho hdr resolution scale brightness screen"},
    {Tr(L"Luz Noturna", L"Night Light"), L"ms-settings:nightlight", L"\uE708", L"noite cor azul blue light color"},
    {Tr(L"Som", L"Sound"), L"ms-settings:sound", L"\uE767", L"audio volume microfone saida entrada speaker microphone output input"},
    {Tr(L"Notificações", L"Notifications"), L"ms-settings:notifications", L"\uEA8F", L"avisos nao perturbe foco alerts do not disturb focus"},
    {Tr(L"Energia e Bateria", L"Power & Battery"), L"ms-settings:powersleep", L"\uE83F", L"suspender repouso economia sleep suspend energy"},
    {Tr(L"Armazenamento", L"Storage"), L"ms-settings:storagesense", L"\uEDA2", L"disco espaco limpeza disk space cleanup"},
    {Tr(L"Multitarefa", L"Multitasking"), L"ms-settings:multitasking", L"\uE7C4", L"janelas snap areas windows"},
    {Tr(L"Área de Transferência", L"Clipboard"), L"ms-settings:clipboard", L"\uF0E3", L"copiar colar historico copy paste history"},
    {Tr(L"Informações do Sistema", L"System Information"), L"ms-settings:about", L"\uE946", L"sobre computador versao windows about computer version"},
    {Tr(L"Plano de Fundo", L"Background"), L"ms-settings:personalization-background", L"\uE8B9", L"papel de parede imagem fundo wallpaper picture"},
    {Tr(L"Cores e Tema", L"Colors & Theme"), L"ms-settings:personalization-colors", L"\uE790", L"modo escuro claro destaque aparencia dark mode light accent appearance"},
    {Tr(L"Tela de Bloqueio", L"Lock Screen"), L"ms-settings:lockscreen", L"\uE72E", L"bloquear lock"},
    {Tr(L"Fontes", L"Fonts"), L"ms-settings:fonts", L"\uE8D2", L"letra tipografia typeface typography"},
    {Tr(L"Aplicativos Instalados", L"Installed Apps"), L"ms-settings:appsfeatures", L"\uE74C", L"desinstalar remover programas uninstall remove programs"},
    {Tr(L"Apps Padrão", L"Default Apps"), L"ms-settings:defaultapps", L"\uE7AC", L"navegador abrir com browser open with"},
    {Tr(L"Inicialização de Apps", L"Startup Apps"), L"ms-settings:startupapps", L"\uE768", L"iniciar startup login boot"},
    {Tr(L"Contas", L"Accounts"), L"ms-settings:yourinfo", L"\uE77B", L"usuario perfil foto user profile photo"},
    {Tr(L"Opções de Entrada", L"Sign-in Options"), L"ms-settings:signinoptions", L"\uE8D7", L"senha pin windows hello password"},
    {Tr(L"Data e Hora", L"Date & Time"), L"ms-settings:dateandtime", L"\uE787", L"relogio fuso clock time zone"},
    {Tr(L"Idioma e Região", L"Language & Region"), L"ms-settings:regionlanguage", L"\uE775", L"teclado traduzir keyboard translate"},
    {Tr(L"Mouse", L"Mouse"), L"ms-settings:mousetouchpad", L"\uE962", L"ponteiro cursor rolagem pointer scroll"},
    {Tr(L"Touchpad", L"Touchpad"), L"ms-settings:devices-touchpad", L"\uEFA5", L"gestos trackpad gestures"},
    {Tr(L"Teclado", L"Keyboard"), L"ms-settings:typing", L"\uE765", L"digitacao typing"},
    {Tr(L"Impressoras", L"Printers"), L"ms-settings:printers", L"\uE749", L"imprimir scanner print"},
    {Tr(L"Acessibilidade", L"Accessibility"), L"ms-settings:easeofaccess", L"\uE776", L"lupa narrador contraste magnifier narrator contrast"},
    {Tr(L"Privacidade e Segurança", L"Privacy & Security"), L"ms-settings:privacy", L"\uEA18", L"camera localizacao permissoes camera location permissions"},
    {L"Windows Update", L"ms-settings:windowsupdate", L"\uE895", L"atualizacao atualizar updates"},
    {Tr(L"Segurança do Windows", L"Windows Security"), L"windowsdefender:", L"\uE83D", L"antivirus defender firewall virus protection"},
    {Tr(L"Painel de Controle", L"Control Panel"), L"shell:ControlPanelFolder", L"\uE713", L"configuracoes classico classic settings"},
};

static int Score(const std::wstring& name, const std::wstring& q) {
    size_t p = name.find(q);
    if (p == 0)
        return name.size() == q.size() ? 4 : 3;
    if (p == name.npos)
        return 0;
    return name.find(L" " + q) != name.npos ? 2 : 1;
}

static std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\u00a0"), b = s.find_last_not_of(L" \t\u00a0");
    return a == s.npos ? L"" : s.substr(a, b - a + 1);
}

// As iniciais das palavras do nome. "PowerPoint" são duas: "pp".
static std::wstring Initials(const std::wstring& name, bool skipSmall) {
    std::wstring r, word;
    auto end = [&] {
        if (word.empty())
            return;
        std::wstring w = Fold(word);
        bool small = false;
        for (PCWSTR s : {L"de", L"da", L"do", L"das", L"dos", L"e", L"para", L"of", L"the", L"and", L"for"})
            small |= w == s;
        if (!w.empty() && !(skipSmall && small))
            r += w[0];
        word.clear();
    };
    for (WCHAR c : name.substr(0, 128)) {
        if (!IsCharAlphaNumericW(c)) {
            end();
            continue;
        }
        if (!word.empty() && IsCharUpperW(c) && IsCharLowerW(word.back()))
            end();
        word += c;
    }
    end();
    return r;
}

static bool Acronym(const std::wstring& name, const std::wstring& q) {
    return q.size() >= 2 && q.find(L' ') == q.npos && (Initials(name, false).starts_with(q) || Initials(name, true).starts_with(q));
}

// `q` é o começo de alguma palavra de `name`, com uma ou duas letras erradas? Conta como um
// erro a letra a mais, a menos, trocada ou em ordem invertida. A primeira precisa estar certa
// (ou invertida com a segunda), para palavras curtas não casarem com qualquer coisa.
static bool Typo(const std::wstring& name, const std::wstring& q) {
    size_t n = q.size();
    size_t allowed = n < 4 ? 0 : n < 8 ? 1 : 2;
    if (!allowed || n > 32)
        return false;
    for (size_t at = 0; at < name.size(); at = name.find(L' ', at), at = at == name.npos ? at : at + 1) {
        std::wstring w = name.substr(at, n + allowed);
        if (w.empty() || (w[0] != q[0] && !(w.size() > 1 && w[0] == q[1] && w[1] == q[0])))
            continue;
        std::vector<size_t> two(w.size() + 1), one(w.size() + 1), row(w.size() + 1);
        for (size_t j = 0; j <= w.size(); j++)
            one[j] = j;
        for (size_t i = 1; i <= n; i++) {
            row[0] = i;
            for (size_t j = 1; j <= w.size(); j++) {
                row[j] = std::min({one[j] + 1, row[j - 1] + 1, one[j - 1] + (q[i - 1] != w[j - 1])});
                if (i > 1 && j > 1 && q[i - 1] == w[j - 2] && q[i - 2] == w[j - 1])
                    row[j] = std::min(row[j], two[j - 2] + 1);
            }
            two.swap(one);
            one.swap(row);
        }
        // O resto da palavra, que ainda não foi digitado, não conta como erro.
        if (*std::min_element(one.begin(), one.end()) <= allowed)
            return true;
    }
    return false;
}

// Quanto um nome combina com o digitado: 8 igual, 6 no começo, 4 no começo de uma palavra,
// 3 pela sigla, 2 no meio, 0 nada. Os erros de digitação (1) só entram quando nada combina.
static int Match(const std::wstring& find, const std::wstring& name, const std::wstring& q) {
    int level = Score(find, q) * 2;
    return level < 3 && Acronym(name, q) ? 3 : level;
}

////////////////////////////////////////////////////////////////////////////////
// Busca: contas e conversões
//
// Feitas aqui mesmo, sem avaliar código e sem internet. O que passa dos limites (texto longo,
// parênteses demais, número que não cabe, divisão por zero) simplesmente não tem resultado.

constexpr size_t kMathLength = 120;
constexpr int kMathDepth = 32;

struct NumberFormat {
    WCHAR decimal = L'.', group = L',';
};

static NumberFormat RegionNumbers() {
    NumberFormat f;
    WCHAR b[8]{};
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, b, 8) > 1)
        f.decimal = b[0];
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STHOUSAND, b, 8) > 1)
        f.group = b[0];
    return f;
}

// Um número como a região escreve. Onde o decimal é a vírgula, um ponto que não separa grupos
// de três também vale como decimal: é o do teclado numérico.
static bool ParseNumber(const std::wstring& text, const NumberFormat& f, double& out) {
    const WCHAR decimal = f.decimal == L',' ? L',' : L'.', other = decimal == L',' ? L'.' : L',';
    size_t d = text.find(decimal);
    std::wstring whole = text.substr(0, d), part = d == text.npos ? L"" : text.substr(d + 1);
    if (part.find(decimal) != part.npos || part.find(other) != part.npos)
        return false;
    if (size_t at = whole.find(other); at != whole.npos) {
        bool grouped = at >= 1 && at <= 3 && whole[0] != L'0';
        for (size_t i = at; grouped && i < whole.size(); i += 4)
            grouped = whole[i] == other && i + 4 <= whole.size() && whole.find(other, i + 1) >= std::min(i + 4, whole.size());
        if (grouped) {
            std::erase(whole, other);
        } else if (decimal == L',' && d == text.npos && whole.find(other, at + 1) == whole.npos) {
            part = whole.substr(at + 1);
            whole.resize(at);
        } else {
            return false;
        }
    }
    if (whole.empty() && part.empty())
        return false;
    double v = 0, scale = 1, rest = 0;
    for (WCHAR c : whole)
        v = v * 10 + (c - L'0');
    for (WCHAR c : part.substr(0, 17))
        rest = rest * 10 + (c - L'0'), scale *= 10;
    out = v + rest / scale;
    return std::isfinite(out);
}

// + - * / ^ % e parênteses, na ordem de sempre. Em "200 + 10%", a porcentagem é do que veio
// antes; "50% de 80" é 40.
struct MathParser {
    const std::wstring& s;
    NumberFormat f;
    size_t i = 0;
    int depth = 0, ops = 0;
    bool ok = true;

    struct Value {
        double v;
        bool percent;  // um número só, seguido de %
    };

    void Space() {
        while (i < s.size() && (s[i] == L' ' || s[i] == L'\t' || s[i] == 0x00A0 || s[i] == 0x202F))
            i++;
    }
    WCHAR Peek() {
        Space();
        return i < s.size() ? s[i] : 0;
    }
    bool Eat(WCHAR c) {
        if (Peek() != c)
            return false;
        i++;
        return true;
    }
    Value Fail() {
        ok = false;
        return {0, false};
    }
    Value Checked(double v) { return std::isfinite(v) ? Value{v, false} : Fail(); }

    Value Sum() {
        Value a = Product();
        while (ok) {
            bool plus = Eat(L'+');
            if (!plus && !Eat(L'-') && !Eat(0x2212))
                break;
            Value b = Product();
            ops++;
            double d = b.percent ? a.v * b.v : b.v, r = plus ? a.v + d : a.v - d;
            // O que sobra do arredondamento quando a conta dá zero: 0,1 + 0,2 - 0,3.
            a = Checked(fabs(r) < (fabs(a.v) + fabs(d)) * 4e-16 ? 0 : r);
        }
        return a;
    }
    // O "x" só vale como vezes entre dois números.
    bool Times() {
        if (Eat(L'*') || Eat(0x00D7) || Eat(0x00B7))
            return true;
        WCHAR c = Peek();
        if (c != L'x' && c != L'X')
            return false;
        size_t at = i++;
        WCHAR next = Peek();
        if ((next >= L'0' && next <= L'9') || next == L'(' || next == L'-')
            return true;
        i = at;
        return false;
    }
    Value Product() {
        Value a = Factor();
        while (ok) {
            bool times = Times();
            if (!times && a.percent && Peek() && (!s.compare(i, 3, L"de ") || !s.compare(i, 3, L"of "))) {
                i += 3;
                times = true;
            }
            bool over = !times && (Eat(L'/') || Eat(0x00F7));
            if (!times && !over)
                break;
            Value b = Factor();
            ops++;
            if (over && b.v == 0)
                return Fail();
            a = Checked(times ? a.v * b.v : a.v / b.v);
        }
        return a;
    }
    Value Factor() {
        if (!ok || depth >= kMathDepth)
            return Fail();
        depth++;
        Value r;
        if (Eat(L'-') || Eat(0x2212)) {
            r = Factor();
            r.v = -r.v;
        } else if (Eat(L'+')) {
            r = Factor();
        } else {
            r = Primary();
            while (ok && Eat(L'%'))
                r = {r.v / 100, true}, ops++;
            if (ok && Eat(L'^')) {
                Value e = Factor();
                ops++;
                r = Checked(pow(r.v, e.v));
            }
        }
        depth--;
        return r;
    }
    Value Primary() {
        if (Eat(L'(')) {
            Value a = Sum();
            if (!Eat(L')'))
                return Fail();
            return {a.v, false};
        }
        Space();
        size_t start = i;
        while (i < s.size() && ((s[i] >= L'0' && s[i] <= L'9') || s[i] == L'.' || s[i] == L','))
            i++;
        double v = 0;
        if (i == start || !ParseNumber(s.substr(start, i - start), f, v))
            return Fail();
        return {v, false};
    }
};

// `ops` diz quantas contas havia: um número sozinho tem zero.
static bool Evaluate(const std::wstring& text, const NumberFormat& f, double& out, int& ops) {
    if (text.empty() || text.size() > kMathLength)
        return false;
    MathParser p{text, f};
    auto r = p.Sum();
    p.Space();
    out = r.v;
    ops = p.ops;
    return p.ok && p.i == text.size();
}

// `v` com até `digits` algarismos significativos, na escrita da região.
static std::wstring NumberText(double v, int digits, const NumberFormat& f, bool grouped) {
    if (v == 0)
        return L"0";
    WCHAR b[64];
    double size = fabs(v);
    bool huge = size >= 1e15 || size < 1e-9;  // em potência de dez
    if (huge)
        swprintf_s(b, L"%.*g", digits, v);
    else
        swprintf_s(b, L"%.*f", std::clamp(digits - 1 - (int)floor(log10(size)), 0, 15), v);
    std::wstring s = b;
    size_t dot = s.find_first_not_of(L"-0123456789");
    if (huge) {
        if (size_t e = s.find(L'e'); e != s.npos)  // "1e+020" vira "1e+20"
            while (s.size() > e + 4 && s[e + 2] == L'0')
                s.erase(e + 2, 1);
        if (dot != s.npos && s[dot] != L'e')
            s[dot] = f.decimal;
        return s;
    }
    std::wstring part = dot == s.npos ? L"" : s.substr(dot + 1), whole = s.substr(0, dot);
    part.resize(part.find_last_not_of(L'0') + 1);
    if (grouped)
        for (int i = (int)whole.size() - 3; i > (whole[0] == L'-'); i -= 3)
            whole.insert((size_t)i, 1, f.group);
    return part.empty() ? whole : whole + f.decimal + part;
}

// As unidades que a busca converte. `names`: como podem ser escritas, sem acentos.
struct Unit {
    int kind;  // só se converte dentro do mesmo tipo
    double factor, offset;  // na unidade base: (valor + offset) * factor
    PCWSTR pt, en, names;
};

static const Unit* FindUnit(const std::wstring& word) {
    constexpr double kF = 5.0 / 9;
    static const Unit units[] = {
        // comprimento, em metros
        {1, .001, 0, L"mm", L"mm", L"mm|milimetro|milimetros|millimeter|millimeters|millimetre|millimetres"},
        {1, .01, 0, L"cm", L"cm", L"cm|centimetro|centimetros|centimeter|centimeters|centimetre|centimetres"},
        {1, 1, 0, L"m", L"m", L"m|metro|metros|meter|meters|metre|metres"},
        {1, 1000, 0, L"km", L"km", L"km|quilometro|quilometros|kilometro|kilometros|kilometer|kilometers|kilometre|kilometres"},
        {1, .0254, 0, L"pol", L"in", L"in|pol|polegada|polegadas|inch|inches|\"|pulg|pulgada|pulgadas"},
        {1, .3048, 0, L"pés", L"ft", L"ft|pe|pes|foot|feet|pie|pies"},
        {1, .9144, 0, L"jardas", L"yd", L"yd|jarda|jardas|yard|yards|yarda|yardas"},
        {1, 1609.344, 0, L"mi", L"mi", L"mi|milha|milhas|mile|miles|milla|millas"},
        // massa, em gramas
        {2, .001, 0, L"mg", L"mg", L"mg|miligrama|miligramas|milligram|milligrams"},
        {2, 1, 0, L"g", L"g", L"g|grama|gramas|gram|grams|gramo|gramos"},
        {2, 1000, 0, L"kg", L"kg", L"kg|quilo|quilos|kilo|kilos|quilograma|quilogramas|kilogram|kilograms|kilogramo|kilogramos"},
        {2, 1e6, 0, L"t", L"t", L"t|tonelada|toneladas|ton|tons|tonne|tonnes"},
        {2, 28.349523125, 0, L"oz", L"oz", L"oz|onca|oncas|ounce|ounces|onza|onzas"},
        {2, 453.59237, 0, L"lb", L"lb", L"lb|lbs|libra|libras|pound|pounds"},
        // temperatura, em kelvin
        {3, 1, 273.15, L"°C", L"°C", L"c|°c|ºc|celsius|graus celsius|graus c|grados celsius|grados c|grados centigrados|centigrados"},
        {3, kF, 459.67, L"°F", L"°F", L"f|°f|ºf|fahrenheit|graus fahrenheit|graus f|grados fahrenheit|grados f"},
        {3, 1, 0, L"K", L"K", L"k|kelvin"},
        // volume, em litros
        {4, .001, 0, L"ml", L"ml", L"ml|mililitro|mililitros|milliliter|milliliters|millilitre|millilitres"},
        {4, 1, 0, L"L", L"L", L"l|litro|litros|liter|liters|litre|litres"},
        {4, 1000, 0, L"m³", L"m³", L"m3|m³|metro cubico|metros cubicos|cubic meter|cubic meters"},
        {4, 3.785411784, 0, L"gal", L"gal", L"gal|galao|galoes|gallon|gallons|galon|galones"},
        {4, .0295735295625, 0, L"fl oz", L"fl oz", L"fl oz|floz"},
        // área, em metros quadrados
        {5, 1, 0, L"m²", L"m²", L"m2|m²|metro quadrado|metros quadrados|square meter|square meters|metro cuadrado|metros cuadrados"},
        {5, 1e6, 0, L"km²", L"km²", L"km2|km²|quilometro quadrado|quilometros quadrados|square kilometer|square kilometers|kilometro cuadrado|kilometros cuadrados"},
        {5, 1e4, 0, L"ha", L"ha", L"ha|hectare|hectares|hectarea|hectareas"},
        {5, .09290304, 0, L"pés²", L"ft²", L"ft2|ft²|pe quadrado|pes quadrados|square foot|square feet|pie cuadrado|pies cuadrados"},
        {5, 4046.8564224, 0, L"acres", L"acres", L"acre|acres"},
        // velocidade, em metros por segundo
        {6, 1 / 3.6, 0, L"km/h", L"km/h", L"km/h|kmh|kph|quilometros por hora|kilometers per hour|kilometros por hora"},
        {6, .44704, 0, L"mph", L"mph", L"mph|mi/h|milhas por hora|miles per hour|millas por hora"},
        {6, 1, 0, L"m/s", L"m/s", L"m/s|metros por segundo|meters per second"},
        {6, 1852 / 3600.0, 0, L"nós", L"kn", L"kn|kt|nos|knot|knots|nudo|nudos"},
        // tempo, em segundos
        {7, 1, 0, L"s", L"s", L"s|seg|segundo|segundos|sec|secs|second|seconds"},
        {7, 60, 0, L"min", L"min", L"min|mins|minuto|minutos|minute|minutes"},
        {7, 3600, 0, L"h", L"h", L"h|hr|hrs|hora|horas|hour|hours"},
        {7, 86400, 0, L"dias", L"days", L"d|dia|dias|day|days"},
        {7, 604800, 0, L"semanas", L"weeks", L"semana|semanas|week|weeks"},
        // dados, em bytes, de 1024 em 1024 como no Windows
        {8, 1, 0, L"B", L"B", L"b|byte|bytes"},
        {8, 1024., 0, L"KB", L"KB", L"kb"},
        {8, 1048576., 0, L"MB", L"MB", L"mb"},
        {8, 1073741824., 0, L"GB", L"GB", L"gb"},
        {8, 1099511627776., 0, L"TB", L"TB", L"tb"},
    };
    if (word.empty() || word.size() > 24 || word.find(L'|') != word.npos)
        return nullptr;
    const std::wstring key = L"|" + word + L"|";
    for (auto& u : units)
        if ((L"|" + std::wstring(u.names) + L"|").find(key) != std::wstring::npos)
            return &u;
    return nullptr;
}

// O resultado de uma conta ou conversão.
struct Answer {
    std::wstring title, copy;  // o que se vê e o que vai para a área de transferência
    bool conversion = false;
};

// "10 km em milhas", "5 kg in lb", "100 f -> c". `q` sem acentos e em minúsculas.
static bool Convert(const std::wstring& q, const NumberFormat& f, Answer& a) {
    for (std::wstring_view sep : {L" em ", L" in ", L" to ", L" para ", L" pra ", L" en ", L" a ", L"->", L"=", L"→"})
        for (size_t at = q.find(sep); at != q.npos; at = q.find(sep, at + 1)) {
            const Unit* to = FindUnit(Trim(q.substr(at + sep.size())));
            if (!to)
                continue;
            std::wstring left = Trim(q.substr(0, at));
            // Da esquerda para a direita: a primeira unidade achada é a mais comprida.
            for (size_t i = 1; i < left.size(); i++) {
                const Unit* from = FindUnit(Trim(left.substr(i)));
                double v = 0;
                int ops = 0;
                if (!from || from->kind != to->kind || !Evaluate(Trim(left.substr(0, i)), f, v, ops))
                    continue;
                double r = (v + from->offset) * from->factor / to->factor - to->offset;
                if (!std::isfinite(r))
                    return false;
                if (fabs(r) < 1e-9 && to->offset)
                    r = 0;  // sobra do arredondamento nas temperaturas
                a.title = NumberText(v, 12, f, true) + L" " + Tr(from->pt, from->en) + L" = " + NumberText(r, 7, f, true) + L" " + Tr(to->pt, to->en);
                a.copy = NumberText(r, 7, f, false);
                a.conversion = true;
                return true;
            }
        }
    return false;
}

// A conta ou conversão que o texto pede, se for uma.
static bool Solve(const std::wstring& raw, Answer& a) {
    std::wstring text = Trim(raw);
    if (text.empty() || text.size() > kMathLength)
        return false;
    const NumberFormat f = RegionNumbers();
    std::wstring q = Fold(text);
    if (Convert(q, f, a))
        return true;
    if (q.back() == L'=') {  // "2+2="
        q.pop_back();
        text.pop_back();
        q = Trim(q);
        text = Trim(text);
    }
    double v = 0;
    int ops = 0;
    if (!Evaluate(q, f, v, ops) || !ops)
        return false;
    std::wstring result = NumberText(v, 12, f, true);
    a.copy = NumberText(v, 12, f, false);
    // Uma conta comprida não cabe na linha: fica só o resultado.
    a.title = text.size() + result.size() > 40 ? L"= " + result : text + L" = " + result;
    a.conversion = false;
    return true;
}

// Prepara uma busca no índice do Windows. Os endereços "search-ms:" fariam o mesmo, mas
// fora do Explorador a leitura deles falha.
static HRESULT SearchFolder(const std::wstring& query, const std::wstring& where, com_ptr<ISearchFolderItemFactory>& folder) {
    com_ptr<IQueryParserManager_> manager;
    com_ptr<IQueryParser_> parser;
    com_ptr<IQuerySolution_> solution;
    com_ptr<ICondition> parsed, condition;
    com_ptr<IShellItem> scope;
    com_ptr<IShellItemArray> scopes;
    SYSTEMTIME now;
    GetLocalTime(&now);
    HRESULT hr = CoCreateInstance(kQueryParserManager, nullptr, CLSCTX_INPROC_SERVER, __uuidof(IQueryParserManager_), manager.put_void());
    if (SUCCEEDED(hr))
        hr = manager->CreateLoadedParser(L"SystemIndex", GetUserDefaultUILanguage(), __uuidof(IQueryParser_), parser.put_void());
    if (SUCCEEDED(hr))
        hr = manager->InitializeOptions(FALSE, TRUE, parser.get());
    if (SUCCEEDED(hr))
        hr = parser->Parse(query.c_str(), nullptr, solution.put());
    if (SUCCEEDED(hr))
        hr = solution->GetQuery(parsed.put(), nullptr);
    if (SUCCEEDED(hr))
        hr = solution->Resolve(parsed.get(), 0x10 /*SQRO_DONT_SPLIT_WORDS*/, &now, condition.put());
    if (SUCCEEDED(hr))
        hr = SHCreateItemFromParsingName(where.c_str(), nullptr, IID_PPV_ARGS(scope.put()));
    if (SUCCEEDED(hr))
        hr = SHCreateShellItemArrayFromShellItem(scope.get(), IID_PPV_ARGS(scopes.put()));
    if (SUCCEEDED(hr))
        hr = CoCreateInstance(CLSID_SearchFolderItemFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(folder.put()));
    if (SUCCEEDED(hr))
        hr = folder->SetScope(scopes.get());
    if (SUCCEEDED(hr))
        hr = folder->SetCondition(condition.get());
    return hr;
}

static void Search() {
    int gen = ++g_searchGen;
    N.hits.clear();
    N.files.clear();
    N.scroll = N.target = 0;
    std::wstring raw = N.q.s, q = Fold(raw);
    while (!q.empty() && q.back() == L' ')
        q.pop_back();
    while (!q.empty() && q.front() == L' ')
        q.erase(0, 1);
    if (q.empty()) {
        N.sel = -1;
        return;
    }
    // Por ordem: quanto o nome combina; apps antes de ajustes; os apps mais usados primeiro.
    const auto uses = AppUses();
    std::vector<std::pair<int, Hit>> found;
    bool strong = false;  // algo já combina bem: não há por que adivinhar erros
    auto app = [&](const AppPtr& a, int level) {
        if (!level)
            return;
        strong |= level >= 3;
        auto n = uses.find(a->key);
        bool uninstall = a->find.starts_with(L"uninstall") || a->find.starts_with(L"desinstalar");
        found.push_back({level * 1000 + 500 + (n == uses.end() ? 0 : std::min(n->second, 499)) - (uninstall ? 4000 : 0),
                         Hit{a, a->name, L"App", a->parse}});
    };
    auto page = [&](const auto& p, int level) {
        if (!level)
            return;
        strong |= level >= 3;
        found.push_back({level * 1000, Hit{nullptr, p.name, Tr(L"Ajustes", L"Settings"), p.uri, p.glyph}});
    };
    std::vector<int> levels;
    for (auto& a : N.apps) {
        levels.push_back(Match(a->find, a->name, q));
        app(a, levels.back());
    }
    for (auto& p : kPages) {
        int level = Match(Fold(p.name), p.name, q);
        if (!level && q.size() > 2 && (L" " + std::wstring(p.words) + L" " + SearchWords(p.uri)).find(L" " + q) != std::wstring::npos)
            level = 2;
        levels.push_back(level);
        page(p, level);
    }
    Answer answer;
    const bool solved = Solve(raw, answer);
    if (!strong && !solved) {
        size_t i = 0;
        for (auto& a : N.apps)
            if (!levels[i++])
                app(a, Typo(a->find, q));
        for (auto& p : kPages)
            if (!levels[i++])
                page(p, Typo(Fold(p.name), q));
    }
    std::stable_sort(found.begin(), found.end(), [](auto& a, auto& b) { return a.first > b.first; });
    if (solved)
        N.hits.push_back({nullptr, answer.title, Tr(L"Copiar", L"Copy"), L"", answer.conversion ? L"\uE8AB" : L"\uE8EF", nullptr, answer.copy,
                          answer.conversion ? Tr(L"Conversão", L"Conversion") : Tr(L"Conta", L"Calculation")});
    for (size_t i = 0; i < found.size() && N.hits.size() < 7; i++)
        N.hits.push_back(found[i].second);
    N.sel = 0;
    if (q.size() < 2)
        return;
    std::thread([gen, raw] {
        Sleep(180);  // espera uma pausa na digitação
        if (gen != g_searchGen)
            return;
        ComThread com;
        WCHAR home[MAX_PATH]{};
        SHGetFolderPathW(nullptr, CSIDL_PROFILE, nullptr, 0, home);
        com_ptr<ISearchFolderItemFactory> folder;
        com_ptr<IShellItem> f;
        com_ptr<IEnumShellItems> en;
        auto* out = new FileMsg{gen, {}};
        // Pelo nome do arquivo, a menos que a busca já use um filtro, como "tipo:imagem".
        std::wstring query = raw.find(L':') == raw.npos ? L"System.ItemNameDisplay:(" + raw + L")" : raw;
        if (SUCCEEDED(SearchFolder(query, home, folder)) && SUCCEEDED(folder->GetShellItem(IID_PPV_ARGS(f.put()))) && SUCCEEDED(f->BindToHandler(nullptr, BHID_EnumItems, IID_PPV_ARGS(en.put())))) {
            com_ptr<IShellItem> it;
            while (gen == g_searchGen && out->hits.size() < 5 && en->Next(1, it.put(), nullptr) == S_OK) {
                PWSTR a = nullptr, b = nullptr;
                if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &a)) && SUCCEEDED(it->GetDisplayName(SIGDN_FILESYSPATH, &b)) && _wcsicmp(PathFindExtensionW(b), L".lnk"))
                    out->hits.push_back({nullptr, a, PathIsDirectoryW(b) ? Tr(L"Pasta", L"Folder") : Tr(L"Arquivo", L"File"), b, nullptr, LoadIconImage(b, 64, true)});
                CoTaskMemFree(a);
                CoTaskMemFree(b);
                it = nullptr;
            }
        }
        if (gen != g_searchGen || !PostMessageW(g_ctl, WM_APP_ICONS, DATA_FILES, (LPARAM)out))
            delete out;
    }).detach();
}

static std::vector<Hit> Results() {
    auto v = N.hits;
    v.insert(v.end(), N.files.begin(), N.files.end());
    if (!N.q.s.empty())
        v.push_back({nullptr, Tr(L"Buscar “", L"Search the web for “") + N.q.s + Tr(L"” na Web", L"”"), L"Web", L"", L"\uE774"});
    return v;
}

static void CopyTextToClipboard(const std::wstring& text);

static void LaunchApp(const AppPtr& a, PCWSTR verb) {
    CountUse(a->key);
    Launch(a->parse, verb);
}

static void OpenHit(const Hit& h) {
    if (!h.copy.empty()) {
        CopyTextToClipboard(h.copy);
        CloseStart();
        return;
    }
    if (h.kind == L"Web") {
        Launch(L"https://www.google.com/search?q=" + UrlEncode(N.q.s));
        return;
    }
    if (h.app)
        CountUse(h.app->key);
    Launch(h.target);
}

////////////////////////////////////////////////////////////////////////////////
// Ilha dinâmica: o clique leva a quem está tocando
//
// A fonte da mídia é a identidade que o app deu ao Windows. A janela dele é procurada entre as
// abertas, sem abrir outra; no navegador, a aba é procurada pela interface de acessibilidade, a
// mesma dos leitores de tela. A passagem é uma placa que sai da ilha, cresce até a janela e some,
// animada pelo compositor.

constexpr int kFlightMs = 420;

// Uma janela que pode ser a de quem está tocando.
struct PlayerWindow {
    HWND hwnd{};
    std::wstring own, app, exe, title;  // identidade da janela ou do processo, a do app, programa e título
};

static PlayerWindow ReadPlayerWindow(HWND h) {
    PlayerWindow w;
    w.hwnd = h;
    w.title = TitleOf(h);
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    const std::wstring path = ProcessPath(pid, &w.own);
    w.exe = path.substr(path.rfind(L'\\') + 1);
    com_ptr<IPropertyStore> ps;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(h, IID_PPV_ARGS(ps.put())))) {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(ps->GetValue(kPropAumid, &v)) && v.vt == VT_LPWSTR)
            w.own = v.pwszVal;  // a identidade da janela vale mais que a do processo
        PropVariantClear(&v);
    }
    if (AppPtr a = ResolveWindow(h))
        w.app = a->aumid;
    return w;
}

static PlayerWindow (*g_playerWindow)(HWND) = ReadPlayerWindow;

static bool IsBrowser(const std::wstring& exe) {
    const std::wstring e = Lower(exe);
    for (PCWSTR b : {L"chrome.exe", L"msedge.exe", L"firefox.exe", L"brave.exe", L"opera.exe", L"vivaldi.exe", L"helium.exe", L"chromium.exe",
                     L"zen.exe", L"librewolf.exe", L"waterfox.exe", L"thorium.exe", L"arc.exe", L"browser.exe"})
        if (e == b)
            return true;
    return false;
}

static bool Mentions(const std::wstring& text, const std::wstring& what) {
    return what.size() >= 2 && Fold(text).find(Fold(what)) != std::wstring::npos;
}

// A janela de quem toca `source`, ou -1. Pesa a identidade, depois o programa e o título; no
// empate, vale a que está mais à frente.
static int PickPlayer(const std::vector<PlayerWindow>& windows, const std::wstring& source, const std::wstring& title) {
    const std::wstring s = Lower(source);
    int best = -1, most = 0;
    for (int i = 0; i < (int)windows.size() && !s.empty(); i++) {
        const PlayerWindow& w = windows[i];
        const std::wstring exe = Lower(w.exe);
        int score = Lower(w.own) == s || Lower(w.app) == s ? 4 : exe == s || exe == s + L".exe" ? 2 : 0;
        if (Mentions(w.title, title))
            score += score ? 3 : IsBrowser(w.exe) ? 1 : 0;  // um navegador com outra identidade
        if (score > most)
            best = i, most = score;
    }
    return best;
}

// A aba que está tocando, ou -1. O navegador marca no nome da aba a que tem som.
static int PickTab(const std::vector<std::wstring>& tabs, const std::wstring& title, const std::wstring& artist) {
    int best = -1, most = 0;
    for (int i = 0; i < (int)tabs.size(); i++) {
        const std::wstring name = Fold(tabs[i]);
        int score = Mentions(tabs[i], title) ? 4 : 0;
        for (PCWSTR mark : {L"audio playing", L"playing audio", L"reproducao de audio", L"reproduzindo audio", L"audio em reproducao",
                            L"reproduccion de audio", L"reproduciendo audio"})
            if (name.find(mark) != std::wstring::npos) {
                score += 2;
                break;
            }
        score += Mentions(tabs[i], artist);
        if (score > most)
            best = i, most = score;
    }
    return best;
}

// Procura a aba nas janelas de um navegador e a escolhe. Devolve a janela dela. Só a moldura do
// navegador é percorrida: o conteúdo das páginas não é lido.
static HWND PlayerTab(const std::vector<HWND>& windows, const std::wstring& title, const std::wstring& artist) {
    com_ptr<IUIAutomation> ui;
    com_ptr<IUIAutomationCacheRequest> cache;
    com_ptr<IUIAutomationTreeWalker> walker;
    if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(ui.put()))) ||
        FAILED(ui->CreateCacheRequest(cache.put())) || FAILED(ui->get_ControlViewWalker(walker.put())))
        return nullptr;
    cache->AddProperty(UIA_NamePropertyId);
    cache->AddProperty(UIA_ControlTypePropertyId);
    std::vector<com_ptr<IUIAutomationElement>> tabs;
    std::vector<std::wstring> names;
    std::vector<HWND> owners;
    for (HWND h : windows) {
        std::deque<std::pair<com_ptr<IUIAutomationElement>, int>> queue;
        com_ptr<IUIAutomationElement> root;
        if (SUCCEEDED(ui->ElementFromHandleBuildCache(h, cache.get(), root.put())) && root)
            queue.push_back({root, 0});
        for (int seen = 0; !queue.empty() && seen < 1500 && !g_stopping;) {
            auto [parent, depth] = std::move(queue.front());
            queue.pop_front();
            com_ptr<IUIAutomationElement> child;
            walker->GetFirstChildElementBuildCache(parent.get(), cache.get(), child.put());
            while (child && seen < 1500) {
                seen++;
                CONTROLTYPEID type = 0;
                child->get_CachedControlType(&type);
                if (type == UIA_TabItemControlTypeId) {
                    BSTR name = nullptr;
                    child->get_CachedName(&name);
                    names.push_back(name ? name : L"");
                    SysFreeString(name);
                    tabs.push_back(child);
                    owners.push_back(h);
                } else if (type != UIA_DocumentControlTypeId && depth < 14) {
                    queue.push_back({child, depth + 1});
                }
                com_ptr<IUIAutomationElement> next;
                walker->GetNextSiblingElementBuildCache(child.get(), cache.get(), next.put());
                child = std::move(next);
            }
        }
    }
    const int i = PickTab(names, title, artist);
    if (i < 0)
        return nullptr;
    com_ptr<IUIAutomationSelectionItemPattern> select;
    com_ptr<IUIAutomationLegacyIAccessiblePattern> old;
    if (SUCCEEDED(tabs[i]->GetCurrentPatternAs(UIA_SelectionItemPatternId, IID_PPV_ARGS(select.put()))) && select)
        select->Select();
    else if (SUCCEEDED(tabs[i]->GetCurrentPatternAs(UIA_LegacyIAccessiblePatternId, IID_PPV_ARGS(old.put()))) && old)
        old->DoDefaultAction();
    return owners[i];
}

static HWND (*g_playerTab)(const std::vector<HWND>&, const std::wstring&, const std::wstring&) = PlayerTab;

////////////////////////////////////////////////////////////////////////////////
// A passagem

struct Flight {
    HWND hwnd{};
    wucd::DesktopWindowTarget target{nullptr};
    Surface icon;
} g_flight;

static void FlightEnd() {
    if (g_ctl)
        KillTimer(g_ctl, TIMER_FLIGHT);
    if (g_flight.target)
        g_flight.target.Close();
    HWND h = g_flight.hwnd;
    g_flight = Flight();
    if (h)
        DestroyWindow(h);
}

// Onde a janela vai aparecer. Minimizada, é onde o Windows vai restaurá-la.
static RECT PlayerRect(HWND h) {
    RECT r{};
    if (!IsIconic(h)) {
        if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof r)))
            GetWindowRect(h, &r);
        return r;
    }
    WINDOWPLACEMENT p{sizeof p};
    MONITORINFO m{sizeof m};
    if (!GetWindowPlacement(h, &p) || !GetMonitorInfoW(MonitorFromRect(&p.rcNormalPosition, MONITOR_DEFAULTTONEAREST), &m))
        return r;
    if (p.flags & WPF_RESTORETOMAXIMIZED)
        return m.rcWork;
    r = p.rcNormalPosition;  // em coordenadas da área de trabalho, sem as barras reservadas
    OffsetRect(&r, m.rcWork.left - m.rcMonitor.left, m.rcWork.top - m.rcMonitor.top);
    return r;
}

static void FlightStart(HWND to) {
    FlightEnd();
    const RECT from = I.hit, end = PlayerRect(to);
    if (IsRectEmpty(&from) || IsRectEmpty(&end))
        return;
    RECT all;
    UnionRect(&all, &from, &end);
    g_flight.hwnd = MakeWindow(L"MacUI.Flight", SafeProc<PlainProc>, kOverlayEx | WS_EX_LAYERED | WS_EX_TRANSPARENT, WS_POPUP, all);
    auto& c = G->comp;
    winrt::check_hresult(c.as<ICompDesktopInterop>()->CreateDesktopWindowTarget(g_flight.hwnd, TRUE, winrt::put_abi(g_flight.target)));
    using winrt::Windows::Foundation::Numerics::float2;
    using winrt::Windows::Foundation::Numerics::float3;
    const float2 size{(float)(all.right - all.left), (float)(all.bottom - all.top)};
    const float2 a{(float)(from.left - all.left), (float)(from.top - all.top)}, as{(float)(from.right - from.left), (float)(from.bottom - from.top)};
    const float2 b{(float)(end.left - all.left), (float)(end.top - all.top)}, bs{(float)(end.right - end.left), (float)(end.bottom - end.top)};
    auto ease = c.CreateCubicBezierEasingFunction({.22f, .8f}, {.2f, 1});
    const auto time = std::chrono::milliseconds(kFlightMs);
    auto move = [&](float2 first, float2 last) {
        auto k = c.CreateVector2KeyFrameAnimation();
        k.InsertKeyFrame(0, first);
        k.InsertKeyFrame(1, last, ease);
        k.Duration(time);
        return k;
    };
    auto root = c.CreateContainerVisual();
    auto plate = c.CreateSpriteVisual();
    plate.Size(size);
    // Sai preta como a ilha e chega na cor de uma janela.
    const D2D1_COLOR_F dark = Ground(C(0x000000)), light = Ground(C(T.dark ? 0x2B2D32 : 0xF6F7FA));
    auto color = [](D2D1_COLOR_F v) { return winrt::Windows::UI::Color{255, (BYTE)(v.r * 255), (BYTE)(v.g * 255), (BYTE)(v.b * 255)}; };
    auto brush = c.CreateColorBrush(color(dark));
    plate.Brush(brush);
    auto geo = c.CreateRoundedRectangleGeometry();
    plate.Clip(c.CreateGeometricClip(geo));
    root.Children().InsertAtTop(plate);

    const int px = (int)(72 * g_scale);
    auto icon = c.CreateSpriteVisual();
    if (AppPtr app = ResolveWindow(to)) {
        g_flight.icon.Draw(px, px, px / 100.f, [&](Canvas& cv) {
            if (!DrawKnownApp(cv, app->key))
                DrawAppTile(cv, app->icon.get());
        });
        icon.Brush(c.CreateSurfaceBrush(g_flight.icon.s));
        icon.Size({(float)px, (float)px});
        root.Children().InsertAtTop(icon);
    }
    g_flight.target.Root(root);

    geo.StartAnimation(L"Offset", move(a, b));
    geo.StartAnimation(L"Size", move(as, bs));
    const float round = std::min(as.y, bs.y) / 2, corner = 10 * g_scale;
    geo.StartAnimation(L"CornerRadius", move({round, round}, {corner, corner}));
    auto middle = c.CreateVector3KeyFrameAnimation();
    middle.InsertKeyFrame(0, float3{a.x + (as.x - px) / 2, a.y + (as.y - px) / 2, 0});
    middle.InsertKeyFrame(1, float3{b.x + (bs.x - px) / 2, b.y + (bs.y - px) / 2, 0}, ease);
    middle.Duration(time);
    icon.StartAnimation(L"Offset", middle);
    auto tone = c.CreateColorKeyFrameAnimation();
    tone.InsertKeyFrame(0, color(dark));
    tone.InsertKeyFrame(.5f, color(light));
    tone.Duration(time);
    brush.StartAnimation(L"Color", tone);
    auto fade = c.CreateScalarKeyFrameAnimation();
    fade.InsertKeyFrame(0, 1);
    fade.InsertKeyFrame(.55f, 1);
    fade.InsertKeyFrame(1, 0);
    fade.Duration(time);
    root.StartAnimation(L"Opacity", fade);
    ShowWindow(g_flight.hwnd, SW_SHOWNOACTIVATE);
    SetTimer(g_ctl, TIMER_FLIGHT, kFlightMs + 40, nullptr);
}

static void PlayerShow(HWND h) {
    if (!IsWindow(h))
        return;
    if (!ReduceMotion() && !g_fullscreen)
        FlightStart(h);
    ActivateWindow(h);
}

// O clique na ilha: leva à janela, ou à aba, de quem está tocando.
static void IslandOpenPlayer() {
    const std::wstring source = g_track.source, title = g_track.title, artist = g_track.artist;
    KillTimer(g_ctl, TIMER_ISLAND_HOVER);
    if (g_island.expanded) {
        g_island.Expand(false, GetTickCount64());
        IslandUpdate(false);
    }
    std::vector<PlayerWindow> windows;
    for (HWND h : ZOrderedAppWindows())
        windows.push_back(g_playerWindow(h));
    const int best = PickPlayer(windows, source, title);
    if (best < 0) {
        // Sem janela, o app está recolhido perto do relógio: pedir para abri-lo mostra a que ele
        // já tem. Um navegador não, porque abriria uma janela nova.
        AppPtr app = FindAumid(source);
        for (auto i = Db.byAumid.begin(); !app && i != Db.byAumid.end(); ++i)
            if (!_wcsicmp(PathFindFileNameW(i->second->target.c_str()), source.c_str()))
                app = i->second;
        if (app && !IsBrowser(PathFindFileNameW(app->target.c_str())))
            LaunchApp(app);
        return;
    }
    const HWND found = windows[best].hwnd;
    // O título da janela é o da aba à mostra: se não é ele, a música está em outra.
    if (!IsBrowser(windows[best].exe) || Mentions(windows[best].title, title))
        return PlayerShow(found);
    std::vector<HWND> browsers;
    for (auto& w : windows)
        if (Lower(w.exe) == Lower(windows[best].exe))
            browsers.push_back(w.hwnd);
    std::thread([browsers, title, artist, found] {
        HWND tab = nullptr;
        if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
            try {
                tab = g_playerTab(browsers, title, artist);
            } catch (...) {
                Wh_Log(L"A procura da aba falhou");
            }
            CoUninitialize();
        }
        NewsLater([show = tab ? tab : found] { PlayerShow(show); });
    }).detach();
}

////////////////////////////////////////////////////////////////////////////////
// Interface do Iniciar

static void SizeSpot() {
    if (!N.p.Open() || !N.spot)
        return;
    size_t n = N.q.s.empty() ? 0 : std::min<size_t>(Results().size(), 9);
    float h = 58 + (n ? n * 46.f + 17 : 0);
    if (h != N.p.h)
        N.p.Place(kSpotW, h, N.p.x, N.p.y);
}

// O menu tem a altura do conteúdo, até o espaço livre acima do Dock.
// Linhas necessárias para `n` itens, com `per` em cada uma.
static int LinesFor(size_t n, int per) { return ((int)n + per - 1) / per; }

static float StartHeight(float& below) {
    const Screen at = N.p.Open() ? N.p.at : g_at;
    float mh = (at.mon.bottom - at.mon.top) / at.scale, above = (BarOn(at) ? S.barHeight : 0) + 10.f;
    below = S.dock && SameScreen(at, D.at) ? (DockHeight() + DockMargin()) / at.scale + 12 : 14;
    float h = 104 + LinesFor(N.pins.size(), 6) * kCellH + 16 + 58;
    if (!N.recent.empty())
        h += 32 + LinesFor(N.recent.size(), 2) * 50.f;
    return ceilf(std::min(std::clamp(h, kStartMin, kStartMax), mh - below - above));
}

static void SizeStart() {
    if (!N.p.Open() || N.spot || N.all)
        return;
    float below, h = StartHeight(below);
    if (h != N.p.h)
        N.p.Place(kStartW, h, N.p.x, N.p.at.mon.bottom - (int)((below + h) * N.p.at.scale));
}

static void AppMenu(AppPtr a) {
    bool pinned = std::find(N.pins.begin(), N.pins.end(), a) != N.pins.end();
    bool dock = false;
    for (auto& i : D.items)
        dock |= i->key == a->key && i->pinned;
    Menu m{{Tr(L"Abrir", L"Open"), L"", [a] { LaunchApp(a); }},
           {Tr(L"Executar como Administrador", L"Run as Administrator"), L"", [a] { LaunchApp(a, L"runas"); }},
           {},
           {Tr(L"Manter no Iniciar", L"Keep in Start"), L"", [a, pinned] {
                if (pinned)
                    std::erase(N.pins, a);
                else
                    N.pins.push_back(a);
                StorePins();
                SizeStart();
                N.p.Paint();
            }, true, pinned},
           {Tr(L"Manter no Dock", L"Keep in Dock"), L"", [a, dock] { PinToDock(a->key, !dock); }, S.dock, dock}};
    if (pinned && !N.all && N.pins.front() != a)
        m.push_back({Tr(L"Mover para o Início", L"Move to Front"), L"", [a] {
                         std::erase(N.pins, a);
                         N.pins.insert(N.pins.begin(), a);
                         StorePins();
                         N.p.Paint();
                     }});
    m.push_back({});
    m.push_back({Tr(L"Desinstalar…", L"Uninstall…"), L"", [] { Launch(L"ms-settings:appsfeatures"); }});
    POINT pt;
    GetCursorPos(&pt);
    OpenPopup(m, pt.x, pt.y, 2000, false);
}

////////////////////////////////////////////////////////////////////////////////
// Ações sobre um arquivo

static BOOL CALLBACK AnyVisible(HWND h, LPARAM found) {
    if (!IsWindowVisible(h))
        return TRUE;
    *(bool*)found = true;
    return FALSE;
}

// Várias ações do shell (compactar, propriedades, mover) continuam depois da
// chamada: a thread fica até ninguém mais precisar dela.
static void ShellJob(std::function<void()> job) {
    std::thread([job] {
        if (FAILED(OleInitialize(nullptr)))
            return;
        long refs = 0;
        {
            com_ptr<IUnknown> ref;
            if (SUCCEEDED(SHCreateThreadRef(&refs, ref.put())))
                SHSetThreadRef(ref.get());
            job();
            SHSetThreadRef(nullptr);
        }
        auto open = [] {
            bool any = false;
            EnumThreadWindows(GetCurrentThreadId(), AnyVisible, (LPARAM)&any);
            return any;
        };
        ULONGLONG settle = GetTickCount64() + 2000;  // tempo para a janela aparecer
        while (refs > 0 || GetTickCount64() < settle || open()) {
            MsgWaitForMultipleObjects(0, nullptr, FALSE, 200, QS_ALLINPUT);
            MSG m;
            while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
        }
        OleUninitialize();
    }).detach();
}

static HGLOBAL GlobalCopy(const void* data, size_t bytes) {
    HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (g) {
        memcpy(GlobalLock(g), data, bytes);
        GlobalUnlock(g);
    }
    return g;
}

static void SetClipboard(std::initializer_list<std::pair<UINT, HGLOBAL>> formats) {
    bool open = false;
    for (int i = 0; i < 10 && !(open = OpenClipboard(g_ctl)); i++)
        Sleep(20);  // outro programa pode estar usando
    if (open)
        EmptyClipboard();
    for (auto& [format, data] : formats)
        if (!open || !SetClipboardData(format, data))
            GlobalFree(data);
    if (open)
        CloseClipboard();
}

// Do jeito que o Explorador faz: a lista de arquivos e a intenção de copiar ou mover.
static void CopyFileToClipboard(const std::wstring& path, bool cut) {
    std::vector<BYTE> drop(sizeof(DROPFILES) + (path.size() + 2) * sizeof(WCHAR));
    auto* d = (DROPFILES*)drop.data();
    d->pFiles = sizeof(DROPFILES);
    d->fWide = TRUE;
    memcpy(d + 1, path.c_str(), path.size() * sizeof(WCHAR));
    DWORD effect = cut ? DROPEFFECT_MOVE : DROPEFFECT_COPY | DROPEFFECT_LINK;
    SetClipboard({{CF_HDROP, GlobalCopy(drop.data(), drop.size())}, {RegisterClipboardFormatW(CFSTR_PREFERREDDROPEFFECT), GlobalCopy(&effect, sizeof effect)}});
}

static void CopyTextToClipboard(const std::wstring& text) {
    SetClipboard({{CF_UNICODETEXT, GlobalCopy(text.c_str(), (text.size() + 1) * sizeof(WCHAR))}});
}

static void CopyPathToClipboard(const std::wstring& path) { CopyTextToClipboard(L"\"" + path + L"\""); }

static com_ptr<IShellItem> ItemOf(const std::wstring& path) {
    com_ptr<IShellItem> it;
    SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(it.put()));
    return it;
}

// A mesma "Pasta compactada" do menu Enviar para: cria o .zip ao lado do arquivo.
static void CompressFile(const std::wstring& path) {
    ShellJob([path] {
        static const CLSID zipFolder = {0x888DCA60, 0xFC0A, 0x11CF, {0x8F, 0x0F, 0x00, 0xC0, 0x4F, 0xD7, 0xD0, 0x62}};
        auto item = ItemOf(path);
        com_ptr<IDataObject> data;
        com_ptr<IDropTarget> zip;
        if (!item || FAILED(item->BindToHandler(nullptr, BHID_DataObject, IID_PPV_ARGS(data.put()))) ||
            FAILED(CoCreateInstance(zipFolder, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(zip.put()))))
            return;
        DWORD effect = DROPEFFECT_COPY;
        if (SUCCEEDED(zip->DragEnter(data.get(), MK_LBUTTON, {}, &effect))) {
            effect = DROPEFFECT_COPY;
            zip->Drop(data.get(), MK_LBUTTON, {}, &effect);
        }
    });
}

static void RecycleFile(const std::wstring& path) {
    ShellJob([path] {
        com_ptr<IFileOperation> op;
        auto item = ItemOf(path);
        if (!item || FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(op.put()))))
            return;
        // Avisa antes se o arquivo não couber na Lixeira e fosse apagado de vez.
        op->SetOperationFlags(FOFX_RECYCLEONDELETE | FOF_ALLOWUNDO | FOF_WANTNUKEWARNING);
        if (SUCCEEDED(op->DeleteItem(item.get(), nullptr)))
            op->PerformOperations();
    });
}

// A tela de compartilhamento do Windows, a mesma do Explorador.
static void ShareFile(const std::wstring& path) {
    namespace dt = winrt::Windows::ApplicationModel::DataTransfer;
    static HWND owner;
    static dt::DataTransferManager manager{nullptr};
    static winrt::event_token token;
    try {
        if (owner) {
            manager.DataRequested(token);
            DestroyWindow(owner);
        }
        // A tela se abre sobre uma janela nossa; esta fica invisível no centro.
        owner = CreateWindowExW(WS_EX_TOOLWINDOW, L"STATIC", L"", WS_POPUP, (g_at.mon.left + g_at.mon.right) / 2, (g_at.mon.top + g_at.mon.bottom) / 2, 1, 1, nullptr, nullptr, g_inst, nullptr);
        ShowWindow(owner, SW_SHOW);
        SetForegroundWindow(owner);
        auto interop = winrt::get_activation_factory<dt::DataTransferManager, IShareInterop>();
        manager = nullptr;
        winrt::check_hresult(interop->GetForWindow(owner, winrt::guid_of<dt::IDataTransferManager>(), winrt::put_abi(manager)));
        token = manager.DataRequested([path](auto&&, dt::DataRequestedEventArgs const& args) {
            auto request = args.Request();
            request.Data().Properties().Title(PathFindFileNameW(path.c_str()));
            auto deferral = request.GetDeferral();
            winrt::Windows::Storage::StorageFile::GetFileFromPathAsync(path).Completed([request, deferral](auto&& op, auto status) {
                try {
                    if (status == winrt::Windows::Foundation::AsyncStatus::Completed) {
                        auto items = winrt::single_threaded_vector<winrt::Windows::Storage::IStorageItem>();
                        items.Append(op.GetResults());
                        request.Data().SetStorageItems(items);
                    } else {
                        request.FailWithDisplayText(Tr(L"Não foi possível abrir o arquivo.", L"The file could not be opened."));
                    }
                } catch (...) {
                }
                deferral.Complete();
            });
        });
        winrt::check_hresult(interop->ShowShareUIForWindow(owner));
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Compartilhar falhou: %08x", (unsigned)e.code());
    }
}

// O menu de contexto de um arquivo; `link` é o atalho em Recentes, se houver.
static void FileMenu(const std::wstring& path, const std::wstring& link) {
    auto close = [](std::function<void()> f) {
        return [f] {
            CloseStart();
            f();
        };
    };
    Menu m{{Tr(L"Abrir", L"Open"), L"", [path] { Launch(path); }},
           {Tr(L"Abrir Com…", L"Open With…"), L"", close([path] {
                ShellJob([path] {
                    OPENASINFO info{path.c_str(), nullptr, OAIF_EXEC | OAIF_ALLOW_REGISTRATION};
                    SHOpenWithDialog(nullptr, &info);
                });
            })},
           {},
           {Tr(L"Copiar", L"Copy"), L"", close([path] { CopyFileToClipboard(path, false); })},
           {Tr(L"Recortar", L"Cut"), L"", close([path] { CopyFileToClipboard(path, true); })},
           {Tr(L"Copiar como Caminho", L"Copy as Path"), L"", close([path] { CopyPathToClipboard(path); })},
           {},
           {Tr(L"Compartilhar…", L"Share…"), L"", close([path] { ShareFile(path); })},
           {Tr(L"Compactar em ZIP", L"Compress to ZIP"), L"", close([path] { CompressFile(path); }), !std::wstring_view(PathFindExtensionW(path.c_str())).ends_with(L".zip")},
           {},
           {Tr(L"Mostrar no Explorador", L"Show in File Explorer"), L"", close([path] { Open(L"explorer.exe", (L"/select,\"" + path + L"\"").c_str()); })},
           {Tr(L"Propriedades", L"Properties"), L"", close([path] { ShellJob([path] { SHObjectProperties(nullptr, SHOP_FILEPATH, path.c_str(), nullptr); }); })},
           {}};
    if (!link.empty())
        m.push_back({Tr(L"Remover dos Recentes", L"Remove from Recent"), L"", [link] {
                         DeleteFileW(link.c_str());
                         std::erase_if(N.recent, [&](const Recent& r) { return r.link == link; });
                         SizeStart();
                         N.p.Paint();
                     }});
    m.push_back({Tr(L"Mover para a Lixeira", L"Move to Recycle Bin"), L"", close([path] { RecycleFile(path); })});
    POINT pt;
    GetCursorPos(&pt);
    OpenPopup(m, pt.x, pt.y, 2002, false);
}

static void AppCell(Canvas& c, const AppPtr& a, float x, float y, bool sel) {
    Panel& p = N.p;
    Rect r{x + 3, y + 1, x + kCell - 3, y + kCellH - 3};
    if (sel)
        c.Plate(r, 13, p.Down(r) ? T.off : T.hover, true);
    else
        p.Light(r, 13, true);
    float t = 56, tx = x + (kCell - t) / 2;
    AppTile(c, a, {tx, y + 8, tx + t, y + 8 + t});
    c.Center(a->name, {x + 7, y + 67, x + kCell - 7, y + 88}, 12, T.text);
    p.Add(r, [a] { LaunchApp(a); }, {}, [a] { AppMenu(a); });
}

static void HitRow(Canvas& c, const Hit& h, Rect r, bool sel) {
    Panel& p = N.p;
    if (sel)
        c.Fill(r, 11, C(AccentColor()));
    else
        p.Light(r, 11);
    auto col = sel ? OnAccent() : T.text;
    Rect ic{r.left + 9, r.top + 6, r.left + 41, r.bottom - 6};
    if (h.app)
        AppTile(c, h.app, ic);
    else if (h.icon)
        DrawBitmap(c, *h.icon, {ic.left + 2, ic.top + 2, ic.right - 2, ic.bottom - 2});
    else if (h.glyph) {
        if (!g_hc.on)  // com contraste, só o desenho
            c.Fill({ic.left + 1, ic.top + 1, ic.right - 1, ic.bottom - 1}, 7.5f, !h.copy.empty() ? C(0xFF9500) : h.kind == L"Web" ? C(0x34C759) : C(0x8E8E93));
        c.Icon(h.glyph, ic, 15.5f, g_hc.on ? col : C(0xFFFFFF));
    }
    c.Text(h.title, {r.left + 52, r.top, r.right - 82, r.bottom - 1}, 14, col, 500);
    c.Right(h.kind, {r.left, r.top, r.right - 14, r.bottom - 1}, 12, sel ? OnAccent(.8f) : T.dim);
    std::function<void()> context;
    DWORD at = h.app || h.kind == L"Web" ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(h.target.c_str());
    if (h.app)
        context = [a = h.app] { AppMenu(a); };
    else if (at != INVALID_FILE_ATTRIBUTES && !(at & FILE_ATTRIBUTE_DIRECTORY))
        context = [path = h.target] { FileMenu(path, L""); };
    p.Add(r, [h] { OpenHit(h); }, {}, context);
}

static void PowerMenu(float x, float y) {
    OpenPopup({{Tr(L"Bloquear", L"Lock"), L"Win+L", [] { CloseStart(); LockWorkStation(); }},
               {Tr(L"Repouso", L"Sleep"), L"", [] { CloseStart(); Suspend(); }},
               {},
               {Tr(L"Reiniciar…", L"Restart…"), L"", [] { ConfirmPower(true); }},
               {Tr(L"Desligar…", L"Shut Down…"), L"", [] { ConfirmPower(false); }},
               {},
               {Tr(L"Encerrar Sessão…", L"Sign Out…"), L"", ConfirmSignOut}},
              N.p.x + (int)(x * N.p.at.scale), N.p.y + (int)(y * N.p.at.scale), 2001, true);
}

static void Header(Canvas& c, float y, PCWSTR text) {
    c.Text(text, {30, y, 400, y + 26}, 13.5f, T.text, 700);
}

// A lista do Iniciar, como está na tela agora: os fixados e recentes, todos os apps ou o que a
// busca achou. Desenha o que cruzar a faixa entre `from` e `to` e devolve a altura total.
static float PaintList(Canvas& c, float W, float top, float x0, bool searching, float from, float to) {
    Panel& p = N.p;
    float y = top - N.scroll;
    auto visible = [&](float a, float b) { return b > from && a < to; };
    if (searching) {
        auto v = Results();
        PCWSTR group = nullptr;
        for (size_t i = 0; i < v.size(); i++) {
            PCWSTR g = v[i].group ? v[i].group : i == 0 && v[i].kind != L"Web" ? Tr(L"Melhor Resultado", L"Top Hit") : i < N.hits.size() ? Tr(L"Apps e Ajustes", L"Apps & Settings") : v[i].kind == L"Web" ? L"Web" : Tr(L"Arquivos", L"Files");
            if (!group || wcscmp(g, group)) {
                c.Text(g, {30, y + 4, W, y + 28}, 12, T.dim, 600);
                y += 30;
                group = g;
            }
            HitRow(c, v[i], {20, y, W - 20, y + 44}, (int)i == N.sel);
            y += 46;
        }
    } else if (N.all) {
        std::wstring letter;
        int col = 0;
        for (size_t i = 0; i < N.apps.size(); i++) {
            auto& a = N.apps[i];
            WCHAR ch = a->find.empty() ? L'#' : a->find[0];
            std::wstring l = IsCharAlphaW(ch) ? std::wstring(1, ch) : L"#";
            CharUpperBuffW(l.data(), 1);
            if (l != letter) {
                if (col)
                    y += kCellH;
                col = 0;
                letter = l;
                if (visible(y, y + 30)) {
                    c.Text(l, {30, y + 3, 80, y + 27}, 13, T.dim, 700);
                    c.HLine(50, W - 28, y + 15, T.line);
                }
                y += 30;
            } else if (col == 6) {
                y += kCellH;
                col = 0;
            }
            if (visible(y, y + kCellH))
                AppCell(c, a, x0 + col * kCell, y, (int)i == N.sel);
            if ((int)i == N.sel)
                N.selY = y + N.scroll - top;
            col++;
        }
        y += kCellH;
    } else {
        for (size_t i = 0; i < N.pins.size(); i++) {
            int row = (int)i / 6;
            float cy = y + row * kCellH;
            if (visible(cy, cy + kCellH))
                AppCell(c, N.pins[i], x0 + i % 6 * kCell, cy, (int)i == N.sel);
            if ((int)i == N.sel)
                N.selY = cy + N.scroll - top;
        }
        y += LinesFor(N.pins.size(), 6) * kCellH + 8;
        if (!N.recent.empty()) {
            Header(c, y, Tr(L"Recentes", L"Recent"));
            y += 32;
            for (size_t i = 0; i < N.recent.size(); i++) {
                auto& f = N.recent[i];
                float half = (W - 48) / 2;
                int column = (int)i % 2, row = (int)i / 2;
                Rect r{24 + column * half, y + row * 50.f, 24 + (column + 1) * half - 4, y + row * 50.f + 47};
                p.Light(r, 11);
                if (f.icon)
                    DrawBitmap(c, *f.icon, {r.left + 10, r.top + 8, r.left + 41, r.top + 39});
                c.Text(f.name, {r.left + 51, r.top + 6, r.right - 8, r.top + 25}, 13, T.text, 500);
                c.Text(f.when, {r.left + 51, r.top + 23, r.right - 8, r.top + 41}, 11.5f, T.dim);
                p.Add(r, [path = f.path] { Launch(path); }, {}, [path = f.path, link = f.link] { FileMenu(path, link); });
            }
            y += LinesFor(N.recent.size(), 2) * 50.f;
        }
        y += 8;
    }
    return y + N.scroll - top;
}

static void PaintStart(Canvas& c) {
    Panel& p = N.p;
    const float W = p.w, H = p.h;
    bool searching = !N.q.s.empty();
    if (N.spot) {
        c.Icon(L"\uE721", {14, 0, 50, 57}, 20, T.dim);
        N.q.Draw(c, {56, 0, W - 20, 57}, 21, Tr(L"Buscar", L"Search"), true, T.text, T.dim, &p.caretAt);
        if (searching) {
            c.HLine(0, W, 58, T.line);
            auto v = Results();
            float y = 67;
            for (size_t i = 0; i < v.size() && i < 9; i++, y += 46)
                HitRow(c, v[i], {9, y, W - 9, y + 44}, (int)i == N.sel);
        }
        return;
    }
    // Campo de busca
    Rect box{22, 20, W - 22, 58};
    c.Plate(box, 11, T.dark ? C(0xFFFFFF, .10f) : C(0xFFFFFF, .72f));
    c.Stroke({box.left + .5f, box.top + .5f, box.right - .5f, box.bottom - .5f}, 10.5f, searching ? C(AccentColor(), .75f) : T.line, searching ? 1.6f : 1);
    c.Icon(L"\uE721", {box.left + 6, box.top, box.left + 38, box.bottom}, 14.5f, T.dim);
    N.q.Draw(c, {box.left + 40, box.top, box.right - 40, box.bottom - 1}, 14.5f, Tr(L"Buscar apps, ajustes e arquivos", L"Search apps, settings and files"), true, T.text, T.dim,
             &p.caretAt);
    if (searching) {
        Rect x{box.right - 32, box.top + 7, box.right - 8, box.top + 31};
        c.Dot((x.left + x.right) / 2, (x.top + x.bottom) / 2, 8.5f, T.dim);
        c.Icon(L"\uE711", x, 8, Ground(T.dark ? C(0x22252C) : C(0xFFFFFF)));
        p.Add(x, [] { N.q.Set(L""); Search(); N.p.Paint(); });
    }
    const float foot = H - 58, x0 = (W - kCell * 6) / 2;
    float top = 70;
    // Título fixo acima da área rolável
    if (!searching) {
        Header(c, 72, N.all ? Tr(L"Todos os Apps", L"All Apps") : Tr(L"Fixados", L"Pinned"));
        std::wstring t = N.all ? Tr(L"Fixados", L"Pinned") : Tr(L"Todos os Apps", L"All Apps");
        float tw = TextWidth(t, 12.5f, 500) + 34;
        Rect b{W - 24 - tw, 72, W - 24, 98};
        c.Plate(b, 8, p.Hover(b) ? T.tileHot : T.off, p.Hover(b));
        if (N.all)
            c.Icon(L"\uE76B", {b.left + 5, b.top, b.left + 21, b.bottom}, 9.5f, T.text);
        else
            c.Icon(L"\uE76C", {b.right - 21, b.top, b.right - 5, b.bottom}, 9.5f, T.text);
        c.Text(t, {b.left + (N.all ? 23 : 11), b.top, b.right, b.bottom - 1}, 12.5f, T.text, 500);
        p.Add(b, [] { N.all = !N.all; N.scroll = N.target = 0; N.sel = -1; SizeStart(); N.p.Paint(); });
        top = 104;
    }
    // Área rolável
    p.Roll({0, top, W, foot}, N.scroll, N.limit, [W, top, x0, searching](Canvas& c, float from, float to) { return PaintList(c, W, top, x0, searching, from, to); });
    // Rodapé
    c.HLine(0, W, foot, T.line);
    float nw = std::min(TextWidth(N.user, 13.5f, 500), 260.f);
    Rect u{18, foot + 9, 18 + 48 + nw + 12, H - 9};
    p.Light(u, 11);
    Rect face{u.left + 6, foot + 14, u.left + 36, foot + 44};
    if (N.face)
        c.Clip(face, 15, [&] { DrawBitmap(c, *N.face, face, true); });
    else
        RoundIcon(c, face.left + 15, face.top + 15, 15, L"\uE77B", false);
    c.Text(N.user, {face.right + 10, foot, u.right, H - 1}, 13.5f, T.text, 500);
    p.Add(u, [] {
        OpenPopup({{Tr(L"Ajustes da Conta…", L"Account Settings…"), L"", [] { Launch(L"ms-settings:yourinfo"); }}, {}, {Tr(L"Bloquear", L"Lock"), L"Win+L", [] { CloseStart(); LockWorkStation(); }}, {Tr(L"Encerrar Sessão…", L"Sign Out…"), L"", ConfirmSignOut}},
                  N.p.x + (int)(110 * N.p.at.scale), N.p.y + (int)((N.p.h - 52) * N.p.at.scale), 2003, true);
    });
    const struct {
        PCWSTR glyph;
        void (*act)();
    } btn[] = {{L"\uE8B7", [] { Launch(L"shell:::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}"); }}, {L"\uE713", [] { Launch(L"ms-settings:"); }}, {L"\uE7E8", [] { PowerMenu(N.p.w - 40, N.p.h - 52); }}};
    for (int i = 0; i < 3; i++) {
        Rect r{W - 138 + i * 40.f, foot + 11, W - 102 + i * 40.f, H - 11};
        p.Light(r, 10);
        c.Icon(btn[i].glyph, r, 16.5f, T.text);
        p.Add(r, btn[i].act);
    }
}

// Um quadro da rolagem do Iniciar. Devolve se ela continua.
static bool StartScrollFrame() {
    N.target = std::clamp(N.target, 0.f, N.limit);  // a lista pode ter encolhido
    if (!N.p.Open() || N.scroll == N.target)
        return false;
    double now = Millis();
    float dt = (float)std::clamp((now - N.scrolledAt) / 1000, 0., .05);
    N.scrolledAt = now;
    float next = N.scroll + (N.target - N.scroll) * (1 - expf(-dt * 25));
    // Em pixels inteiros: a folha movida e um desenho novo caem no mesmo lugar.
    next = roundf(next * N.p.at.scale) / N.p.at.scale;
    if (next == N.scroll)
        next += (N.target > N.scroll ? 1 : -1) / N.p.at.scale;
    N.scroll = fabsf(N.target - next) < 1 || (N.target - next) * (N.target - N.scroll) < 0 ? N.target : next;
    N.p.Scrolled();
    return N.scroll != N.target;
}

static void ScrollTo(float v) {
    bool moving = N.scroll != N.target;
    N.target = std::clamp(v, 0.f, N.limit);
    if (!N.p.Open() || N.scroll == N.target)
        return;
    if (ReduceMotion() || !StartFrames()) {
        N.scroll = N.target;
        N.p.Paint();
    } else if (!moving) {
        N.scrolledAt = Millis();
    }
}

static void StartKey(UINT m, WPARAM w) {
    if (m == WM_TIMER) {
        if (w == 1) {  // só a camada do cursor
            N.q.blink = !N.q.blink;
            N.p.Blink(N.q.blink);
            return;
        }
        N.p.Paint();
        return;
    }
    bool searching = !N.q.s.empty();
    int n = searching ? (int)Results().size() : (int)(N.spot ? 0 : N.all ? N.apps.size() : N.pins.size());
    if (m == WM_KEYDOWN) {
        switch (w) {
            case VK_ESCAPE:
                if (P.win.hwnd)
                    return;
                if (searching && !N.spot) {
                    N.q.Set(L"");
                    Search();
                    N.p.Paint();
                } else {
                    RunLater(CloseStart);
                }
                return;
            case VK_RETURN:
                if (P.win.hwnd)
                    return;
                if (searching && N.sel >= 0 && N.sel < n)
                    RunLater([h = Results()[(size_t)N.sel]] { OpenHit(h); });
                else if (!searching && N.sel >= 0 && N.sel < n)
                    RunLater([a = (N.all ? N.apps : N.pins)[(size_t)N.sel]] { LaunchApp(a); });
                return;
            case VK_TAB:
                if (!N.spot && !searching) {
                    N.all = !N.all;
                    N.scroll = N.target = 0;
                    N.sel = -1;
                    N.p.Paint();
                }
                return;
            case VK_PRIOR:
            case VK_NEXT:
                ScrollTo(N.target + (w == VK_NEXT ? 380 : -380));
                return;
            case VK_UP:
            case VK_DOWN:
            case VK_LEFT:
            case VK_RIGHT: {
                bool side = w == VK_LEFT || w == VK_RIGHT;
                if (P.win.hwnd || (searching && side) || !n)
                    break;
                int step = (w == VK_DOWN || w == VK_RIGHT ? 1 : -1) * (side || searching ? 1 : 6);
                N.sel = N.sel < 0 ? 0 : std::clamp(N.sel + step, 0, n - 1);
                N.p.Paint();
                if (!searching) {
                    float view = N.p.h - 58 - 104;
                    if (N.selY < N.target)
                        ScrollTo(N.selY);
                    else if (N.selY + kCellH > N.target + view)
                        ScrollTo(N.selY + kCellH - view);
                }
                return;
            }
        }
    }
    if (m != WM_KEYDOWN && m != WM_CHAR)
        return;
    std::wstring before = N.q.s;
    if (N.q.Key(m, w)) {
        if (N.q.s != before) {
            Search();
            SizeSpot();
        }
        N.p.Paint();
    }
}

// Programas instalados ou removidos depois do logon aparecem na próxima vez que o menu abrir.
// O Windows avisa quando um app é instalado ou removido: atalhos no menu Iniciar (programas) e
// a lista de pacotes do usuário (apps da Store). Com os avisos ligados, abrir o Iniciar só relê
// a lista quando algo mudou ou, por garantia, de cinco em cinco minutos.
struct AppSource {
    HANDLE handle = nullptr, wait = nullptr;  // o aviso de uma pasta, ou o evento de uma chave
    HKEY key = nullptr;
};
std::vector<AppSource*> g_appSources;
std::atomic<bool> g_appsChanged;

// Cada vigia avisa uma vez só. A releitura que o aviso provoca as refaz: uma pasta que sumisse
// ficaria avisando sem parar.
static void CALLBACK AppSourceChanged(void*, BOOLEAN) {
    g_appsChanged = true;
}

static void StopAppWatch() {
    for (auto* s : g_appSources) {
        if (s->wait)
            UnregisterWaitEx(s->wait, INVALID_HANDLE_VALUE);
        if (s->key)
            RegCloseKey(s->key), CloseHandle(s->handle);
        else
            FindCloseChangeNotification(s->handle);
        delete s;
    }
    g_appSources.clear();
}

static void WatchApps() {
    StopAppWatch();
    auto from = g_calls.sources();
    auto add = [](AppSource s) {
        auto* p = new AppSource(s);
        if (!RegisterWaitForSingleObject(&p->wait, p->handle, AppSourceChanged, nullptr, INFINITE, WT_EXECUTEONLYONCE))
            p->wait = nullptr;
        g_appSources.push_back(p);
    };
    for (auto& folder : from.folders)
        if (HANDLE h = FindFirstChangeNotificationW(folder.c_str(), TRUE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE);
            h != INVALID_HANDLE_VALUE)
            add({h});
    if (from.packages.empty())
        return;
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, from.packages.c_str(), 0, KEY_NOTIFY, &key))
        return;
    HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!event || RegNotifyChangeKeyValue(key, TRUE, REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_THREAD_AGNOSTIC, event, TRUE)) {
        if (event)
            CloseHandle(event);
        RegCloseKey(key);
        return;
    }
    add({event, nullptr, key});
}

static void ReloadApps() {
    static ULONGLONG last = 0;
    ULONGLONG now = GetTickCount64();
    bool changed = g_appsChanged.exchange(false);
    if (last && !changed && now - last < (g_appSources.empty() ? 30000u : 300000u))
        return;
    last = now;
    if (changed)
        WatchApps();  // antes de ler: o que mudar durante a leitura conta
    std::thread([] {
        ComThread com;
        auto* out = new AppDb(g_calls.apps());
        if (!PostMessageW(g_ctl, WM_APP_ICONS, DATA_APPS, (LPARAM)out))
            delete out;
    }).detach();
}

static void ToggleStart(bool spotlight) {
    if (N.p.Open()) {
        bool same = N.spot == spotlight && SameScreen(N.p.at, g_at);  // em outra tela, vem para esta
        CloseStart();
        if (same)
            return;
    } else if (N.closedOn == g_at.name && GetTickCount64() - N.closedAt < 220) {
        return;  // o mesmo clique acabou de fechar o menu
    }
    ClosePopup();
    CloseControl();
    IslandYield(false);
    g_alert.Close();
    LoadUser();
    ReloadApps();
    if (!spotlight)
        LoadRecent();
    N.spot = spotlight;
    N.all = false;
    N.scroll = N.target = 0;
    N.sel = -1;
    N.hits.clear();
    N.files.clear();
    N.q = {};
    N.p.paint = PaintStart;
    N.p.key = StartKey;
    N.p.wheel = [](float d) { ScrollTo(N.target - d * 96); };
    N.p.lost = [] {
        if (N.p.Open() && GetForegroundWindow() != N.p.win.hwnd)
            CloseStart();
    };
    const Screen at = g_at;
    float mw = (at.mon.right - at.mon.left) / at.scale, mh = (at.mon.bottom - at.mon.top) / at.scale;
    if (spotlight) {
        N.p.radius = 18;
        N.p.Show(kSpotW, 58, at.mon.left + (int)((mw - kSpotW) / 2 * at.scale), at.mon.top + (int)(mh * .2f * at.scale), true);
    } else {
        N.p.radius = 24;
        float below, h = StartHeight(below);
        N.p.Show(kStartW, h, at.mon.left + (int)((mw - kStartW) / 2 * at.scale), at.mon.bottom - (int)((below + h) * at.scale), true);
    }
    SetTimer(N.p.win.hwnd, 1, GetCaretBlinkTime() == INFINITE ? 530 : GetCaretBlinkTime(), nullptr);
    UpdateDockVisibility();
    UpdateWidgetVisibility();
}

static void UpdateForeground();

// A lista de apps chegou (ou demorou demais): entram o Dock e, com ele, a saída da barra de
// tarefas.
static void AppsReady() {
    g_appsPending = false;
    KillTimer(g_ctl, TIMER_APPS);
    g_resolved.clear();  // o que foi visto antes da lista só tinha o caminho do programa
    g_pinsData.clear();
    ApplySystemChanges();
    LoadStartPins();
    if (S.dock && G && !D.win.hwnd) {
        CreateDock();
        CheckTrash(true);
    }
    UpdateForeground();
    SizeStart();
    if (N.p.Open())
        N.p.Paint();
}

static void OnStartData(int kind, LPARAM l) {
    switch (kind) {
        case DATA_ICON: {
            std::unique_ptr<IconMsg> m((IconMsg*)l);
            if (m->size != kDockIconPx) {
                m->app->small = m->icon;
                if (Q.p.Open() && Q.page == PAGE_SOUND)  // o ícone de um app com som
                    Q.p.Paint();
                break;
            }
            m->app->dockIcon = m->icon ? App::NotAsked : App::NoIcon;
            m->app->icon = std::move(m->icon);
            for (auto& i : D.items)
                if (i->app == m->app)
                    DrawItem(*i);
            return;
        }
        case DATA_PINS: {
            std::unique_ptr<std::vector<std::wstring>> m((std::vector<std::wstring>*)l);
            Wh_SetIntValue(L"startImported", 1);
            if (m->empty() || !StoredList(L"startPins").empty())
                break;
            N.pins.clear();
            for (auto& t : *m)
                if (auto a = AppFromToken(t); a && std::find(N.pins.begin(), N.pins.end(), a) == N.pins.end())
                    N.pins.push_back(a);
            StorePins();
            Wh_Log(L"%d apps importados do Iniciar", (int)N.pins.size());
            break;
        }
        case DATA_RECENT: {
            std::unique_ptr<std::vector<Recent>> m((std::vector<Recent>*)l);
            N.recent = std::move(*m);
            break;
        }
        case DATA_FILES: {
            std::unique_ptr<FileMsg> m((FileMsg*)l);
            if (m->gen != g_searchGen)
                break;
            N.files = std::move(m->hits);
            SizeSpot();
            break;
        }
        case DATA_APPS: {
            std::unique_ptr<AppDb> m((AppDb*)l);
            bool changed = MergeApps(std::move(*m));
            if (g_appsPending) {  // a primeira leitura, na partida
                AppsReady();
                return;
            }
            if (!changed)
                return;
            g_resolved.clear();
            g_pinsData.clear();
            LoadStartPins();
            RefreshDock();
            break;
        }
    }
    SizeStart();
    if (N.p.Open())
        N.p.Paint();
}

static void ClosePanels() {
    CloseStart();
    CloseControl();
    CloseOsd();
    g_alert.Close();
    for (auto w : std::vector<GlassWin>(std::move(g_fading)))
        w.Destroy();
    g_fading.clear();
}

////////////////////////////////////////////////////////////////////////////////
// Teclado: tecla Windows, Win+S, Win+A e volume

enum { KEY_START, KEY_SEARCH, KEY_CONTROL, KEY_MUTE, KEY_VOLUP, KEY_VOLDOWN };
constexpr ULONG_PTR kKeyTag = 0x4D414355;
DWORD g_keyThread;

static void OnHotkey(int k) {
    // Pelo teclado, o Iniciar, a busca e a Central abrem na tela do mouse.
    if (k == KEY_START || k == KEY_SEARCH || k == KEY_CONTROL)
        g_at = MouseScreen();
    switch (k) {
        case KEY_START:
            ToggleStart(false);
            break;
        case KEY_SEARCH:
            ToggleStart(true);
            break;
        case KEY_CONTROL:
            ToggleControl(PAGE_MAIN, B_CONTROL);
            break;
        case KEY_MUTE:
            VolumeKey(0);
            break;
        case KEY_VOLUP:
            VolumeKey(1);
            break;
        case KEY_VOLDOWN:
            VolumeKey(-1);
            break;
    }
}

// Ao bloquear a tela, a tecla Windows é solta fora do alcance do gancho.
std::atomic<bool> g_desktopSwitched;

static void CALLBACK DesktopSwitched(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    g_desktopSwitched = true;
}

static LRESULT CALLBACK KeyHook(int code, WPARAM w, LPARAM l) {
    static bool win, combo, swallowed;
    auto* k = (KBDLLHOOKSTRUCT*)l;
    if (code != HC_ACTION || k->dwExtraInfo == kKeyTag)
        return CallNextHookEx(nullptr, code, w, l);
    DWORD vk = k->vkCode;
    bool down = w == WM_KEYDOWN || w == WM_SYSKEYDOWN;
    auto held = [](int v) { return GetAsyncKeyState(v) < 0; };
    auto post = [](int what) { PostMessageW(g_ctl, WM_APP_HOTKEY, (WPARAM)what, 0); };
    bool isWin = vk == VK_LWIN || vk == VK_RWIN;
    // Uma soltura perdida deixaria a tecla Windows "presa" até o próximo toque.
    if (g_desktopSwitched.exchange(false) || (win && (down || !isWin) && !held(VK_LWIN) && !held(VK_RWIN)))
        win = combo = swallowed = false;
    if (isWin) {
        if (down && !win) {
            win = true;
            swallowed = false;
            combo = held(VK_CONTROL) || held(VK_MENU) || held(VK_SHIFT);
        } else if (!down && win) {
            win = false;
            bool solo = !combo && !swallowed && S.startMenu && !g_focusFull;
            if (solo || swallowed) {
                // Uma tecla neutra antes de soltar impede o Iniciar original.
                INPUT in[3]{};
                for (auto& i : in) {
                    i.type = INPUT_KEYBOARD;
                    i.ki.wVk = 0xE8;
                    i.ki.dwExtraInfo = kKeyTag;
                }
                in[1].ki.dwFlags = KEYEVENTF_KEYUP;
                in[2].ki.wVk = (WORD)vk;
                in[2].ki.dwFlags = KEYEVENTF_KEYUP | KEYEVENTF_EXTENDEDKEY;
                SendInput(3, in, sizeof(INPUT));
                if (solo)
                    post(KEY_START);
                return 1;
            }
        }
    } else if (down && win) {
        bool plain = !combo && !held(VK_CONTROL) && !held(VK_MENU) && !held(VK_SHIFT);
        if (plain && ((vk == 'S' && S.startMenu) || vk == 'A')) {
            swallowed = true;
            post(vk == 'S' ? KEY_SEARCH : KEY_CONTROL);
            return 1;
        }
        combo = true;
    } else if (down && vk == VK_ESCAPE && S.startMenu && held(VK_CONTROL) && !held(VK_SHIFT) && !held(VK_MENU)) {
        post(KEY_START);
        return 1;
    } else if (S.osd && !g_fullscreen && !g_focusFull && (vk == VK_VOLUME_MUTE || vk == VK_VOLUME_UP || vk == VK_VOLUME_DOWN)) {
        if (down)
            post(vk == VK_VOLUME_MUTE ? KEY_MUTE : vk == VK_VOLUME_UP ? KEY_VOLUP : KEY_VOLDOWN);
        return 1;
    }
    return CallNextHookEx(nullptr, code, w, l);
}

static DWORD WINAPI KeyThread(void*) {
    HHOOK h = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHook, g_inst, 0);
    HWINEVENTHOOK desk = SetWinEventHook(EVENT_SYSTEM_DESKTOPSWITCH, EVENT_SYSTEM_DESKTOPSWITCH, nullptr, DesktopSwitched, 0, 0, WINEVENT_OUTOFCONTEXT);
    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0)
        DispatchMessageW(&m);
    if (desk)
        UnhookWinEvent(desk);
    UnhookWindowsHookEx(h);
    return 0;
}

static void StartKeyboardHook() {
    // Em uma thread só para isso, para nunca atrasar a digitação.
    CloseHandle(CreateThread(nullptr, 0, KeyThread, nullptr, 0, &g_keyThread));
}

static void StopKeyboardHook() {
    PostThreadMessageW(g_keyThread, WM_QUIT, 0, 0);
}

////////////////////////////////////////////////////////////////////////////////
// Cantos ativos: levar o mouse a um canto de uma tela faz uma ação. Vêm desligados.
//
// Nos cantos de cima quem percebe o mouse é a barra, que já está lá; nos de baixo, e onde não
// há barra, uma janela invisível de poucos pixels. Com o mouse longe dos cantos, nada roda.

constexpr UINT kCornerMs = 200;      // quanto o mouse espera no canto, para não agir de passagem
constexpr UINT kCornerOutMs = 500;  // depois de agir, de quanto em quanto se vê se ele saiu

struct CornerWin {
    HWND hwnd;
    Screen at;
    int corner;
};
std::vector<CornerWin> g_cornerWins;

// O canto em que o mouse está. Depois de agir, ele só volta a valer quando o mouse sair dali:
// senão, o que a ação abre ou o desbloqueio da tela disparariam de novo.
struct {
    bool waiting = false, done = false;
    int corner = 0;
    Screen at;
} g_corner;

static int CornerSide(const Screen& s) { return (int)(2 * s.scale + .5f); }

static RECT CornerRect(const Screen& s, int corner) {
    const int n = CornerSide(s);
    const LONG x = corner & 1 ? s.mon.right - n : s.mon.left, y = corner & 2 ? s.mon.bottom - n : s.mon.top;
    return {x, y, x + n, y + n};
}

static bool InCorner(const Screen& s, int corner) {
    POINT p{};
    const RECT r = CornerRect(s, corner);
    return GetCursorPos(&p) && PtInRect(&r, p);
}

// Há quanto tempo olhar de novo. Na tela bloqueada o Windows não diz onde o mouse está, e o
// canto continua valendo até ele dizer.
static void CornerTimerArm(UINT ms) { SetTimer(g_ctl, TIMER_CORNER, ms, nullptr); }

static void CornerLeft() {
    if (g_corner.waiting) {
        g_corner.waiting = false;
        KillTimer(g_ctl, TIMER_CORNER);
    } else if (g_corner.done && !InCorner(g_corner.at, g_corner.corner)) {
        g_corner.done = false;
        KillTimer(g_ctl, TIMER_CORNER);
    }
}

static void CornerEnter(const Screen& s, int corner) {
    if (S.corner[corner].empty())
        return;
    if (g_corner.done) {
        if (InCorner(g_corner.at, g_corner.corner))
            return;  // ainda não saiu de onde agiu
        g_corner.done = false;
    } else if (g_corner.waiting && g_corner.corner == corner && SameScreen(g_corner.at, s)) {
        return;
    }
    g_corner = {true, false, corner, s};
    CornerTimerArm(kCornerMs);
}

static void RunCorner() {
    g_corner.waiting = false;
    g_corner.done = true;
    CornerTimerArm(kCornerOutMs);
    const std::wstring what = S.corner[g_corner.corner];
    g_at = g_corner.at;
    ClosePopup();
    if (what == L"start" || what == L"search") {
        ToggleStart(what == L"search");
    } else if (what == L"control") {
        ToggleControl(PAGE_MAIN, B_CONTROL);
    } else if (what == L"notifications") {
        SendChord({VK_LWIN, 'N'});
    } else if (what == L"desktop") {
        SendChord({VK_LWIN, 'D'});
    } else if (what == L"taskview") {
        SendChord({VK_LWIN, VK_TAB});
    } else if (what == L"lock") {
        CloseControl();
        CloseStart();
        LockWorkStation();
    }
}

static void CornerTimer() {
    if (g_corner.done) {
        POINT p{};
        const RECT r = CornerRect(g_corner.at, g_corner.corner);
        if (GetCursorPos(&p) && !PtInRect(&r, p)) {
            g_corner.done = false;
            KillTimer(g_ctl, TIMER_CORNER);
        }
        return;
    }
    KillTimer(g_ctl, TIMER_CORNER);
    if (!g_corner.waiting)
        return;
    g_corner.waiting = false;
    // Com um botão apertado, a pessoa está arrastando outra coisa para lá.
    if (!g_locked && !g_drag.on && !Covered(g_corner.at) && GetAsyncKeyState(VK_LBUTTON) >= 0 && GetAsyncKeyState(VK_RBUTTON) >= 0 &&
        InCorner(g_corner.at, g_corner.corner))
        RunCorner();
}

// A barra avisa onde o mouse está, em pixels dela, que começa no canto da tela.
static void BarCorner(const Screen& s, POINT p) {
    const int n = CornerSide(s), w = s.mon.right - s.mon.left;
    if (p.y < n && (p.x < n || p.x >= w - n))
        CornerEnter(s, p.x < n ? 0 : 1);
    else
        CornerLeft();
}

// Um clique na barra é para o que está ali: o canto não age.
static void CornerClick() {
    if (g_corner.waiting) {
        g_corner.waiting = false;
        g_corner.done = true;
        CornerTimerArm(kCornerOutMs);
    }
}

static LRESULT CornerProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    const CornerWin* c = nullptr;
    for (auto& i : g_cornerWins)
        if (i.hwnd == h)
            c = &i;
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            if (c) {
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                CornerEnter(c->at, c->corner);
            }
            return 0;
        case WM_MOUSELEAVE:
            CornerLeft();
            return 0;
        case WM_LBUTTONUP:  // um clique no canto não espera
            if (c && !S.corner[c->corner].empty() && !(g_corner.done && InCorner(g_corner.at, g_corner.corner))) {
                g_corner = {false, false, c->corner, c->at};
                RunCorner();
            }
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

// Somem sob um app em tela cheia, e voltam para cima do que o Windows trouxe para a frente.
static void ShowCorners() {
    for (auto& c : g_cornerWins) {
        ShowWindow(c.hwnd, Covered(c.at) ? SW_HIDE : SW_SHOWNOACTIVATE);
        SetWindowPos(c.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

// Depois das barras: onde há uma, os cantos de cima são dela.
static void CreateCorners() {
    for (auto& s : g_screens)
        for (int i = 0; i < 4; i++) {
            if (S.corner[i].empty() || (i < 2 && BarOn(s)))
                continue;
            HWND h = MakeWindow(L"MacUI.Corner", SafeProc<CornerProc>, WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, WS_POPUP, CornerRect(s, i));
            SetLayeredWindowAttributes(h, 0, 1, LWA_ALPHA);  // invisível, mas ainda recebe o mouse
            g_cornerWins.push_back({h, s, i});
        }
    ShowCorners();
}

static void DestroyCorners() {
    if (g_ctl)
        KillTimer(g_ctl, TIMER_CORNER);
    for (auto& c : g_cornerWins)
        DestroyWindow(c.hwnd);
    g_cornerWins.clear();
    g_corner.waiting = false;  // o que já agiu continua esperando o mouse sair
}

////////////////////////////////////////////////////////////////////////////////
// Ciclo de vida

static void CALLBACK WinEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD);

HWINEVENTHOOK g_moveHook;
DWORD g_moveThread;

// Só interessa o movimento da janela ativa. Escutar o de todo o sistema acordaria esta
// thread a cada passo do mouse, que também conta como um objeto em movimento.
static void WatchMoves(HWND h) {
    DWORD pid = 0, tid = h ? GetWindowThreadProcessId(h, &pid) : 0;
    if (pid == GetCurrentProcessId())
        tid = 0;
    if (tid == g_moveThread)
        return;
    if (g_moveHook)
        UnhookWinEvent(g_moveHook);
    g_moveHook = tid ? SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, WinEvent, pid, tid, WINEVENT_OUTOFCONTEXT) : nullptr;
    g_moveThread = g_moveHook ? tid : 0;
}

HWND g_lastForeground;

// Tela cheia: a janela cobre o monitor inteiro e não é só uma maximizada.
static bool Covers(HWND h, const RECT& mon) {
    RECT r;
    if (!h || IsDesktop(h) || !IsWindowVisible(h) || IsIconic(h) || IsCloaked(h) || !GetWindowRect(h, &r))
        return false;
    LONG st = GetWindowLongW(h, GWL_STYLE), ex = GetWindowLongW(h, GWL_EXSTYLE);
    std::wstring c = ClassOf(h);
    return r.left <= mon.left && r.top <= mon.top && r.right >= mon.right && r.bottom >= mon.bottom &&
           !(IsZoomed(h) && (st & WS_CAPTION) == WS_CAPTION) && !(ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) &&
           c != L"Windows.UI.Core.CoreWindow" && c != L"XamlExplorerHostIslandWindow";
}

// `h`: a janela em foco, se não for nossa. Em cada tela, some o que há do MacUI sob um app em
// tela cheia. Com mais de um monitor, ele continua valendo enquanto a pessoa usa outra tela.
static void CheckFullscreen(HWND h) {
    RECT r{};
    const bool app = h && !IsDesktop(h) && GetWindowRect(h, &r);
    const size_t on = app ? ScreenIndexAt({(r.left + r.right) / 2, (r.top + r.bottom) / 2}) : g_screens.size();
    std::map<std::wstring, HWND> covering;
    g_focusFull = false;
    for (size_t i = 0; i < g_screens.size(); i++) {
        const Screen& s = g_screens[i];
        if (Covers(h, s.mon)) {
            covering[s.name] = h;
            g_focusFull = true;
        } else if (g_screens.size() > 1 && i != on) {
            if (auto was = g_covering.find(s.name); was != g_covering.end() && Covers(was->second, s.mon))
                covering[s.name] = was->second;
        }
    }
    if (covering == g_covering)
        return;
    const bool stopped = AllCovered(), primary = g_fullscreen;
    g_covering = std::move(covering);
    g_fullscreen = Covered(g_screens[0]);
    if (stopped && !AllCovered())  // parado enquanto nenhuma barra estava à mostra
        UpdateStatus();
    for (BarWin* b : Bars())
        ShowWindow(b->win.hwnd, Covered(b->at) ? SW_HIDE : SW_SHOWNOACTIVATE);
    if (g_fullscreen != primary) {
        NoticeVisibility();
        IslandUpdate(false);
    }
}

static void UpdateForeground() {
    HWND h = GetForegroundWindow();
    g_lastForeground = h;
    WatchMoves(h);
    DWORD pid = 0;
    if (h)
        GetWindowThreadProcessId(h, &pid);
    bool ours = pid == GetCurrentProcessId(), flyout = false;
    if (h && !ours) {
        std::wstring c = ClassOf(h);
        bool shellUi = c == L"Shell_TrayWnd" || c == L"XamlExplorerHostIslandWindow" || c == L"Windows.UI.Core.CoreWindow";
        // Sem outra janela, o foco pode cair em uma janela interna do Explorer.
        DWORD shell = 0;
        GetWindowThreadProcessId(GetShellWindow(), &shell);
        if (!shellUi)
            g_fg = pid == shell && c != L"#32770" && !IsAppWindow(h) ? nullptr : h;
        if (c == L"Windows.UI.Core.CoreWindow") {
            std::wstring exe = Lower(PathFindFileNameW(ProcessPath(pid).c_str()));
            flyout = exe == L"searchhost.exe" || exe == L"startmenuexperiencehost.exe" || exe == L"shellexperiencehost.exe" || exe == L"shellhost.exe";
        }
    }
    if (g_flyoutOpen && !flyout)  // a central de notificações pode ter sido limpa
        SetTimer(g_ctl, TIMER_BADGE, 500, nullptr);
    g_flyoutOpen = flyout;
    std::wstring name = L"Windows";
    if (ours && h && h == A.win.hwnd)
        g_fg = nullptr;
    else if (TargetReady())
        if (auto a = ResolveWindow(g_fg))
            name = a->name;
    if (name.size() > 32)
        name = name.substr(0, 31) + L"…";
    if (name != B.app) {
        B.app = name;
        PaintBar();
    }

    CheckFullscreen(ours ? nullptr : h);
    UpdateDockVisibility();
    ShowCorners();
}

static void CALLBACK WinEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD) {
    if (obj != OBJID_WINDOW || child != CHILDID_SELF || !h)
        return;
    if (ev == EVENT_OBJECT_LOCATIONCHANGE) {
        if (h == GetForegroundWindow())
            SetTimer(g_ctl, TIMER_GUARD, 60, nullptr);
        return;
    }
    if (ev == EVENT_OBJECT_SHOW && TaskbarHiddenByUs() && h == TaskbarWindow()) {
        ShowTaskbars(false);
        return;
    }
    bool known = std::find(g_appWindows.begin(), g_appWindows.end(), h) != g_appWindows.end();
    // Um app encerrado à força não oculta as janelas antes, e uma já destruída não tem mais pai.
    if (!(known && ev == EVENT_OBJECT_DESTROY) && GetAncestor(h, GA_PARENT) != GetDesktopWindow())
        return;
    if (ev == EVENT_OBJECT_NAMECHANGE && D.win.hwnd) {
        // O título só importa quando faz a janela entrar no Dock ou sair dele, ou enquanto
        // o app ainda pode definir a identidade dela.
        auto r = g_resolved.find(h);
        if (known == IsAppWindow(h) && (!known || (r != g_resolved.end() && r->second.settled)))
            return;
    }
    if (ev == EVENT_SYSTEM_FOREGROUND)
        SetTimer(g_ctl, TIMER_GUARD, 10, nullptr);
    // Não reinicia a contagem: títulos animados adiariam a atualização para sempre.
    if (!g_refreshPending) {
        g_refreshPending = true;
        SetTimer(g_ctl, TIMER_WINDOWS, 200, nullptr);
    }
}

static void DestroyUi() {
    ClosePopup();
    ClosePanels();
    DestroyCorners();
    if (g_weatherStop) {
        SetEvent(g_weatherStop);  // a thread fecha o evento ao terminar
        g_weatherStop = nullptr;
    }
    A.win.Destroy();
    W1.Destroy();
    W2.Destroy();
    DestroyDock();
    DestroyIsland();
    for (BarWin* b : Bars())
        DestroyBar(*b);
    g_otherBars.clear();
    B = Bar();
    G.reset();
}

static void CreateUi() {
    g_screens = ListScreens(TaskbarWindow());
    g_mon = g_screens[0].mon;
    g_scale = g_screens[0].scale;
    g_at = g_screens[0];
    D.at = DockScreen();
    LoadTheme();
    G = std::make_unique<Gfx>();
    G->Init(S.font, true);
    if (S.menuBar) {
        CreateBar(B, g_screens[0]);
        for (size_t i = 1; S.barAllScreens && i < g_screens.size(); i++) {
            g_otherBars.push_back(std::make_unique<BarWin>());
            CreateBar(*g_otherBars.back(), g_screens[i]);
        }
    }
    if (S.weather)
        CreateWidget(W1, 0);
    if (S.calendar)
        CreateWidget(W2, S.weather ? 1 : 0);
    PaintWidgets();
    CheckSchedule();  // antes de a consulta do clima começar, para a resposta dela contar como mudança
    if (S.weather) {
        static std::wstring city;
        if (city != S.city) {
            std::lock_guard l(g_weatherLock);
            g_weather = {};
            city = S.city;
        }
        g_weatherStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        std::thread(WeatherThread, S.city, g_ctl, g_weatherStop).detach();
    }
    if (S.dock && !g_appsPending) {  // na partida, o Dock espera a lista de apps
        CreateDock();
        CheckTrash(true);  // o Dock novo ainda não sabe se há itens
    }
    CreateCorners();
    LoadStartPins();
    UpdateStatus();
    CreateIsland();  // depois da barra, para ficar por cima dela
    ArmClock();
    UpdateForeground();
}

// Troca as cores sem recriar nada. Recriar a barra e o Dock devolveria e tomaria de
// novo o espaço deles na tela, o que redimensiona todas as janelas maximizadas.
static void ApplyTheme() {
    const UINT32 accent = AccentColor();
    const bool was = g_hc.on;
    LoadAccent();
    const bool contrast = LoadContrast();  // ligado, desligado ou com outras cores
    if (!G || (!contrast && T.system == SystemDark() && accent == AccentColor()))
        return;
    LoadTheme();
    for (BarWin* b : Bars())
        b->win.SetTint(T.bar);
    PaintBar();
    for (GlassWin* g : {&W1, &W2})
        if (g->hwnd)
            g->SetTint(T.widget);
    PaintWidgets();
    PeekClose();  // reabre nas cores novas
    if (D.win.hwnd) {
        D.win.SetTint(T.dock);
        PaintDockFrame();
        if (contrast)  // o selo, o separador e o bloco de espera têm cor própria
            for (auto& i : D.items)
                if (i->drawn)
                    DrawItem(*i);
        D.tipFor = -1;
        DockLayout();
    }
    for (Panel* p : {&N.p, &Q.p, &g_osd, &g_alert})
        if (p->Open()) {
            p->win.SetTint(T.panel);
            p->Place(p->w, p->h, p->x, p->y);  // a sombra também depende do modo
            p->Paint();
        }
    if (P.win.hwnd) {
        P.win.SetTint(T.menu);
        PaintPopup();
    }
    IslandTheme();
    if (contrast)
        IslandUpdate(true);
    if (A.win.hwnd) {
        A.win.SetTint(T.about);
        PaintAbout();
    }
    if (was && !g_hc.on)  // a aparência e o papel de parede ficaram esperando
        ApplyLook();
}

static void Rebuild() {
    KillTimer(g_ctl, TIMER_REBUILD);
    DestroyUi();
    try {
        CreateUi();
    } catch (const winrt::hresult_error& e) {
        OnGraphicsError(L"CreateUi", e.code());
    }
}

// O calendário e a previsão abertos, depois de chegarem dados ou a região mudar.
static void RepaintDates() {
    if (Q.p.Open() && (Q.page == PAGE_CALENDAR || Q.page == PAGE_WEATHER)) {
        PlaceControl();
        Q.p.Paint();
    }
}

static LRESULT ControlProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == g_msgTaskbarCreated && m) {  // o Explorer reiniciou
        ApplySystemChanges();
        SetTimer(h, TIMER_REBUILD, 1500, nullptr);
        return 0;
    }
    switch (m) {
        case WM_TIMER:
            switch (w) {
                case TIMER_STATUS: {
                    static int tick = 0;
                    tick++;
                    if (TaskbarHiddenByUs())
                        if (HWND t = TaskbarWindow(); t && IsWindowVisible(t))
                            ShowTaskbars(false);
                    // O aviso se perdeu, ou o app em tela cheia de outra tela saiu dela sem estar
                    // em foco (o Windows só avisa dos movimentos da janela em foco).
                    if (GetForegroundWindow() != g_lastForeground || (g_screens.size() > 1 && !g_covering.empty()))
                        UpdateForeground();
                    if (tick % 6 == 0 && !AllCovered()) {
                        BadgeRefresh();  // lida no app, a notificação sai do número
                        UpdateStatus();
                        if (g_working && !K.watching)  // o Windows ainda não tinha respondido
                            IslandMediaRefresh();
                    }
                    if (tick % 3 == 1)
                        CheckTrash(false);
                    CheckSchedule();
                    if (tick % 3 == 2)  // enquanto o convite não foi visto, de 15 em 15 segundos
                        NoteInvite();
                    break;
                }
                case TIMER_CLOCK:
                    UpdateStatus(NEWS_CLOCK);
                    CheckSchedule();
                    CheckUpdate();
                    ArmClock();
                    break;
                case TIMER_NET:
                    UpdateStatus(NEWS_NETWORK);
                    LinkRefresh();  // a rede pode ser outra sem o tipo dela mudar
                    if (--g_netChecks <= 0)
                        KillTimer(h, TIMER_NET);
                    break;
                case TIMER_RECHECK:
                    KillTimer(h, TIMER_RECHECK);
                    UpdateStatus(NEWS_POWER | NEWS_NETWORK | NEWS_BLUETOOTH);
                    break;
                case TIMER_WINDOWS:
                    KillTimer(h, TIMER_WINDOWS);
                    g_refreshPending = false;
                    RefreshDock();
                    UpdateForeground();
                    break;
                case TIMER_GUARD:
                    KillTimer(h, TIMER_GUARD);
                    UpdateForeground();
                    break;
                case TIMER_SLIDE:
                    SlideStep();
                    break;
                case TIMER_REBUILD:
                    Rebuild();
                    break;
                case TIMER_BIN:
                    KillTimer(h, TIMER_BIN);
                    WatchTrash({});  // a consulta devolve as pastas, e as vigias voltam
                    CheckTrash(true);
                    break;
                case TIMER_APPS:
                    KillTimer(h, TIMER_APPS);
                    if (g_appsPending) {
                        Wh_Log(L"A lista de apps demora: o Dock entra sem ela");
                        AppsReady();
                    }
                    break;
                case TIMER_EDGE:
                    EdgeTimer();
                    break;
                case TIMER_CORNER:
                    CornerTimer();
                    break;
                case TIMER_PEEK:
                    PeekTimer();
                    break;
                case TIMER_PEEK_CLOSE:
                    PeekCloseTimer();
                    break;
                case TIMER_PEEK_ASK:
                    PeekAsked();
                    break;
                case TIMER_BADGE:
                    KillTimer(h, TIMER_BADGE);
                    BadgeRefresh();
                    break;
                case TIMER_OSD:
                    KillTimer(h, TIMER_OSD);
                    CloseOsd();
                    break;
                case TIMER_ISLAND:
                    KillTimer(h, TIMER_ISLAND);
                    IslandUpdate(false);
                    break;
                case TIMER_ISLAND_HOVER:
                    IslandHoverTimer();
                    break;
                case TIMER_ISLAND_SHAPE:
                    IslandFollow();
                    break;
                case TIMER_FLIGHT:
                    FlightEnd();
                    break;
                case TIMER_NOTICE:
                    KillTimer(h, TIMER_NOTICE);
                    NoticeFlush();
                    break;
                case TIMER_NOTE:
                    KillTimer(h, TIMER_NOTE);
                    g_noteDue = false;
                    NoteRefresh();
                    break;
                case TIMER_NOTE_AGAIN:
                    NoteAgain();
                    break;
                case TIMER_NOTE_WIPE:
                    IslandWipe();
                    break;
                case TIMER_INVITE:
                    InviteShown();
                    break;
                case TIMER_SYS:
                    if (Q.page == PAGE_BATTERY)
                        Q.p.Paint();
                    else
                        RefreshSystem(false);
                    break;
            }
            return 0;
        case WM_APP_FRAME: {
            g_framePosted = false;
            if (!(g_frameRun & 1))
                return 0;
            bool more = D.win.hwnd && DockFrame();
            if (!StartScrollFrame() && !more)
                StopFrames();
            return 0;
        }
        case WM_APP_RUN: {
            auto q = std::move(g_queue);
            g_queue.clear();
            for (auto& f : q)
                f();
            return 0;
        }
        case WM_APP_SYS:
            OnSystemState();
            return 0;
        case WM_APP_NEWS:
            RunNews();
            return 0;
        case WM_DEVICECHANGE:
            if ((w == DBT_DEVICEARRIVAL || w == DBT_DEVICEREMOVECOMPLETE) && l && ((DEV_BROADCAST_HDR*)l)->dbch_devicetype == DBT_DEVTYP_VOLUME) {
                auto* v = (DEV_BROADCAST_VOLUME*)l;
                if (!(v->dbcv_flags & DBTF_NET))
                    VolumesChanged(v->dbcv_unitmask, w == DBT_DEVICEARRIVAL);
            }
            return TRUE;
        case WM_APP_DONE:
            OnCommandDone((unsigned)w);
            return 0;
        case WM_APP_MEDIA:
            NoticeTaken(m);
            IslandMediaRefresh();
            return 0;
        case WM_APP_ISLAND: {
            std::optional<SysState> s;
            {
                std::lock_guard l(g_islandLock);
                s.swap(g_islandRead);
            }
            if (s && IslandOn()) {
                IslandMedia(*s);
                IslandUpdate(true);
            }
            return 0;
        }
        case WM_WTSSESSION_CHANGE:
            if (w == WTS_SESSION_LOCK || w == WTS_SESSION_UNLOCK) {
                g_locked = w == WTS_SESSION_LOCK;
                NoticeVisibility();
                IslandUpdate(false);
            }
            return 0;
        case WM_COPYDATA:  // a DLL pergunta se a ilha está mostrando um aviso do Windows
            if (auto cd = (const COPYDATASTRUCT*)l; cd && cd->dwData == Veil::kMagic && cd->cbData == sizeof(Veil::Ask)) {
                Veil::Ask a;
                memcpy(&a, cd->lpData, sizeof a);
                return VeilConfirm(a, GetTickCount64()) ? Veil::kYes : 0;
            }
            break;
        case WM_APP_SOUND:
            NoticeTaken(m);
            UpdateStatus(NEWS_VOLUME);
            return 0;
        case WM_APP_NET:
            NoticeTaken(m);
            UpdateStatus(NEWS_NETWORK);
            SetTimer(h, TIMER_NET, 2000, nullptr);
            return 0;
        case WM_APP_RADIO:
            NoticeTaken(m);
            Job(LANE_BT, [] { g_calls.watchRadio(true); });  // o adaptador é outro
            UpdateStatus(NEWS_BLUETOOTH);
            SetTimer(h, TIMER_RECHECK, 1500, nullptr);
            return 0;
        case WM_APP_BLUETOOTH:
            NoticeTaken(m);
            UpdateStatus(NEWS_BLUETOOTH);
            SetTimer(h, TIMER_RECHECK, 1500, nullptr);
            return 0;
        case WM_POWERBROADCAST:
            if (w == PBT_POWERSETTINGCHANGE) {
                auto* p = (POWERBROADCAST_SETTING*)l;
                if (IsEqualGUID(p->PowerSetting, kDisplayState)) {
                    g_screenOff = p->Data[0] == 0;
                    IslandWave();  // apagada, a onda não anima
                    static bool off;
                    if (p->Data[0] == 0) {
                        off = true;
                        NoticeSleep();
                    } else if (p->Data[0] == 1 && off) {
                        off = false;
                        Wake();
                    }
                } else if (IsEqualGUID(p->PowerSetting, kBrightness)) {
                    if (p->DataLength >= sizeof(DWORD))
                        BrightnessSeen((int)*(DWORD*)p->Data);
                } else {
                    PowerChanged();
                }
            } else if (w == PBT_APMPOWERSTATUSCHANGE) {
                PowerChanged();
            } else if (w == PBT_APMSUSPEND) {
                NoticeSleep();
            } else if (w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND) {
                Wake();
            }
            return TRUE;
        case WM_TIMECHANGE:  // relógio acertado ou fuso trocado
            UpdateStatus(NEWS_CLOCK);
            ArmClock();
            CheckSchedule();
            return 0;
        case WM_APP_ICONS:
            OnStartData((int)w, l);
            return 0;
        case WM_APP_HOTKEY:
            OnHotkey((int)w);
            return 0;
        case WM_APP_WEATHER:
            PaintWidgets();
            CheckSchedule();  // o pôr do sol pode ter acabado de chegar
            RepaintDates();
            return 0;
        case WM_APP_REFRESH:
            RefreshDock();
            CheckTrash(true);
            return 0;
        case WM_APP_BIN:  // esvaziar são muitos avisos seguidos: consulta quando pararem
            SetTimer(h, TIMER_BIN, 300, nullptr);
            return 0;
        case WM_APP_BINS: {
            std::unique_ptr<std::vector<TrashBin>> bins((std::vector<TrashBin>*)l);
            if (D.win.hwnd)
                WatchTrash(*bins);
            return 0;
        }
        case WM_APP_TRASH:
            if (D.win.hwnd && D.trashFull != !!w) {
                D.trashFull = w;
                for (auto& i : D.items)
                    if (i->kind == Kind::Trash)
                        DrawItem(*i);
            }
            return 0;
        case WM_APP_REBUILD: {
            // Desfaz o que não foi mantido na nova configuração.
            bool hide = S.hideTaskbar;
            std::wstring look = S.appearance, wp = S.wallpaper;
            bool island = IslandOn();
            LoadSettings();
            if (hide && !S.hideTaskbar) {
                std::lock_guard lock(g_taskbarLock);
                RestoreTaskbar();
            }
            if (look != S.appearance || wp != S.wallpaper)
                RestoreLook();
            ApplyLook();
            ApplySystemChanges();
            if (island && !IslandOn())
                IslandForget();
            Rebuild();
            if (!island && IslandOn() && g_working)
                IslandMediaRefresh();
            if (g_working)
                SensesApply();
            return 0;
        }
        case WM_DISPLAYCHANGE:
            SetTimer(h, TIMER_REBUILD, 800, nullptr);
            return 0;
        case WM_SETTINGCHANGE:
            if (l && !wcscmp((PCWSTR)l, L"intl")) {  // formato de hora e de data, e a região
                UpdateStatus(NEWS_CLOCK);
                PaintWidgets();
                RepaintDates();
            } else if (w == SPI_SETHIGHCONTRAST || (l && !wcscmp((PCWSTR)l, L"ImmersiveColorSet"))) {  // o contraste, o modo ou a cor de destaque
                const bool mode = T.system != SystemDark();
                ApplyTheme();
                if (mode && S.wallpaper == L"bloom")
                    std::thread(ApplyLookWorker, -1, S.wallpaper).detach();
            }
            return 0;
        case WM_SYSCOLORCHANGE:  // um tema de contraste entrou, saiu ou mudou de cores
        case WM_THEMECHANGED:
            ApplyTheme();
            return 0;
        case WM_APP_STOP:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI UiThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    const bool ole = SUCCEEDED(OleInitialize(nullptr));  // para receber arquivos no Dock
    com_ptr<ABI::Windows::System::IDispatcherQueueController> dq;
    CreateDispatcherQueueController({sizeof(DispatcherQueueOptions), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE}, dq.put());

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_ctl = MakeWindow(L"MacUI.Control", SafeProc<ControlProc>, WS_EX_TOOLWINDOW, WS_POPUP, {});
    if (!g_ctl)
        return 1;

    // A lista de apps é lida em outra thread, enquanto a barra aparece. O Dock entra quando
    // ela chegar, e só então a barra de tarefas sai.
    g_appsPending = true;
    WatchApps();  // antes de ler: o que mudar durante a leitura conta
    ReloadApps();
    SetTimer(g_ctl, TIMER_APPS, 10000, nullptr);  // uma leitura presa não segura o Dock

    // No logon, o mod pode iniciar antes da barra de tarefas.
    for (int i = 0; i < 100 && !TaskbarWindow(); i++)
        Sleep(200);

    LoadSettings();
    // Antes de ocultar a barra de tarefas, para perceber se ela reaparecer.
    const UINT fl = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
    HWINEVENTHOOK hooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, WinEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr, WinEvent, 0, 0, fl),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, WinEvent, 0, 0, fl),
        SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr, WinEvent, 0, 0, fl),
        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, WinEvent, 0, 0, fl),
    };
    ApplySystemChanges();
    Rebuild();
    LoadRecent();
    ApplyLook();

    // O relógio tem o próprio temporizador; o resto é avisado pelo Windows.
    SetCoalescableTimer(g_ctl, TIMER_STATUS, kGuardMs, nullptr, 1000);
    StartKeyboardHook();
    StartWorkers();
    StartBrightness();
    StartNotices();

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    StopKeyboardHook();
    StopAppWatch();
    WatchMoves(nullptr);
    for (auto k : hooks)
        if (k)
            UnhookWinEvent(k);
    g_stopping = true;
    StopWorkers();
    StopNotices();
    try {
        DestroyUi();
    } catch (...) {
    }
    {
        std::lock_guard lock(g_taskbarLock);
        RestoreTaskbar();
    }
    RestoreLook();
    if (ole)
        OleUninitialize();
    return 0;
}

}  // namespace Ui

namespace Win {
void StartHost();
void HostSettings();
void StopHost();
}  // namespace Win

BOOL WhTool_ModInit() {
    using namespace Ui;
    Wh_Log(L">");
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (PCWSTR)&UiThread, &g_inst);
    SetUnhandledExceptionFilter(CrashFilter);
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    if (g_thread)
        Win::StartHost();
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    using namespace Ui;
    Wh_Log(L">");
    if (g_ctl)
        PostMessageW(g_ctl, WM_APP_REBUILD, 0, 0);
    Win::HostSettings();
}

void WhTool_ModUninit() {
    using namespace Ui;
    Wh_Log(L">");
    Win::StopHost();
    for (int i = 0; i < 50 && !g_ctl; i++)  // desativado logo após iniciar
        Sleep(100);
    PostMessageW(g_ctl, WM_APP_STOP, 0, 0);
    if (WaitForSingleObject(g_thread, 15000) != WAIT_OBJECT_0) {
        // A interface travou: ainda assim devolve a barra de tarefas.
        g_stopping = true;
        RestoreTaskbar();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Painéis do próprio Windows: Notificações, calendário, Projetar e Transmitir
//
// Eles são XAML dentro do ShellHost e do ShellExperienceHost. O mod usa o
// diagnóstico de XAML do sistema para receber os elementos conforme são criados
// e troca o fundo, os cantos, o destaque e a fonte pelos do MacUI. Continuam
// sendo os painéis do Windows, com tudo o que eles fazem.

#ifdef _WIN64
namespace Flyouts {

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
using winrt::Windows::UI::Color;
using winrt::Windows::UI::Core::CoreDispatcher;

static const CLSID kTapId = {0x3d6f2c8a, 0x51b4, 0x4f0e, {0x8b, 0x27, 0x6a, 0x90, 0x1c, 0xe4, 0x7d, 0x35}};

enum class Kind { None, Card, ControlCard, Toast, ToastOther, Calendar, ListItem, Link, LinkText, Toggle, Progress, Text };

struct Target {
    winrt::weak_ref<wux::FrameworkElement> element;
    CoreDispatcher dispatcher{nullptr};
    Kind kind;
};
struct Saved {
    winrt::weak_ref<wux::DependencyObject> object;
    CoreDispatcher dispatcher{nullptr};
    wux::DependencyProperty property{nullptr};
    wf::IInspectable value{nullptr};
};

std::mutex g_mutex;
std::vector<Target> g_targets;
std::vector<Saved> g_saved;
std::wstring g_font;
std::atomic<bool> g_enabled, g_quit;
com_ptr<IVisualTreeService3> g_service;
com_ptr<IVisualTreeServiceCallback> g_callback;
HMODULE g_module;

static void Set(wux::DependencyObject const& o, wux::DependencyProperty const& p, wf::IInspectable const& v) {
    auto old = o.ReadLocalValue(p);
    o.SetValue(p, v);
    std::lock_guard l(g_mutex);
    g_saved.push_back({winrt::make_weak(o), o.Dispatcher(), p, old});
}

static wuxm::SolidColorBrush Solid(Color c) {
    return wuxm::SolidColorBrush(c);
}
// A cor de destaque; `light` clareia, para um link no vidro escuro.
static Color Accented(bool light = false) {
    const UINT32 c = light ? AccentLink() : AccentColor();
    return {255, (uint8_t)(c >> 16), (uint8_t)(c >> 8), (uint8_t)c};
}
static const Color kWhite{255, 255, 255, 255};

// O mesmo vidro das janelas do MacUI: a cor dos painéis sobre o fundo desfocado.
static wuxm::Brush Glass(bool dark) {
    wuxm::AcrylicBrush b;
    b.BackgroundSource(wuxm::AcrylicBackgroundSource::HostBackdrop);
    Color tint = dark ? Color{255, 30, 32, 39} : Color{255, 236, 240, 247};
    b.TintColor(tint);
    b.TintOpacity(dark ? .72 : .82);
    b.TintLuminosityOpacity(dark ? .82 : .94);
    b.FallbackColor(tint);
    return b;
}

static void Apply(wux::FrameworkElement const& e, Kind kind) {
    if (ContrastOn())  // o painel fica como o Windows o desenha, nas cores do tema
        return;
    LoadAccent();  // a cor do Windows pode ter mudado
    bool dark = e.ActualTheme() == wux::ElementTheme::Dark;
    Color edge = dark ? Color{0x30, 255, 255, 255} : Color{0xB0, 255, 255, 255};
    wux::CornerRadius round{18, 18, 18, 18};
    wux::Thickness one{1, 1, 1, 1};
    switch (kind) {
        case Kind::Card:
        case Kind::ControlCard:
            if (auto g = e.try_as<wuxc::Grid>()) {
                Set(g, wuxc::Panel::BackgroundProperty(), Glass(dark));
                Set(g, wuxc::Grid::CornerRadiusProperty(), winrt::box_value(round));
                Set(g, wuxc::Grid::BorderBrushProperty(), Solid(edge));
                Set(g, wuxc::Grid::BorderThicknessProperty(), winrt::box_value(one));
            }
            break;
        case Kind::Toast:
            if (auto b = e.try_as<wuxc::Border>()) {
                Set(b, wuxc::Border::BackgroundProperty(), Glass(dark));
                Set(b, wuxc::Border::CornerRadiusProperty(), winrt::box_value(round));
                Set(b, wuxc::Border::BorderBrushProperty(), Solid(edge));
            }
            break;
        case Kind::Calendar:
            if (auto c = e.try_as<wuxc::CalendarView>()) {
                Set(c, wuxc::CalendarView::TodayBackgroundProperty(), Solid(Accented()));
                Set(c, wuxc::CalendarView::TodayForegroundProperty(), Solid(kWhite));
            }
            break;
        case Kind::ListItem:
            if (auto p = e.try_as<wuxc::Primitives::ListViewItemPresenter>()) {
                // Como nos menus do macOS: a linha escolhida fica azul com o texto branco.
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectedBackgroundProperty(), Solid(Accented()));
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectedPointerOverBackgroundProperty(), Solid(Accented()));
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectedPressedBackgroundProperty(), Solid(Accented()));
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectedForegroundProperty(), Solid(kWhite));
                Set(p, wuxc::Primitives::ListViewItemPresenter::SelectionIndicatorBrushProperty(), Solid({0, 0, 0, 0}));
            }
            break;
        case Kind::Link:
            if (auto c = e.try_as<wuxc::Control>())
                Set(c, wuxc::Control::ForegroundProperty(), Solid(Accented(dark)));
            break;
        case Kind::LinkText:
            if (auto t = e.try_as<wuxc::TextBlock>())
                Set(t, wuxc::TextBlock::ForegroundProperty(), Solid(Accented(dark)));
            break;
        case Kind::Toggle: {
            // As cores de "ligado" vêm de recursos, lidos quando o estado é aplicado.
            auto r = e.Resources();
            for (PCWSTR k : {L"ToggleButtonBackgroundChecked", L"ToggleButtonBackgroundCheckedPointerOver", L"ToggleButtonBackgroundCheckedPressed"})
                r.Insert(winrt::box_value(k), Solid(Accented()));
            for (PCWSTR k : {L"ToggleButtonForegroundChecked", L"ToggleButtonForegroundCheckedPointerOver", L"ToggleButtonForegroundCheckedPressed"})
                r.Insert(winrt::box_value(k), Solid(kWhite));
            // Se já estava ligado, sai e volta ao estado para ler as cores novas.
            auto t = e.try_as<wuxc::Primitives::ToggleButton>();
            if (t && t.IsChecked() && t.IsChecked().Value()) {
                wux::VisualStateManager::GoToState(t, L"Normal", false);
                wux::VisualStateManager::GoToState(t, L"Checked", false);
            }
            break;
        }
        case Kind::Progress:
            if (auto c = e.try_as<wuxc::Control>())
                Set(c, wuxc::Control::ForegroundProperty(), Solid(Accented()));
            break;
        case Kind::Text: {
            auto t = e.try_as<wuxc::TextBlock>();
            std::wstring font;
            {
                std::lock_guard l(g_mutex);
                font = g_font;
            }
            if (!t || font.empty())
                break;
            auto current = t.FontFamily();
            std::wstring source(current ? current.Source() : L"");
            // Os glifos vêm de fontes de ícones, que não podem ser trocadas.
            if (source.find(L"Icon") == std::wstring::npos && source.find(L"MDL2") == std::wstring::npos &&
                source.find(L"Symbol") == std::wstring::npos && source.find(L"Emoji") == std::wstring::npos)
                Set(t, wuxc::TextBlock::FontFamilyProperty(), wuxm::FontFamily(font));
            break;
        }
        default:
            break;
    }
}

static Kind KindOf(std::wstring_view type, std::wstring_view name) {
    if (name == L"NotificationCenterGrid" || name == L"CalendarCenterGrid")
        return Kind::Card;
    if (name == L"ControlCenterRegion" || name == L"MediaTransportControlsRegion")
        return Kind::ControlCard;
    if (name == L"ToastBackgroundBorder")
        return Kind::Toast;
    if (name == L"ToastBackgroundBorder2")  // só para reconhecer o aviso flutuante
        return Kind::ToastOther;
    if (name == L"NotificationSettingsButtonText")
        return Kind::LinkText;
    if (name == L"DoNotDisturbButton")
        return Kind::Toggle;
    if (name == L"CalendarControl")
        return Kind::Calendar;
    if (type == L"Windows.UI.Xaml.Controls.Primitives.ListViewItemPresenter")
        return Kind::ListItem;
    if (type.ends_with(L"HyperlinkButton"))
        return Kind::Link;
    if (type.ends_with(L".ProgressBar"))
        return Kind::Progress;
    if (type == L"Windows.UI.Xaml.Controls.TextBlock")
        return Kind::Text;
    return Kind::None;
}

// Ocultar o aviso flutuante que a ilha já está mostrando (opção experimental; só no
// ShellExperienceHost). O fundo do aviso flutuante é o que o distingue: dele se sobe até o
// aviso inteiro. Um relógio curto, na thread do próprio aviso, faz a pergunta à interface.

struct Veiled {
    winrt::weak_ref<wux::FrameworkElement> anchor;
    winrt::weak_ref<wux::FrameworkElement> view;
    CoreDispatcher dispatcher{nullptr};
    Veil::Lease lease;
    wf::IInspectable opacity{nullptr}, hit{nullptr};  // o que havia antes de esconder
};

std::vector<std::shared_ptr<Veiled>> g_veils;
std::atomic<bool> g_veilOn;
bool g_shellExperience;
struct VeilClock {
    wux::DispatcherTimer timer;
};
thread_local VeilClock* t_clock;  // fica até o fim do processo

static void Unveil(Veiled& v) {
    auto view = v.view.get();
    if (!view || !v.opacity)
        return;
    auto put = [&](wux::DependencyProperty const& p, wf::IInspectable const& old) {
        if (old == wux::DependencyProperty::UnsetValue())
            view.ClearValue(p);
        else
            view.SetValue(p, old);
    };
    put(wux::UIElement::OpacityProperty(), v.opacity);
    put(wux::UIElement::IsHitTestVisibleProperty(), v.hit);
    v.opacity = v.hit = nullptr;
}

static void Cover(Veiled& v, wux::FrameworkElement const& view) {
    auto opacity = view.ReadLocalValue(wux::UIElement::OpacityProperty());
    // Já zerada por aqui: guardar de novo trocaria o valor original pelo escondido.
    if (auto d = opacity.try_as<wf::IReference<double>>(); v.opacity || (d && d.Value() == 0))
        return;
    v.view = winrt::make_weak(view);
    v.opacity = opacity;
    v.hit = view.ReadLocalValue(wux::UIElement::IsHitTestVisibleProperty());
    view.Opacity(0);
    view.IsHitTestVisible(false);
}

// Sobe do fundo até o aviso. Um item da central de notificações (numa lista) fica de fora.
static wux::FrameworkElement ToastViewOf(wux::FrameworkElement const& anchor) {
    wux::FrameworkElement found{nullptr};
    wux::DependencyObject o = anchor;
    for (int i = 0; o && i < 64; i++, o = wuxm::VisualTreeHelper::GetParent(o)) {
        std::wstring type(winrt::get_class_name(o));
        if (type.ends_with(L"ListViewItem"))
            return nullptr;
        if (!found && type.ends_with(L"FlexibleToastView"))
            found = o.try_as<wux::FrameworkElement>();
    }
    return found;
}

static Veil::Part Look(wux::DependencyObject const& o) {
    Veil::Part p;
    if (auto e = o.try_as<wux::UIElement>(); e && e.Visibility() == wux::Visibility::Collapsed)
        p.role = Veil::Role::Collapsed;
    else if (auto t = o.try_as<wuxc::TextBlock>())
        p = {Veil::Role::Text, std::wstring(t.Text())};
    else if (auto b = o.try_as<wuxc::Primitives::ButtonBase>()) {
        p.role = Veil::Role::Button;
        if (auto s = b.Content().try_as<wf::IPropertyValue>(); s && s.Type() == wf::PropertyType::String)
            p.text = s.GetString();
    } else if (o.try_as<wuxc::TextBox>() || o.try_as<wuxc::ComboBox>() || o.try_as<wuxc::PasswordBox>() || o.try_as<wuxc::RichEditBox>() ||
               o.try_as<wuxc::ProgressBar>())
        p.role = Veil::Role::Input;
    return p;
}

// Um texto dentro de um botão conta como o nome dele.
static std::vector<wux::DependencyObject> Kids(wux::DependencyObject const& o) {
    std::vector<wux::DependencyObject> v;
    for (int i = 0, n = wuxm::VisualTreeHelper::GetChildrenCount(o); i < n; i++)
        v.push_back(wuxm::VisualTreeHelper::GetChild(o, i));
    return v;
}

// Uma volta do relógio desta thread.
static void VeilTick() {
    std::vector<std::shared_ptr<Veiled>> mine;
    {
        std::lock_guard l(g_mutex);
        for (auto& v : g_veils)
            if (v->dispatcher.HasThreadAccess())
                mine.push_back(v);
    }
    bool busy = false;
    ULONGLONG t = GetTickCount64();
    std::vector<wux::FrameworkElement> seen;
    for (auto& v : mine) {
        auto anchor = v->anchor.get();
        bool gone = !anchor;
        try {
            // Um aviso com dois fundos é cuidado uma vez só: o segundo guardaria o valor já
            // escondido como original, e o aviso não voltaria.
            auto view = anchor ? ToastViewOf(anchor) : wux::FrameworkElement{nullptr};
            if (view && std::find(seen.begin(), seen.end(), view) != seen.end()) {
                gone = true;
            } else if (anchor) {
                if (view)
                    seen.push_back(view);
                std::vector<uint64_t> texts;
                bool actions = false;
                if (view && g_veilOn && !g_quit)
                    Veil::Read(wux::DependencyObject(view), Look, Kids, texts, actions);
                auto act = v->lease.Step(texts, actions, t, Veil::Confirm);
                if (act == Veil::Lease::Hide)
                    Cover(*v, view);
                else if (act == Veil::Lease::Show || (!view && v->opacity))
                    Unveil(*v);
                busy |= v->lease.hidden || (!texts.empty() && !v->lease.done);
                gone = !wuxm::VisualTreeHelper::GetParent(anchor);
            }
        } catch (...) {
            gone = true;
        }
        if (gone) {
            try {
                Unveil(*v);
            } catch (...) {
            }
            std::lock_guard l(g_mutex);
            std::erase(g_veils, v);
        }
    }
    bool none;
    {
        std::lock_guard l(g_mutex);
        none = std::none_of(g_veils.begin(), g_veils.end(), [](auto& v) { return v->dispatcher.HasThreadAccess(); });
    }
    if (t_clock) {
        if (none)
            t_clock->timer.Stop();
        else  // rápido só enquanto há o que decidir ou manter escondido
            t_clock->timer.Interval(std::chrono::milliseconds(busy ? 100 : 400));
    }
}

static void Watch(wux::FrameworkElement const& anchor) {
    {
        std::lock_guard l(g_mutex);
        auto v = std::make_shared<Veiled>();
        v->anchor = winrt::make_weak(anchor);
        v->dispatcher = anchor.Dispatcher();
        g_veils.push_back(std::move(v));
    }
    if (!t_clock) {
        t_clock = new VeilClock;
        t_clock->timer.Tick([](auto&&, auto&&) { VeilTick(); });
    }
    t_clock->timer.Interval(std::chrono::milliseconds(100));
    t_clock->timer.Start();
}

// Devolve os avisos desta thread ao que eram e para o relógio dela.
static void UnveilAll(CoreDispatcher const& d) {
    std::vector<std::shared_ptr<Veiled>> mine;
    {
        std::lock_guard l(g_mutex);
        for (auto& v : g_veils)
            if (v->dispatcher == d)
                mine.push_back(v);
        std::erase_if(g_veils, [&](auto& v) { return v->dispatcher == d; });
    }
    for (auto& v : mine)
        try {
            Unveil(*v);
        } catch (...) {
        }
    if (t_clock)
        t_clock->timer.Stop();
}

struct Tap : winrt::implements<Tap, IObjectWithSite, IVisualTreeServiceCallback2, winrt::non_agile> {
    com_ptr<IXamlDiagnostics> diag;

    HRESULT __stdcall SetSite(IUnknown* site) noexcept override {
        if (!site)
            return S_OK;
        site->QueryInterface(__uuidof(IXamlDiagnostics), diag.put_void());
        if (!diag)
            return E_NOINTERFACE;
        diag->QueryInterface(__uuidof(IVisualTreeService3), g_service.put_void());
        if (!g_service)
            return E_NOINTERFACE;
        g_callback.copy_from(static_cast<IVisualTreeServiceCallback2*>(this));
        // Em outra thread: o aviso percorre a árvore e voltaria a esta, travando.
        std::thread([] {
            auto s = g_service;
            auto c = g_callback;
            if (s && c && !g_quit)
                s->AdviseVisualTreeChange(c.get());
        }).detach();
        return S_OK;
    }
    HRESULT __stdcall GetSite(REFIID, void** s) noexcept override {
        *s = nullptr;
        return E_NOTIMPL;
    }
    HRESULT __stdcall OnVisualTreeChange(ParentChildRelation, VisualElement element, VisualMutationType mutation) noexcept override {
        if (mutation != Add || g_quit)
            return S_OK;
        Kind kind = KindOf(element.Type ? element.Type : L"", element.Name ? element.Name : L"");
        if (kind == Kind::None)
            return S_OK;
        try {
            wf::IInspectable o{nullptr};
            diag->GetIInspectableFromHandle(element.Handle, (::IInspectable**)winrt::put_abi(o));
            auto e = o.try_as<wux::FrameworkElement>();
            if (!e)
                return S_OK;
            {
                std::lock_guard l(g_mutex);
                // Os painéis são recriados a cada abertura: descarta os que sumiram.
                std::erase_if(g_targets, [](const Target& t) { return !t.element.get(); });
                std::erase_if(g_saved, [](const Saved& s) { return !s.object.get(); });
                g_targets.push_back({winrt::make_weak(e), e.Dispatcher(), kind});
            }
            // Ao alternar entre claro e escuro, refaz o vidro com a outra cor.
            if (kind != Kind::Text)
                e.ActualThemeChanged([kind](wux::FrameworkElement const& s, auto&&) {
                    if (g_enabled && !g_quit)
                        try {
                            Apply(s, kind);
                        } catch (...) {
                        }
                });
            if (g_enabled)
                Apply(e, kind);
            if (g_veilOn && (kind == Kind::Toast || kind == Kind::ToastOther))
                Watch(e);
        } catch (...) {
        }
        return S_OK;
    }
    HRESULT __stdcall OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept override { return S_OK; }
};

struct Factory : winrt::implements<Factory, IClassFactory, winrt::non_agile> {
    HRESULT __stdcall CreateInstance(IUnknown* outer, REFIID iid, void** out) noexcept override {
        *out = nullptr;
        if (outer)
            return CLASS_E_NOAGGREGATION;
        try {
            return winrt::make<Tap>().as(winrt::guid(iid), out), S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }
    HRESULT __stdcall LockServer(BOOL) noexcept override { return S_OK; }
};

static HRESULT GetClass(REFCLSID clsid, REFIID iid, void** out) {
    if (clsid != kTapId)
        return CLASS_E_CLASSNOTAVAILABLE;
    try {
        return winrt::make<Factory>().as(winrt::guid(iid), out), S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }
}

// Executa na thread de cada painel e espera, sem ficar preso se ela não responder.
static void OnPanelThreads(std::function<void(CoreDispatcher const&)> work) {
    std::vector<CoreDispatcher> all;
    {
        std::lock_guard l(g_mutex);
        for (auto& t : g_targets)
            if (std::find(all.begin(), all.end(), t.dispatcher) == all.end())
                all.push_back(t.dispatcher);
    }
    for (auto& d : all) {
        try {
            std::shared_ptr<void> done(CreateEventW(nullptr, TRUE, FALSE, nullptr), CloseHandle);
            d.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [work, d, done] {
                try {
                    work(d);
                } catch (...) {
                }
                SetEvent(done.get());
            });
            WaitForSingleObject(done.get(), 2000);
        } catch (...) {
        }
    }
}

static void Restore(CoreDispatcher const& d) {
    UnveilAll(d);
    std::vector<Saved> mine;
    {
        std::lock_guard l(g_mutex);
        for (auto& s : g_saved)
            if (s.dispatcher == d)
                mine.push_back(s);
        std::erase_if(g_saved, [&](const Saved& s) { return s.dispatcher == d; });
    }
    for (auto it = mine.rbegin(); it != mine.rend(); ++it) {
        auto o = it->object.get();
        if (!o)
            continue;
        try {
            if (it->value == wux::DependencyProperty::UnsetValue())
                o.ClearValue(it->property);
            else
                o.SetValue(it->property, it->value);
        } catch (...) {
        }
    }
}

static void Refresh() {
    OnPanelThreads([](CoreDispatcher const& d) {
        Restore(d);
        std::vector<Target> mine;
        {
            std::lock_guard l(g_mutex);
            for (auto& t : g_targets)
                if (t.dispatcher == d)
                    mine.push_back(t);
        }
        for (auto& t : mine)
            if (auto e = t.element.get())
                try {
                    if (g_enabled)
                        Apply(e, t.kind);
                    if (g_veilOn && (t.kind == Kind::Toast || t.kind == Kind::ToastOther))
                        Watch(e);
                } catch (...) {
                }
    });
}

static void LoadSettings() {
    g_enabled = Wh_GetIntSetting(L"windowsPanels");
    ReadAccentOption();
    g_veilOn = g_shellExperience && Wh_GetIntSetting(L"island") && Wh_GetIntSetting(L"islandHideWindowsToast");
    std::wstring found;
    com_ptr<IDWriteFactory> dw;
    com_ptr<IDWriteFontCollection> fonts;
    if (SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)dw.put())) &&
        SUCCEEDED(dw->GetSystemFontCollection(fonts.put(), FALSE))) {
        for (const std::wstring& f : {StrSetting(L"font"), std::wstring(L"SF Pro Text"), std::wstring(L"SF Pro Display"), std::wstring(L"SF Pro"), std::wstring(L"Inter")}) {
            UINT32 i;
            BOOL ok = FALSE;
            if (!f.empty() && SUCCEEDED(fonts->FindFamilyName(f.c_str(), &i, &ok)) && ok) {
                found = f;
                break;
            }
        }
    }
    std::lock_guard l(g_mutex);
    g_font = found;
}

// O XAML pode ainda não existir quando o mod é carregado: tenta até conseguir.
static void Connect() {
    typedef HRESULT(WINAPI * Init_t)(LPCWSTR, DWORD, LPCWSTR, LPCWSTR, CLSID, LPCWSTR);
    WCHAR path[MAX_PATH]{};
    if (!GetModuleFileNameW(g_module, path, MAX_PATH))
        return;
    while (!g_quit) {
        HMODULE xaml = GetModuleHandleW(L"Windows.UI.Xaml.dll");
        auto init = xaml ? (Init_t)GetProcAddress(xaml, "InitializeXamlDiagnosticsEx") : nullptr;
        if (init) {
            HRESULT hr = E_FAIL;
            for (int i = 1; i <= 64 && !g_quit; i++) {
                WCHAR name[64];
                swprintf_s(name, L"VisualDiagConnection%d", i);
                hr = init(name, GetCurrentProcessId(), L"", path, kTapId, nullptr);
                if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
                    break;
            }
            if (SUCCEEDED(hr))
                return;
        }
        for (int i = 0; i < 10 && !g_quit; i++)
            Sleep(100);
    }
}

static void Start() {
    WCHAR exe[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    PCWSTR name = wcsrchr(exe, L'\\');
    name = name ? name + 1 : exe;
    g_shellExperience = !_wcsicmp(name, L"ShellExperienceHost.exe");
    if (_wcsicmp(name, L"ShellHost.exe") && !g_shellExperience)
        return;
    LoadSettings();
    // O diagnóstico de XAML guarda ponteiros para este código: ele não pode ser
    // descarregado enquanto o processo existir.
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (PCWSTR)&kTapId, &g_module);
    if (g_module)
        std::thread(Connect).detach();
}

static void SettingsChanged() {
    if (!g_module)
        return;
    LoadSettings();
    Refresh();
}

static void Stop() {
    if (!g_module)
        return;
    g_quit = true;
    g_enabled = g_veilOn = false;
    if (g_service && g_callback)
        g_service->UnadviseVisualTreeChange(g_callback.get());
    OnPanelThreads(Restore);
}

}  // namespace Flyouts

// O sistema já declara a função sem exportá-la; aqui o XAML precisa achá-la.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"
extern "C" __declspec(dllexport) HRESULT WINAPI DllGetClassObject(REFCLSID clsid, REFIID iid, LPVOID* out) {
    return Flyouts::GetClass(clsid, iid, out);
}
#pragma clang diagnostic pop
#endif  // _WIN64

////////////////////////////////////////////////////////////////////////////////
// Parte 3: janelas, menus e Explorador, dentro de cada app

namespace Win {

struct {
    COLORREF light, dark;
    bool title, buttons, appButtons, menus, explorer, blueFolders, quickLook, left;
    std::vector<std::wstring> keep;  // executáveis que mantêm os botões originais
    bool keepSelf;                   // este processo é um deles
} g_set;

// O Windhawk não consegue carregar o mod em alguns apps (Chrome, Edge, Claude e outros
// baseados no Chromium). Nesse caso, quem desenha os botões é o processo da interface,
// de fora do app. `g_host` indica que o código está rodando nesse processo.
bool g_host;
constexpr WCHAR kFrameProp[] = L"MacUI.Frame";  // marca as janelas atendidas de dentro do app

struct Frame {
    HWND hwnd{}, overlay{};
    RECT rc{};             // área coberta pela barra, em coordenadas de tela
    int hover = -1;        // botão sob o mouse
    int pressed = -1;
    bool active = false;
    bool styled = false;   // a janela usa a barra de título padrão
    bool colored = false;  // DWMWA_CAPTION_COLOR foi alterado
    bool contrast = false;  // visto com um tema de contraste na última atualização
    COLORREF color = 0;    // a última cor aplicada
    bool busy = false;
    bool explorer = false;
    bool custom = false;   // o app desenha a própria barra: botões à direita
    // Só para `custom`: posição dos botões originais em relação ao canto superior
    // direito da janela e as cores da barra do app, linha a linha.
    int probeW = 0, probeH = 0;
    bool probed = false, zoomed = false;
    int probeDpi = 0;
    ULONGLONG probeAt = 0;  // só em `g_host`: quando perguntar de novo ao app
    int probeFails = 0;
    std::vector<UINT32> back;
    struct Finder* finder = nullptr;  // janela do Explorador
    HHOOK look{};                     // o Espaço da prévia, na janela do Explorador
};

std::mutex g_lock;
std::vector<Frame*> g_frames;
std::atomic<bool> g_unloading;
UINT g_msgDetach, g_msgUpdate;
constexpr WCHAR kOverlayClass[] = L"MacUI.TitleBar";

constexpr DWORD kCaptionColor = 35;  // DWMWA_CAPTION_COLOR
constexpr DWORD kDarkMode = 20;      // DWMWA_USE_IMMERSIVE_DARK_MODE

static COLORREF HexSetting(PCWSTR name, COLORREF def) {
    auto s = WindhawkUtils::StringSetting::make(name);
    PCWSTR p = s.get();
    if (*p == L'#')
        p++;
    PWSTR end;
    unsigned long v = wcstoul(p, &end, 16);
    return end - p == 6 && !*end ? RGB(v >> 16 & 255, v >> 8 & 255, v & 255) : def;
}

static bool KeepsButtons(DWORD pid);

static void LoadSettings() {
    LoadContrast();
    g_set.light = HexSetting(L"lightColor", RGB(0xF6, 0xF7, 0xFA));
    g_set.dark = HexSetting(L"darkColor", RGB(0x2B, 0x2D, 0x32));
    g_set.title = Wh_GetIntSetting(L"showTitle");
    g_set.buttons = Wh_GetIntSetting(L"windowButtons");
    g_set.appButtons = Wh_GetIntSetting(L"appButtons");
    g_set.menus = Wh_GetIntSetting(L"contextMenus");
    g_set.explorer = Wh_GetIntSetting(L"explorer");
    g_set.blueFolders = Wh_GetIntSetting(L"blueFolders");
    g_set.quickLook = Wh_GetIntSetting(L"quickLook");
    g_set.left = wcscmp(WindhawkUtils::StringSetting::make(L"buttonsSide").get(), L"left") == 0;
    ReadAccentOption();
    g_set.keep.clear();
    for (int i = 0; i < 100; i++) {
        PCWSTR p = Wh_GetStringSetting(L"appButtonsExclude[%d]", i);
        std::wstring name = Lower(p ? p : L"");
        Wh_FreeStringSetting(p);
        if (name.empty())
            break;
        g_set.keep.push_back(name);
    }
    g_set.keepSelf = !g_host && KeepsButtons(GetCurrentProcessId());
}

static bool KeepsButtons(DWORD pid) {
    if (g_set.keep.empty())
        return false;
    std::wstring path = Lower(Ui::ProcessPath(pid));
    std::wstring name = path.substr(path.rfind(L'\\') + 1);
    return std::find(g_set.keep.begin(), g_set.keep.end(), name) != g_set.keep.end();
}

static bool PerMonitorAware(HWND h) {
    return GetAwarenessFromDpiAwarenessContext(GetWindowDpiAwarenessContext(h)) == DPI_AWARENESS_PER_MONITOR_AWARE;
}

static bool IsCandidate(HWND h) {
    LONG st = GetWindowLongW(h, GWL_STYLE), ex = GetWindowLongW(h, GWL_EXSTYLE);
    return !(st & WS_CHILD) && (st & WS_CAPTION) == WS_CAPTION && !(ex & (WS_EX_TOOLWINDOW | WS_EX_LAYOUTRTL));
}

static int Dpi(HWND h) {
    // De fora do app, as medidas são sempre em pixels físicos.
    if (g_host && !PerMonitorAware(h))
        return (int)(96 * Ui::g_scale + .5f);
    UINT d = GetDpiForWindow(h);
    return d ? (int)d : 96;
}

// Calcula a área da barra de título padrão. Retorna falso quando o app desenha a
// própria barra, isto é, quando a área cliente avança sobre ela.
static bool TitleRect(HWND h, RECT* out) {
    if (!IsCandidate(h) || !(GetWindowLongW(h, GWL_STYLE) & WS_SYSMENU) || IsIconic(h) || !IsWindowVisible(h))
        return false;
    BOOL nc = FALSE;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_NCRENDERING_ENABLED, &nc, sizeof nc)) || !nc)
        return false;
    int dpi = Dpi(h);
    RECT w;
    POINT c{0, 0};
    GetWindowRect(h, &w);
    ClientToScreen(h, &c);
    // Altura padrão da moldura superior, sem contar a barra de menus do app.
    RECT nca{};
    AdjustWindowRectExForDpi(&nca, GetWindowLongW(h, GWL_STYLE) & ~(WS_VSCROLL | WS_HSCROLL), FALSE,
                             GetWindowLongW(h, GWL_EXSTYLE) & ~(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE), dpi);
    int top = -nca.top, frame = top - GetSystemMetricsForDpi(SM_CYCAPTION, dpi);
    if (c.y - w.top < top - 1)
        return false;
    // Os limites vêm em pixels físicos. Converte para as coordenadas da janela.
    RECT v;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &v, sizeof v)))
        return false;
    POINT a{v.left, v.top}, b{v.right, v.bottom};
    if (!PerMonitorAware(h)) {
        PhysicalToLogicalPointForPerMonitorDPI(h, &a);
        PhysicalToLogicalPointForPerMonitorDPI(h, &b);
    }
    int border = IsZoomed(h) ? 0 : 1;
    out->left = a.x + border;
    out->right = b.x - border;
    out->top = IsZoomed(h) ? w.top + frame : a.y + border;
    out->bottom = w.top + top;
    return out->right - out->left > 60 && out->bottom - out->top > 8;
}

static bool IsDark(HWND h) {
    BOOL d = FALSE;
    DwmGetWindowAttribute(h, kDarkMode, &d, sizeof d);
    return d;
}

static COLORREF BarColor(HWND h, bool active) {
    COLORREF c = IsDark(h) ? g_set.dark : g_set.light;
    if (active)
        return c;
    auto mix = [](int v) { return v > 128 ? v - 6 : v + 6; };
    return RGB(mix(GetRValue(c)), mix(GetGValue(c)), mix(GetBValue(c)));
}

// Quais botões existem: 0 fechar, 1 minimizar, 2 maximizar.
static bool ButtonEnabled(HWND h, int i) {
    LONG st = GetWindowLongW(h, GWL_STYLE);
    if (i == 1)
        return st & WS_MINIMIZEBOX;
    if (i == 2)
        return st & WS_MAXIMIZEBOX;
    if (GetClassLongW(h, GCL_STYLE) & CS_NOCLOSE)
        return false;
    HMENU m = GetSystemMenu(h, FALSE);
    UINT s = m ? GetMenuState(m, SC_CLOSE, MF_BYCOMMAND) : 0;
    return s == (UINT)-1 || !(s & (MF_GRAYED | MF_DISABLED));
}

// Centro de cada botão, a partir da esquerda da sobreposição. À direita a ordem é a do
// Windows: minimizar, maximizar e fechar. Nos apps com barra própria é sempre assim: os
// botões deles ficam lá, e à esquerda há abas e menus.
static float ButtonX(const Frame& f, int i) {
    float s = Dpi(f.hwnd) / 96.f;
    if (!f.custom && g_set.left)
        return (20 + 20 * i) * s;
    const int fromRight[] = {20, 60, 40};
    return (f.rc.right - f.rc.left) - fromRight[i] * s;
}

static int ButtonAt(const Frame& f, POINT screen) {
    if (!PtInRect(&f.rc, screen))
        return -1;
    float s = Dpi(f.hwnd) / 96.f, x = (float)(screen.x - f.rc.left);
    for (int i = 0; i < 3; i++)
        if (fabsf(x - ButtonX(f, i)) <= 10 * s)
            return i;
    return -1;
}

static bool IsButton(LRESULT r) { return r == HTCLOSE || r == HTMAXBUTTON || r == HTMINBUTTON; }

// HTERROR quando o app não responde ou é executado como administrador.
static LRESULT HitTest(HWND h, int x, int y) {
    POINT pos{x, y};
    if (g_host && !PerMonitorAware(h))
        PhysicalToLogicalPointForPerMonitorDPI(h, &pos);  // o app espera as coordenadas dele
    auto ask = [&](HWND w) {
        DWORD_PTR r = 0;
        return SendMessageTimeoutW(w, WM_NCHITTEST, 0, MAKELPARAM(pos.x, pos.y), SMTO_ABORTIFHUNG, 100, &r) ? (LRESULT)(LONG_PTR)r : HTERROR;
    };
    LRESULT r = ask(h);
    // No Terminal e em apps WinUI, quem responde é uma janela filha sobre a barra.
    for (HWND w = h; r != HTERROR && !IsButton(r);) {
        POINT p{x, y};
        ScreenToClient(w, &p);
        HWND child = ChildWindowFromPointEx(w, p, CWP_SKIPINVISIBLE);
        if (!child || child == w)
            break;
        w = child;
        if (LRESULT c = ask(w); IsButton(c))
            return c;
    }
    return r;
}

// Pergunta ao próprio app onde ficam os botões. Chromium, Electron, WinUI e outros
// respondem ao WM_NCHITTEST com HTCLOSE, HTMAXBUTTON e HTMINBUTTON.
static bool Probe(Frame& f, const RECT& v) {
    int dpi = Dpi(f.hwnd), step = std::max(2, MulDiv(3, dpi, 96)), y = v.top + MulDiv(12, dpi, 96), left = 0, close = 0;
    bool in = false;
    for (int x = v.right - step; x > v.right - MulDiv(230, dpi, 96) && x > v.left; x -= step) {
        LRESULT r = HitTest(f.hwnd, x, y);
        if (r == HTERROR)
            return false;
        if (IsButton(r)) {
            in = true;
            left = x;
            close += r == HTCLOSE;
        } else if ((in ? left : v.right) - x > MulDiv(in ? 60 : 40, dpi, 96)) {  // um botão desativado deixa um vão
            break;
        }
    }
    if (close * step < MulDiv(18, dpi, 96))
        return false;
    int bottom = y;
    while (bottom < v.top + MulDiv(64, dpi, 96) && HitTest(f.hwnd, v.right - MulDiv(16, dpi, 96), bottom) == HTCLOSE)
        bottom++;
    f.probeW = std::max(v.right - left + step, (LONG)MulDiv(74, dpi, 96));
    // Na barra padrão, o Windows responde com medidas antigas, menores que os três botões
    // de 46 px que ele desenha.
    POINT client{0, 0};
    ClientToScreen(f.hwnd, &client);
    if (client.y - v.top >= MulDiv(28, dpi, 96) && GetWindowLongW(f.hwnd, GWL_STYLE) & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX))
        f.probeW = std::max(f.probeW, MulDiv(140, dpi, 96));
    f.probeH = bottom - v.top;
    return f.probeH >= MulDiv(18, dpi, 96);
}

static bool CustomRect(Frame& f, RECT* out) {
    HWND h = f.hwnd;
    // Sem exigir WS_SYSMENU: apps Electron, como o Claude, não usam esse estilo.
    if (!g_set.appButtons || g_set.keepSelf || !IsCandidate(h) || IsIconic(h) || !IsWindowVisible(h) ||
        (!g_host && !PerMonitorAware(h)) || (g_host && Ui::IsCloaked(h)))
        return false;
    RECT v;
    if (FAILED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, &v, sizeof v)))
        return false;
    bool zoomed = IsZoomed(h);
    int dpi = Dpi(h);
    if (!f.probed || f.zoomed != zoomed || f.probeDpi != dpi) {
        if (f.zoomed != zoomed)
            f.probeAt = 0;
        f.zoomed = zoomed;
        f.probeDpi = dpi;
        if (g_host && GetTickCount64() < f.probeAt)
            return false;
        f.probed = Probe(f, v);
        if (!f.probed) {  // insiste cada vez menos nos apps que não informam os botões
            f.probeFails = std::min(f.probeFails + 1, 6);
            f.probeAt = GetTickCount64() + (250ull << f.probeFails);
            return false;
        }
        f.probeFails = 0;
    }
    int border = zoomed ? 0 : 1, top = v.top + border;
    if (zoomed) {
        // Maximizados, apps como Configurações começam um pouco atrás da barra de menus. Ali
        // a amostra da cor viria dela, e não do app.
        MONITORINFO mi{sizeof mi};
        if (GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi) && mi.rcWork.top - top < f.probeH / 2)
            top = std::max(top, (int)mi.rcWork.top);
    }
    *out = {v.right - f.probeW, top, v.right - border, v.top + f.probeH};
    return out->left > v.left;
}

// Copia da tela a coluna logo à esquerda dos botões: é a cor da barra do app.
static bool Sample(Frame& f) {
    int h = f.rc.bottom - f.rc.top, x = f.rc.left - 3;
    if (h <= 0 || (!g_host && GetForegroundWindow() != f.hwnd))
        return false;
    for (int y : {f.rc.top + 2, (f.rc.top + f.rc.bottom) / 2, f.rc.bottom - 2})
        if (GetAncestor(WindowFromPoint({x, y}), GA_ROOT) != f.hwnd)
            return false;
    std::vector<UINT32> px((size_t)h);
    BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), 1, -h, 1, 32, BI_RGB}};
    void* bits = nullptr;
    HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (bmp) {
        HGDIOBJ old = SelectObject(dc, bmp);
        BitBlt(dc, 0, 0, 1, h, screen, x, f.rc.top, SRCCOPY);
        GdiFlush();
        for (int i = 0; i < h; i++)
            px[(size_t)i] = ((UINT32*)bits)[i] | 0xFF000000;
        SelectObject(dc, old);
        DeleteObject(bmp);
    }
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
    if (!bmp || px == f.back)
        return false;
    f.back = std::move(px);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Desenho

struct Pixels {
    UINT32* px;
    int w, h;

    void Blend(int x, int y, COLORREF c, float a) {
        if (x < 0 || y < 0 || x >= w || y >= h || a <= 0)
            return;
        UINT32& p = px[y * w + x];
        a = std::min(a, 1.f);
        auto mix = [&](int d, int s) { return (UINT32)(d + (s - d) * a + .5f); };
        p = 0xFF000000 | mix(p >> 16 & 255, GetRValue(c)) << 16 | mix(p >> 8 & 255, GetGValue(c)) << 8 | mix(p & 255, GetBValue(c));
    }
    void Circle(float cx, float cy, float r, COLORREF c) {
        for (int y = (int)(cy - r - 1); y <= (int)(cy + r + 1); y++)
            for (int x = (int)(cx - r - 1); x <= (int)(cx + r + 1); x++)
                Blend(x, y, c, r + .5f - hypotf(x + .5f - cx, y + .5f - cy));
    }
    void Line(float x0, float y0, float x1, float y1, float width, COLORREF c, float a) {
        float dx = x1 - x0, dy = y1 - y0, len = dx * dx + dy * dy;
        for (int y = (int)(std::min(y0, y1) - width - 1); y <= (int)(std::max(y0, y1) + width + 1); y++)
            for (int x = (int)(std::min(x0, x1) - width - 1); x <= (int)(std::max(x0, x1) + width + 1); x++) {
                float px_ = x + .5f - x0, py = y + .5f - y0;
                float t = std::clamp((px_ * dx + py * dy) / len, 0.f, 1.f);
                Blend(x, y, c, a * std::clamp(width / 2 + .5f - hypotf(px_ - t * dx, py - t * dy), 0.f, 1.f));
            }
    }
};

static HFONT TitleFont(int dpi) {
    static std::mutex lock;
    static std::vector<std::pair<int, HFONT>> cache;
    std::lock_guard l(lock);
    for (auto& i : cache)
        if (i.first == dpi)
            return i.second;
    LOGFONTW lf{};
    lf.lfHeight = -MulDiv(13, dpi, 96);
    lf.lfWeight = FW_SEMIBOLD;
    lf.lfQuality = ANTIALIASED_QUALITY;
    wcscpy_s(lf.lfFaceName, L"Segoe UI Variable Text Semibold");
    HFONT f = CreateFontIndirectW(&lf);
    cache.push_back({dpi, f});
    return f;
}

static void Paint(Frame& f) {
    int w = f.rc.right - f.rc.left, h = f.rc.bottom - f.rc.top, dpi = Dpi(f.hwnd);
    float s = dpi / 96.f;
    BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB}};
    void* bits = nullptr;
    HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        DeleteDC(dc);
        ReleaseDC(nullptr, screen);
        return;
    }
    HGDIOBJ oldBmp = SelectObject(dc, bmp);
    COLORREF bar = BarColor(f.hwnd, f.active);
    bool dark = GetRValue(bar) + GetGValue(bar) + GetBValue(bar) < 384;
    RECT all{0, 0, w, h};
    HBRUSH br = CreateSolidBrush(bar);
    FillRect(dc, &all, br);
    DeleteObject(br);

    if (g_set.title && !f.custom) {
        WCHAR t[256]{};
        InternalGetWindowText(f.hwnd, t, 256);
        // O mesmo recuo dos dois lados, para o título ficar no meio da janela.
        int side = (int)((g_set.left ? ButtonX(f, 2) : w - ButtonX(f, 1)) + 16 * s);
        RECT r{side, 0, w - side, h - (int)s};
        HGDIOBJ oldFont = SelectObject(dc, TitleFont(dpi));
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, dark ? (f.active ? RGB(240, 241, 244) : RGB(140, 143, 150)) : (f.active ? RGB(24, 26, 31) : RGB(150, 153, 160)));
        // Título longo demais fica alinhado à esquerda, com reticências.
        SIZE sz;
        GetTextExtentPoint32W(dc, t, (int)wcslen(t), &sz);
        UINT align = sz.cx > r.right - r.left ? DT_LEFT : DT_CENTER;
        DrawTextW(dc, t, -1, &r, align | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(dc, oldFont);
    }
    GdiFlush();

    Pixels p{(UINT32*)bits, w, h};
    for (int i = 0; i < w * h; i++)  // o GDI zera o canal alfa
        p.px[i] |= 0xFF000000;
    if (f.custom && !f.back.empty()) {
        for (int y = 0; y < h; y++)
            std::fill_n(p.px + y * w, w, f.back[std::min((size_t)y, f.back.size() - 1)]);
        UINT32 b = f.back[f.back.size() / 2];
        dark = (b & 255) + (b >> 8 & 255) + (b >> 16 & 255) < 384;
    }

    const COLORREF col[] = {RGB(0xFF, 0x5F, 0x57), RGB(0xFE, 0xBC, 0x2E), RGB(0x28, 0xC8, 0x40)};
    float cy = h / 2.f;
    for (int i = 0; i < 3; i++) {
        float cx = ButtonX(f, i);
        bool enabled = ButtonEnabled(f.hwnd, i), on = enabled && (f.active || f.hover >= 0);
        COLORREF c = on ? col[i] : dark ? RGB(0x5A, 0x5D, 0x64) : RGB(0xCD, 0xD0, 0xD6);
        if (on && f.pressed == i)
            c = RGB(GetRValue(c) * 3 / 4, GetGValue(c) * 3 / 4, GetBValue(c) * 3 / 4);
        p.Circle(cx, cy, 6.25f * s, c);
        if (!enabled || f.hover < 0)
            continue;
        float g = 2.3f * s, k = 2.9f * s, lw = 1.25f * s;
        if (i == 0) {
            p.Line(cx - g, cy - g, cx + g, cy + g, lw, 0, .58f);
            p.Line(cx - g, cy + g, cx + g, cy - g, lw, 0, .58f);
        } else {
            p.Line(cx - k, cy, cx + k, cy, lw, 0, .58f);
            if (i == 2 && !IsZoomed(f.hwnd))
                p.Line(cx, cy - k, cx, cy + k, lw, 0, .58f);
        }
    }

    if (!IsZoomed(f.hwnd)) {  // acompanha os cantos arredondados do DWM
        float r = 7.f * s;
        for (int y = 0; y < (int)r + 1 && y < h; y++)
            for (int x = 0; x < (int)r + 1 && x < w; x++) {
                float a = x + .5f < r && y + .5f < r ? std::clamp(r + .5f - hypotf(r - x - .5f, r - y - .5f), 0.f, 1.f) : 1.f;
                if (a >= 1)
                    continue;
                for (int q : {f.custom ? -1 : y * w + x, y * w + w - 1 - x}) {
                    if (q < 0)
                        continue;
                    UINT32 v = p.px[q];
                    auto m = [&](int sh) { return (UINT32)((v >> sh & 255) * a + .5f) << sh; };
                    p.px[q] = (UINT32)(255 * a + .5f) << 24 | m(16) | m(8) | m(0);
                }
            }
    }

    POINT pos{f.rc.left, f.rc.top}, zero{};
    SIZE size{w, h};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(f.overlay, screen, &pos, &size, dc, &zero, 0, &bf, ULW_ALPHA);
    SelectObject(dc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

////////////////////////////////////////////////////////////////////////////////
// Janelas

static void SetBarColor(Frame& f, bool on) {
    COLORREF c = on ? BarColor(f.hwnd, f.active) : 0xFFFFFFFF;  // DWMWA_COLOR_DEFAULT
    DwmSetWindowAttribute(f.hwnd, kCaptionColor, &c, sizeof c);
    f.colored = on;
    f.color = c;
}

static void RemoveOverlay(Frame& f) {
    if (f.overlay) {
        DestroyWindow(f.overlay);
        f.overlay = nullptr;
    }
    if (f.colored)
        SetBarColor(f, false);
    f.styled = false;
}

static void LayoutFinder(Finder& f);
static void RemoveFinder(Finder& f);
static void FinderMessage(Finder& f, UINT m, WPARAM w);

// Mantém os botões logo acima da janela do app, mas abaixo do que estiver sobre ela. Ser
// dono da sobreposição faria isso sozinho, só que ligaria a fila de entrada do app à nossa:
// um app travado travaria os demais.
static void Stack(Frame& f) {
    bool top = GetWindowLongW(f.hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST;
    HWND prev = GetWindow(f.hwnd, GW_HWNDPREV);
    if (prev == f.overlay)
        return;
    const UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER;
    if (top != !!(GetWindowLongW(f.overlay, GWL_EXSTYLE) & WS_EX_TOPMOST))
        SetWindowPos(f.overlay, top ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, flags);
    if (!prev || (!top && GetWindowLongW(prev, GWL_EXSTYLE) & WS_EX_TOPMOST))
        prev = top ? HWND_TOPMOST : HWND_TOP;
    SetWindowPos(f.overlay, prev, 0, 0, 0, 0, flags);
}

// Sempre chamada na thread da janela ou, em `g_host`, na thread das sobreposições.
static void Update(Frame& f, bool repaint) {
    if (f.busy)
        return;
    if (f.finder) {
        LayoutFinder(*f.finder);
        return;
    }
    f.busy = true;
    f.contrast = g_hc.on;
    if (f.contrast) {  // a barra de título e os botões são os do Windows, nas cores do tema
        if (!g_host)
            RemoveOverlay(f);
        else if (f.overlay)  // de fora, ela só se esconde: o temporizador dela a traz de volta
            ShowWindow(f.overlay, SW_HIDE);
        f.rc = {};
        f.busy = false;
        return;
    }
    RECT r{};
    bool standard = !g_host && g_set.buttons && TitleRect(f.hwnd, &r), custom = !standard && g_set.buttons && CustomRect(f, &r);
    if (f.overlay && (standard ? f.custom : !f.custom) && (standard || custom))
        RemoveOverlay(f);  // o app trocou de tipo de barra
    if (!standard && !custom) {
        // Minimizada ou oculta: a sobreposição some junto com a janela dona, se houver.
        if (g_host) {
            if (f.overlay && IsWindowVisible(f.overlay))
                ShowWindow(f.overlay, SW_HIDE);
        } else if (f.overlay && IsWindowVisible(f.hwnd) && !IsIconic(f.hwnd)) {
            if (f.custom && g_set.buttons && g_set.appButtons && !g_set.keepSelf)  // tela cheia, por exemplo
                ShowWindow(f.overlay, SW_HIDE);
            else
                RemoveOverlay(f);
        }
        f.busy = false;
        return;
    }
    if (!f.overlay) {
        f.custom = custom;
        auto old = g_host ? nullptr : SetThreadDpiAwarenessContext(GetWindowDpiAwarenessContext(f.hwnd));
        f.overlay = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | (custom ? 0 : WS_EX_TRANSPARENT), kOverlayClass, L"",
                                    WS_POPUP | (custom ? 0 : WS_DISABLED), r.left, r.top, 1, 1, g_host ? nullptr : f.hwnd, nullptr, g_inst, &f);
        if (old)
            SetThreadDpiAwarenessContext(old);
        if (!f.overlay) {
            f.busy = false;
            return;
        }
        f.styled = repaint = true;
        f.active = GetForegroundWindow() == f.hwnd;
        if (custom)
            SetTimer(f.overlay, 1, 600, nullptr);
        else
            SetBarColor(f, true);
    }
    if (g_host)
        if (bool active = GetForegroundWindow() == f.hwnd; active != f.active) {
            f.active = active;
            repaint = true;
        }
    bool resized = r.right - r.left != f.rc.right - f.rc.left || r.bottom - r.top != f.rc.bottom - f.rc.top;
    bool moved = !EqualRect(&r, &f.rc);
    f.rc = r;
    if (f.custom && f.back.empty() && !Sample(f)) {
        // Ainda sem uma amostra da barra do app: tenta de novo no próximo ciclo.
        f.rc = {};
        SetTimer(f.overlay, 1, 120, nullptr);
        f.busy = false;
        return;
    }
    if (repaint || resized)
        Paint(f);
    else if (moved)
        SetWindowPos(f.overlay, nullptr, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    if (!IsWindowVisible(f.overlay))
        ShowWindow(f.overlay, SW_SHOWNOACTIVATE);
    if (g_host)
        Stack(f);
    f.busy = false;
}

// Os apps com barra própria mudam de cor e de modo sem avisar.
static void Watch(Frame& f) {
    if (!IsWindowVisible(f.hwnd) || IsIconic(f.hwnd))
        return;
    SetTimer(f.overlay, 1, GetForegroundWindow() == f.hwnd ? 400 : 1500, nullptr);
    if (f.rc.right > f.rc.left && f.probed) {
        POINT c{f.rc.right - MulDiv(16, Dpi(f.hwnd), 96), (f.rc.top + f.rc.bottom) / 2};
        if (HitTest(f.hwnd, c.x, c.y) != HTCLOSE)
            f.probed = false;
    }
    bool changed = Sample(f);
    if (changed)  // a cor ainda pode estar mudando, como ao abrir o app
        SetTimer(f.overlay, 1, 100, nullptr);
    Update(f, changed);
}

static void Press(HWND h, int button) {
    PostMessageW(h, WM_SYSCOMMAND, button == 0 ? SC_CLOSE : button == 1 ? SC_MINIMIZE : IsZoomed(h) ? SC_RESTORE : SC_MAXIMIZE, 0);
}

// Nas janelas comuns, a sobreposição é transparente ao mouse e quem responde é a
// própria janela. Nos apps com barra própria, ela recebe os cliques.
static LRESULT CALLBACK OverlayProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_NCCREATE)
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCTW*)l)->lpCreateParams);
    auto* f = (Frame*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!f)
        return DefWindowProcW(h, m, w, l);
    if (m == WM_NCDESTROY) {
        SetWindowLongPtrW(h, GWLP_USERDATA, 0);
        f->overlay = nullptr;
        f->styled = false;
        return DefWindowProcW(h, m, w, l);
    }
    if (!f->custom)
        return DefWindowProcW(h, m, w, l);
    POINT p{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
    if (m >= WM_MOUSEFIRST && m <= WM_MOUSELAST)
        ClientToScreen(h, &p);
    LPARAM pos = MAKELPARAM(p.x, p.y);
    bool edge = !IsZoomed(f->hwnd) && p.y - f->rc.top < MulDiv(4, Dpi(f->hwnd), 96);
    int i = ButtonAt(*f, p);
    if (i >= 0 && !ButtonEnabled(f->hwnd, i))
        i = -1;
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_TIMER:
            Watch(*f);
            return 0;
        case WM_MOUSEMOVE: {
            SetCursor(LoadCursorW(nullptr, edge && i < 0 ? IDC_SIZENS : IDC_ARROW));
            if (i != f->hover) {
                f->hover = i;
                Paint(*f);
            }
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            return 0;
        }
        case WM_MOUSELEAVE:
            f->hover = -1;
            Paint(*f);
            return 0;
        case WM_LBUTTONDOWN:
            SetForegroundWindow(f->hwnd);
            if (i >= 0) {
                f->pressed = i;
                SetCapture(h);
                Paint(*f);
            } else {
                PostMessageW(f->hwnd, WM_NCLBUTTONDOWN, edge ? HTTOP : HTCAPTION, pos);
            }
            return 0;
        case WM_LBUTTONUP:
            if (f->pressed >= 0) {
                bool hit = i == f->pressed;
                f->pressed = -1;
                ReleaseCapture();
                Paint(*f);
                if (hit)
                    Press(f->hwnd, i);
            }
            return 0;
        case WM_LBUTTONDBLCLK:
            if (i < 0)
                Press(f->hwnd, 2);
            return 0;
        case WM_RBUTTONUP:
            PostMessageW(f->hwnd, 0x313 /*WM_POPUPSYSTEMMENU*/, 0, pos);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

////////////////////////////////////////////////////////////////////////////////
// Menus nativos: de contexto, das barras de menus e do sistema
//
// Quando um menu vai abrir, seus itens viram "owner-draw" e a janela dona passa a
// desenhá-los aqui. O texto continua no item, então o app não percebe a diferença.
// Ao fechar, os itens voltam ao tipo original.

bool g_isExplorer;

struct MenuItem {
    UINT type = 0, id = 0;
    HMENU sub = nullptr;
    HBITMAP image = nullptr;
    HBITMAP bitmap = nullptr;  // o que estava no item: volta quando o menu fecha
    std::wstring text, keys;
    PCWSTR glyph = nullptr;
    int accel = -1;  // posição da letra sublinhada
    bool drawn = false;  // já era desenhado pelo Explorador
    int height = 0;
    bool first = false, last = false;  // pontas de uma coluna
    bool checked = false, radio = false, ours = false;
};

constexpr UINT kColumn = MFT_MENUBREAK | MFT_MENUBARBREAK;

struct Popup {
    HMENU menu = nullptr;
    HWND window = nullptr;
    HBRUSH back = nullptr;
    DWORD thread = 0;
    int dpi = 96, next = 0;
    bool dark = false, native = false, checks = false, images = false;
    bool shell = false;  // menu do Explorador, que já vem com desenho próprio
    std::vector<MenuItem> items;
};

std::mutex g_menuLock;
std::vector<Popup*> g_popups;  // cada um só é usado pela thread que o abriu
std::atomic<int> g_depth;      // chamadas em andamento dentro deste módulo

struct InCall {
    InCall() { g_depth++; }
    ~InCall() { g_depth--; }
};

// Bitmap de 32 bits com alfa pré-multiplicado.
struct Layer {
    HDC dc;
    HBITMAP bmp;
    HGDIOBJ old;
    UINT32* px = nullptr;
    int w, h;

    Layer(int w_, int h_) : w(std::max(1, w_)), h(std::max(1, h_)) {
        BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB}};
        dc = CreateCompatibleDC(nullptr);
        // Sem memória ou sem objetos do GDI, `px` fica nulo: quem lê os pixels confere antes.
        bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
        old = SelectObject(dc, bmp);
    }
    ~Layer() {
        SelectObject(dc, old);
        DeleteObject(bmp);
        DeleteDC(dc);
    }
    Layer(const Layer&) = delete;

    void Over(int x, int y, UINT32 rgb, float a) {
        if (x < 0 || y < 0 || x >= w || y >= h || a <= 0 || !px)
            return;
        UINT32& d = px[y * w + x];
        a = std::min(a, 1.f);
        auto ch = [&](int sh) { return (UINT32)((d >> sh & 255) * (1 - a) + (rgb >> sh & 255) * a + .5f) << sh; };
        d = (UINT32)((d >> 24) * (1 - a) + 255 * a + .5f) << 24 | ch(16) | ch(8) | ch(0);
    }
    void Round(float l, float t, float r, float b, float rad, UINT32 rgb, float a) {
        float cx = (l + r) / 2, cy = (t + b) / 2, hx = (r - l) / 2 - rad, hy = (b - t) / 2 - rad;
        for (int y = std::max(0, (int)t - 1); y < std::min(h, (int)b + 2); y++)
            for (int x = std::max(0, (int)l - 1); x < std::min(w, (int)r + 2); x++) {
                float qx = std::max(fabsf(x + .5f - cx) - hx, 0.f), qy = std::max(fabsf(y + .5f - cy) - hy, 0.f);
                Over(x, y, rgb, a * std::clamp(rad + .5f - hypotf(qx, qy), 0.f, 1.f));
            }
    }
    // O GDI não escreve alfa: o texto é desenhado em branco sobre preto e usado como
    // máscara de cobertura.
    void Text(HFONT f, PCWSTR s, int n, RECT r, UINT fmt, UINT32 rgb, float a = 1) {
        int tw = r.right - r.left, th = r.bottom - r.top;
        if (tw <= 0 || th <= 0 || !n)
            return;
        Layer m(tw, th);
        if (!m.px)
            return;
        RECT t{0, 0, tw, th};
        HGDIOBJ of = SelectObject(m.dc, f);
        SetBkMode(m.dc, TRANSPARENT);
        SetTextColor(m.dc, RGB(255, 255, 255));
        DrawTextW(m.dc, s, n, &t, fmt | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
        SelectObject(m.dc, of);
        GdiFlush();
        for (int y = 0; y < th; y++)
            for (int x = 0; x < tw; x++)
                if (UINT32 v = m.px[y * tw + x] >> 8 & 255)
                    Over(r.left + x, r.top + y, rgb, v / 255.f * a);
    }
};

struct MenuFonts {
    HFONT text, icon, small;
};

static int CALLBACK FontFound(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM p) {
    *(bool*)p = true;
    return 0;
}

static const MenuFonts& Fonts(int dpi) {
    static std::mutex lock;
    static std::map<int, MenuFonts> cache;
    static std::wstring face;
    std::lock_guard l(lock);
    if (face.empty()) {
        HDC dc = GetDC(nullptr);
        for (const std::wstring& f : {StrSetting(L"font"), std::wstring(L"SF Pro Text"), std::wstring(L"SF Pro"), std::wstring(L"Inter"), std::wstring(L"Segoe UI Variable Text"), std::wstring(L"Segoe UI")}) {
            LOGFONTW lf{};
            lf.lfCharSet = DEFAULT_CHARSET;
            wcsncpy_s(lf.lfFaceName, f.c_str(), _TRUNCATE);
            bool found = false;
            if (!f.empty())
                EnumFontFamiliesExW(dc, &lf, FontFound, (LPARAM)&found, 0);
            if (found) {
                face = lf.lfFaceName;
                break;
            }
        }
        ReleaseDC(nullptr, dc);
        if (face.empty())
            face = L"Segoe UI";
    }
    auto it = cache.find(dpi);
    if (it != cache.end())
        return it->second;
    auto make = [&](PCWSTR name, float size) {
        LOGFONTW lf{};
        lf.lfHeight = -(int)(size * dpi / 96 + .5f);
        lf.lfWeight = FW_NORMAL;
        lf.lfQuality = ANTIALIASED_QUALITY;
        lf.lfCharSet = DEFAULT_CHARSET;
        wcsncpy_s(lf.lfFaceName, name, _TRUNCATE);
        return CreateFontIndirectW(&lf);
    };
    return cache[dpi] = {make(face.c_str(), 13), make(L"Segoe Fluent Icons", 14.5f), make(L"Segoe Fluent Icons", 10)};
}

// Ícones para os comandos mais comuns, em português e em inglês.
static PCWSTR GlyphFor(std::wstring t) {
    static const struct {
        PCWSTR names, glyph;
    } map[] = {
        {L"|abrir|open|", L"\uE8E5"},
        {L"|abrir em nova janela|abrir em uma nova janela|open in new window|", L"\uE8A7"},
        {L"|abrir em nova guia|abrir em uma nova guia|open in new tab|", L"\uF7ED"},
        {L"|abrir com|open with|", L"\uE7AC"},
        {L"|abrir no terminal|open in terminal|", L"\uE756"},
        {L"|abrir local do arquivo|open file location|", L"\uE838"},
        {L"|executar como administrador|run as administrator|", L"\uE7EF"},
        {L"|recortar|cut|", L"\uE8C6"},
        {L"|copiar|copy|", L"\uE8C8"},
        {L"|copiar como caminho|copiar caminho|copy as path|", L"\uE8C8"},
        {L"|colar|paste|", L"\uE77F"},
        {L"|colar atalho|criar atalho|criar atalhos|create shortcut|paste shortcut|", L"\uE71B"},
        {L"|excluir|deletar|apagar|delete|", L"\uE74D"},
        {L"|esvaziar lixeira|empty recycle bin|", L"\uE74D"},
        {L"|renomear|rename|", L"\uE8AC"},
        {L"|propriedades|properties|", L"\uE946"},
        {L"|atualizar|refresh|", L"\uE72C"},
        {L"|desfazer|undo|", L"\uE7A7"},
        {L"|refazer|redo|", L"\uE7A6"},
        {L"|selecionar tudo|select all|", L"\uE8B3"},
        {L"|imprimir|print|", L"\uE749"},
        {L"|salvar|save|", L"\uE74E"},
        {L"|salvar como|save as|", L"\uE792"},
        {L"|novo|nova|new|", L"\uE710"},
        {L"|localizar|pesquisar|procurar|find|search|", L"\uE721"},
        {L"|enviar para|send to|", L"\uE724"},
        {L"|compartilhar|share|", L"\uE72D"},
        {L"|exibir|visualizar|view|", L"\uE8A9"},
        {L"|classificar por|sort by|", L"\uE8CB"},
        {L"|agrupar por|group by|", L"\uF168"},
        {L"|personalizar|personalize|", L"\uE771"},
        {L"|personalizar esta pasta|customize this folder|", L"\uE771"},
        {L"|configurações de exibição|display settings|", L"\uE7F4"},
        {L"|restaurar versões anteriores|restaurar as versões anteriores|restore previous versions|", L"\uE81C"},
        {L"|fixar no acesso rápido|fixar em início|fixar em iniciar|fixar na barra de tarefas|pin to quick access|pin to start|pin to taskbar|", L"\uE718"},
        {L"|desafixar do acesso rápido|remover do acesso rápido|unpin from quick access|", L"\uE77A"},
        {L"|adicionar a favoritos|adicionar aos favoritos|add to favorites|", L"\uE734"},
        {L"|expandir|expand|", L"\uE70D"},
        {L"|ajuda|help|", L"\uE897"},
        {L"|configurações|ajustes|opções|settings|options|", L"\uE713"},
        {L"|restaurar|restore|", L"\uE923"},
        {L"|mover|move|", L"\uE7C2"},
        {L"|tamanho|size|", L"\uE740"},
        {L"|minimizar|minimize|", L"\uE921"},
        {L"|maximizar|maximize|", L"\uE922"},
        {L"|fechar|close|", L"\uE8BB"},
    };
    while (!t.empty() && (t.back() == L'.' || t.back() == L'…' || t.back() == L' '))
        t.pop_back();
    if (t.empty() || t.size() > 60)
        return nullptr;
    t = L"|" + Lower(t) + L"|";
    for (auto& i : map)
        if (wcsstr(i.names, t.c_str()))
            return i.glyph;
    return nullptr;
}

static int MenuDpi(HWND h) {
    UINT d = GetDpiForWindow(h);
    return d ? (int)d : 96;
}

static Popup* FindPopup(HMENU m) {
    std::lock_guard l(g_menuLock);
    for (auto* p : g_popups)
        if (p->menu == m && p->thread == GetCurrentThreadId())
            return p;
    return nullptr;
}

// WM_MEASUREITEM não diz de qual menu é o item: vale o último aberto pela thread.
static Popup* LastPopup() {
    std::lock_guard l(g_menuLock);
    for (size_t i = g_popups.size(); i-- > 0;)
        if (g_popups[i]->thread == GetCurrentThreadId())
            return g_popups[i];
    return nullptr;
}

static void Glass(HWND w, bool on, bool dark) {
    struct Accent {
        int state, flags;
        DWORD color;
        int anim;
    } a{on ? 4 /*ACCENT_ENABLE_ACRYLICBLURBEHIND*/ : 0, 0, on ? (dark ? 0xC4282422 : 0xC0FAF8F7) : 0, 0};
    struct Data {
        int attr;
        void* p;
        SIZE_T n;
    } d{19 /*WCA_ACCENT_POLICY*/, &a, sizeof a};
    static auto set = (BOOL(WINAPI*)(HWND, Data*))GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");
    if (set)
        set(w, &d);
    int round = on ? 2 /*DWMWCP_ROUND*/ : 0;
    COLORREF border = !on ? 0xFFFFFFFF : dark ? RGB(0x50, 0x53, 0x5A) : RGB(0xCB, 0xCE, 0xD4);
    DwmSetWindowAttribute(w, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &round, sizeof round);
    DwmSetWindowAttribute(w, 34 /*DWMWA_BORDER_COLOR*/, &border, sizeof border);
}

struct MenuSearch {
    HMENU menu;
    HWND found;
};

static BOOL CALLBACK FindMenuWindow(HWND h, LPARAM l) {
    auto& c = *(MenuSearch*)l;
    if (ClassOf(h) == L"#32768" && (HMENU)SendMessageW(h, 0x1E1 /*MN_GETHMENU*/, 0, 0) == c.menu)
        c.found = h;
    return !c.found;
}

static void StyleWindow(Popup& p, HDC dc) {
    if (p.window || p.native)
        return;
    HWND w = dc ? WindowFromDC(dc) : nullptr;
    if (!w || ClassOf(w) != L"#32768") {
        MenuSearch c{p.menu, nullptr};
        EnumThreadWindows(p.thread, FindMenuWindow, (LPARAM)&c);
        w = c.found;
    }
    if (!w)
        return;
    p.window = w;
    Glass(w, true, p.dark);
}

// Ao desenhar um menu, o Explorador tira a imagem do item e a guarda, com uma cópia do
// texto, no bloco apontado pelos dados do item. O texto confirma que o bloco é esse.
static HBITMAP StoredImage(ULONG_PTR data, PCWSTR text) {
    auto readable = [](ULONG_PTR p, size_t n) {
        MEMORY_BASIC_INFORMATION m{};
        return p > 0xFFFF && VirtualQuery((void*)p, &m, sizeof m) && m.State == MEM_COMMIT && !(m.Protect & (PAGE_NOACCESS | PAGE_GUARD)) && p + n <= (ULONG_PTR)m.BaseAddress + m.RegionSize;
    };
    auto* v = (const ULONG_PTR*)data;
    size_t n = wcslen(text);
    if (!n || !readable(data, 8 * sizeof *v) || v[1] != n || !readable(v[0], n * sizeof *text) || wcsncmp((PCWSTR)v[0], text, n))
        return nullptr;
    for (int i = 3; i < 7; i++)
        if (GetObjectType((HGDIOBJ)v[i]) == OBJ_BITMAP)
            return (HBITMAP)v[i];
    return nullptr;
}

static void ReadItems(Popup& p) {
    int n = std::max(0, GetMenuItemCount(p.menu));
    std::vector<MenuItem> v((size_t)n);
    p.checks = p.images = false;
    for (int i = 0; i < n; i++) {
        WCHAR text[512]{};
        MENUITEMINFOW m{sizeof m};
        m.fMask = MIIM_FTYPE | MIIM_ID | MIIM_SUBMENU | MIIM_BITMAP | MIIM_CHECKMARKS | MIIM_STATE | MIIM_STRING | MIIM_DATA;
        m.dwTypeData = text;
        m.cch = 512;
        if (!GetMenuItemInfoW(p.menu, (UINT)i, TRUE, &m))
            continue;
        auto& d = v[(size_t)i];
        // Um item já convertido nesta abertura mantém o tipo original guardado.
        for (auto& o : p.items)
            if (o.ours && o.id == m.wID && o.sub == m.hSubMenu && (o.type & MFT_SEPARATOR) == (m.fType & MFT_SEPARATOR)) {
                m.fType &= ~(UINT)MFT_OWNERDRAW;
                if (o.type & MFT_MENUBARBREAK && m.fType & MFT_MENUBREAK)
                    m.fType ^= kColumn;
                if (!m.hbmpItem)
                    m.hbmpItem = o.bitmap;
                d.drawn = o.drawn;
                break;
            }
        // O Explorador desenha os menus dele, mas mantém o texto e a imagem nos itens.
        if (p.shell && m.fType & MFT_OWNERDRAW && (*text || m.fType & MFT_SEPARATOR)) {
            m.fType &= ~(UINT)MFT_OWNERDRAW;
            d.drawn = true;
        }
        d.bitmap = m.hbmpItem;
        if (d.drawn && !m.hbmpItem)
            m.hbmpItem = StoredImage(m.dwItemData, text);
        d.type = m.fType;
        d.id = m.wID;
        d.sub = m.hSubMenu;
        d.checked = m.fState & MFS_CHECKED;
        d.radio = m.fType & MFT_RADIOCHECK;
        d.image = m.hbmpItem ? m.hbmpItem : !d.checked ? m.hbmpUnchecked : nullptr;
        if (m.fType & (MFT_OWNERDRAW | MFT_BITMAP | MFT_RIGHTORDER))
            p.native = true;  // o app já desenha este menu
        std::wstring s = text;
        if (size_t t = s.find(L'\t'); t != s.npos) {
            d.keys = s.substr(t + 1);
            s.resize(t);
        }
        for (size_t k = 0; k < s.size(); k++) {
            if (s[k] == L'&') {
                if (k + 1 < s.size() && s[k + 1] != L'&')
                    d.accel = (int)d.text.size();
                if (++k >= s.size())
                    break;
            }
            d.text += s[k];
        }
        // Constantes HBMMENU: 1 é desenhada pelo app; 8 a 11 são as do menu do sistema.
        INT_PTR sys = (INT_PTR)d.image;
        if (sys >= 2 && sys <= 11) {
            d.image = nullptr;
            d.glyph = sys == 8 ? L"\uE8BB" : sys == 9 ? L"\uE923" : sys == 10 ? L"\uE922" : sys == 11 ? L"\uE921" : nullptr;
        }
        if (!d.image && !d.glyph)
            d.glyph = GlyphFor(d.text);
        // "Mover" e "Tamanho" só são comandos da janela no menu do sistema.
        if (d.glyph && (*d.glyph == 0xE7C2 || *d.glyph == 0xE740) && (d.id < 0xF000 || d.id > 0xF1FF))
            d.glyph = nullptr;
        p.checks |= d.checked;
        p.images |= d.image || d.glyph;
        d.ours = true;
        d.first = !i || d.type & kColumn;
        d.last = i == n - 1;
        if (i && d.first)
            v[(size_t)i - 1].last = true;
    }
    p.items = std::move(v);
}

static void Convert(Popup& p) {
    ReadItems(p);
    if (p.native || p.items.empty())
        return;
    for (size_t i = 0; i < p.items.size(); i++) {
        MENUITEMINFOW m{sizeof m};
        auto& d = p.items[i];
        m.fMask = MIIM_FTYPE;
        m.fType = d.type | MFT_OWNERDRAW;
        if (m.fType & MFT_MENUBARBREAK)  // sem a linha clara entre as colunas
            m.fType = (m.fType & ~kColumn) | MFT_MENUBREAK;
        if (d.bitmap)  // com um bitmap no item, o Windows ignora a altura pedida
            m.fMask |= MIIM_BITMAP;
        SetMenuItemInfoW(p.menu, (UINT)i, TRUE, &m);
    }
}

// Devolve um item ao estado em que o app o deixou.
static void Restore(Popup& p, UINT at) {
    WCHAR text[512]{};
    MENUITEMINFOW m{sizeof m};
    m.fMask = MIIM_FTYPE | MIIM_ID | MIIM_SUBMENU | MIIM_BITMAP | MIIM_STRING;
    m.dwTypeData = text;
    m.cch = 512;
    if (!GetMenuItemInfoW(p.menu, at, TRUE, &m) || !(m.fType & MFT_OWNERDRAW))
        return;
    auto same = [&](const MenuItem& i) { return i.ours && i.id == m.wID && i.sub == m.hSubMenu && (i.type & MFT_SEPARATOR) == (m.fType & MFT_SEPARATOR); };
    MenuItem* d = at < p.items.size() && same(p.items[at]) ? &p.items[at] : nullptr;
    for (size_t k = 0; k < p.items.size() && !d; k++)
        if (same(p.items[k]))
            d = &p.items[k];
    if (!d)
        return;
    m.fMask = MIIM_FTYPE;
    if (!d->drawn) {
        m.fType &= ~(UINT)MFT_OWNERDRAW;
        if (*text)  // sem regravar o texto e a imagem, o Windows deixa de desenhar o item
            m.fMask |= MIIM_STRING | MIIM_BITMAP;
    }
    if (d->type & MFT_MENUBARBREAK && m.fType & MFT_MENUBREAK)
        m.fType ^= kColumn;
    if (!m.hbmpItem && d->bitmap) {
        m.fMask |= MIIM_BITMAP;
        m.hbmpItem = d->bitmap;
    }
    SetMenuItemInfoW(p.menu, at, TRUE, &m);
}

// Pastas, inclusive nas janelas de abrir e salvar, área de trabalho e barra de tarefas.
static bool ShellMenus(HWND owner) {
    auto c = ClassOf(owner);
    return g_isExplorer || c == L"SHELLDLL_DefView" || c == L"NamespaceTreeControl" || c == L"SysTreeView32" || c == L"CtrlNotifySink";
}

static void OpenMenu(HWND owner, HMENU menu) {
    LoadContrast();
    if (g_hc.on)  // o menu fica como o Windows o desenha, nas cores do tema
        return;
    auto* p = FindPopup(menu);
    if (!p) {
        p = new Popup;
        p->menu = menu;
        p->thread = GetCurrentThreadId();
        std::lock_guard l(g_menuLock);
        g_popups.push_back(p);
    }
    p->dpi = MenuDpi(owner);
    p->dark = AppsDark();
    LoadAccent();  // a cor do Windows pode ter mudado
    p->shell = ShellMenus(owner);
    p->next = 0;
    Convert(*p);
    if (p->native || p->items.empty())
        return;
    MENUINFO mi{sizeof mi};
    mi.fMask = MIM_BACKGROUND;
    GetMenuInfo(menu, &mi);
    HBRUSH black = (HBRUSH)GetStockObject(BLACK_BRUSH);  // preto sem alfa: transparente no vidro
    if (mi.hbrBack != black)
        p->back = mi.hbrBack;
    mi.hbrBack = black;
    SetMenuInfo(menu, &mi);
    StyleWindow(*p, nullptr);
}

static void CloseMenu(HMENU menu) {
    auto* p = FindPopup(menu);
    if (!p)
        return;
    if (!p->native && IsMenu(menu)) {
        for (int i = 0, n = GetMenuItemCount(menu); i < n; i++)
            Restore(*p, (UINT)i);
        MENUINFO mi{sizeof mi};
        mi.fMask = MIM_BACKGROUND;
        mi.hbrBack = p->back;
        SetMenuInfo(menu, &mi);
    }
    // O Windows reaproveita a janela do menu: outro app pode usá-la sem o vidro.
    if (p->window && IsWindow(p->window))
        Glass(p->window, false, false);
    std::lock_guard l(g_menuLock);
    std::erase(g_popups, p);
    delete p;
}

static int MenuTextWidth(HFONT f, const std::wstring& s) {
    if (s.empty())
        return 0;
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, f);
    SIZE z{};
    GetTextExtentPoint32W(dc, s.c_str(), (int)s.size(), &z);
    SelectObject(dc, old);
    DeleteDC(dc);
    return z.cx;
}

static bool Measure(MEASUREITEMSTRUCT& m) {
    auto* p = LastPopup();
    if (!p || p->native || p->items.empty())
        return false;
    int n = (int)p->items.size(), at = -1;
    for (int k = 0; k < n && at < 0; k++)
        if (p->items[(size_t)((p->next + k) % n)].id == m.itemID)
            at = (p->next + k) % n;
    if (at < 0)
        return false;
    p->next = at + 1;
    StyleWindow(*p, nullptr);
    auto& i = p->items[(size_t)at];
    auto d = [&](int v) { return MulDiv(v, p->dpi, 96); };
    i.height = i.type & MFT_SEPARATOR ? d(11) : d(26);
    m.itemHeight = (UINT)(i.height + (i.first ? d(5) : 0) + (i.last ? d(5) : 0));
    auto& f = Fonts(p->dpi);
    int w = d(14) + (p->checks ? d(18) : 0) + (p->images ? d(25) : 0) + MenuTextWidth(f.text, i.text) + d(26);
    if (!i.keys.empty())
        w += d(22) + MenuTextWidth(f.text, i.keys);
    else if (i.sub)
        w += d(16);
    // O Windows soma a largura da marca de seleção aos itens owner-draw.
    m.itemWidth = (UINT)std::max(d(120), w - GetSystemMetricsForDpi(SM_CXMENUCHECK, (UINT)p->dpi));
    return true;
}

// Desenha a imagem do item. As que o próprio app desenha são pedidas a ele.
static void DrawImage(Layer& l, HWND owner, const DRAWITEMSTRUCT& d, const MenuItem& i, int x, int cy, int box, float alpha) {
    int w = box, h = box;
    if (i.image == HBMMENU_CALLBACK) {
        MEASUREITEMSTRUCT ms{};
        ms.CtlType = ODT_MENU;
        ms.itemID = i.id;
        ms.itemData = d.itemData;
        DefSubclassProc(owner, WM_MEASUREITEM, 0, (LPARAM)&ms);
        if (ms.itemWidth && ms.itemWidth < 200 && ms.itemHeight && ms.itemHeight < 200) {
            w = (int)ms.itemWidth;
            h = (int)ms.itemHeight;
        }
    } else {
        BITMAP b{};
        if (!GetObjectW(i.image, sizeof b, &b) || b.bmWidth <= 0)
            return;
        w = b.bmWidth;
        h = abs(b.bmHeight);
    }
    Layer t(w, h);
    if (!t.px)
        return;
    if (i.image == HBMMENU_CALLBACK) {
        DRAWITEMSTRUCT ds = d;
        ds.hDC = t.dc;
        ds.rcItem = {0, 0, w, h};
        ds.itemState = d.itemState & ~(UINT)ODS_SELECTED;
        DefSubclassProc(owner, WM_DRAWITEM, 0, (LPARAM)&ds);
    } else {
        HDC s = CreateCompatibleDC(nullptr);
        HGDIOBJ o = SelectObject(s, i.image);
        if (!o) {  // o bitmap está selecionado em outro DC: usa uma cópia
            HBITMAP copy = (HBITMAP)CopyImage(i.image, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);
            o = SelectObject(s, copy);
            BitBlt(t.dc, 0, 0, w, h, s, 0, 0, SRCCOPY);
            SelectObject(s, o);
            DeleteObject(copy);
        } else {
            BitBlt(t.dc, 0, 0, w, h, s, 0, 0, SRCCOPY);
            SelectObject(s, o);
        }
        DeleteDC(s);
    }
    GdiFlush();
    bool hasAlpha = false;
    for (int k = 0; k < w * h && !hasAlpha; k++)
        hasAlpha = t.px[k] >> 24;
    if (!hasAlpha) {  // sem canal alfa: a cor do canto é o fundo
        UINT32 key = t.px[0];
        for (int k = 0; k < w * h; k++)
            t.px[k] = t.px[k] == key ? 0 : t.px[k] | 0xFF000000;
    }
    int dw = w, dh = h;
    if (w > box * 5 / 4 || h > box * 5 / 4) {
        dw = w >= h ? box : box * w / h;
        dh = h >= w ? box : box * h / w;
    }
    SetStretchBltMode(l.dc, HALFTONE);
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)(alpha * 255), AC_SRC_ALPHA};
    GdiAlphaBlend(l.dc, x + (box - dw) / 2, cy - dh / 2, dw, dh, t.dc, 0, 0, w, h, bf);
    GdiFlush();
}

static bool Draw(HWND owner, const DRAWITEMSTRUCT& d) {
    auto* p = FindPopup((HMENU)d.hwndItem);
    if (!p || p->native)
        return false;
    // Itens podem repetir o identificador: desempata pela posição.
    int at = -1, best = INT_MAX, top = 0, n = (int)p->items.size();
    auto u = [&](int v) { return MulDiv(v, p->dpi, 96); };
    for (int k = 0; k < n; k++) {
        auto& i = p->items[(size_t)k];
        if (i.first)
            top = 0;
        if (i.id == d.itemID && abs(d.rcItem.top - top) < best) {
            best = abs(d.rcItem.top - top);
            at = k;
        }
        top += i.height + (i.first ? u(5) : 0);
    }
    if (at < 0)
        return false;
    StyleWindow(*p, d.hDC);
    auto& i = p->items[(size_t)at];
    int w = d.rcItem.right - d.rcItem.left, h = d.rcItem.bottom - d.rcItem.top;
    float s = p->dpi / 96.f;
    Layer l(w, h);
    int y0 = i.first ? u(5) : 0, y1 = h - (i.last ? u(5) : 0), cy = (y0 + y1) / 2;
    if (i.type & MFT_SEPARATOR) {
        int t = std::max(1, (int)s);
        for (int y = cy - t / 2; y < cy - t / 2 + t; y++)
            for (int x = u(14); x < w - u(14); x++)
                l.Over(x, y, p->dark ? 0xFFFFFF : 0x000000, p->dark ? .15f : .12f);
    } else {
        bool off = d.itemState & (ODS_GRAYED | ODS_DISABLED), sel = d.itemState & ODS_SELECTED && !off;
        if (sel)
            l.Round((float)u(5), (float)y0, (float)(w - u(5)), (float)y1, 6 * s, AccentColor(), 1);
        UINT32 ink = sel ? 0xFFFFFF : p->dark ? 0xF2F3F5 : 0x1A1C20;
        float a = off ? .34f : 1;
        auto& f = Fonts(p->dpi);
        int x = u(14);
        if (p->checks) {
            if (i.checked && i.radio)
                l.Round(x + 3 * s, cy - 3 * s, x + 9 * s, cy + 3 * s, 3 * s, ink, a);
            else if (i.checked)
                l.Text(f.small, L"\uE73E", 1, {x - u(2), y0, x + u(14), y1}, DT_CENTER, ink, a);
            x += u(18);
        }
        if (p->images) {
            if (i.image && !(i.checked && i.image != HBMMENU_CALLBACK && !i.glyph && p->checks && i.text.empty()))
                DrawImage(l, owner, d, i, x, cy, u(16), a);
            else if (i.glyph)
                l.Text(f.icon, i.glyph, 1, {x - u(2), y0, x + u(18), y1}, DT_CENTER, ink, a * (sel ? 1 : .86f));
            x += u(25);
        }
        RECT t{x, y0, w - u(12), y1 - u(1)};
        l.Text(f.text, i.text.c_str(), (int)i.text.size(), t, DT_LEFT, ink, a);
        if (i.accel >= 0 && !(d.itemState & ODS_NOACCEL)) {
            int a0 = MenuTextWidth(f.text, i.text.substr(0, (size_t)i.accel)), a1 = MenuTextWidth(f.text, i.text.substr(0, (size_t)i.accel + 1));
            for (int q = x + a0; q < x + a1; q++)
                l.Over(q, cy + u(8), ink, a);
        }
        if (!i.keys.empty())
            l.Text(f.text, i.keys.c_str(), (int)i.keys.size(), {x, y0, w - u(16), y1 - u(1)}, DT_RIGHT, ink, a * (sel ? .9f : .5f));
        else if (i.sub)
            l.Text(f.small, L"\uE76C", 1, {w - u(28), y0, w - u(12), y1}, DT_CENTER, ink, a * (sel ? 1 : .7f));
    }
    BitBlt(d.hDC, d.rcItem.left, d.rcItem.top, w, h, l.dc, 0, 0, SRCCOPY);
    // Impede que o Windows desenhe a própria seta de submenu por cima.
    ExcludeClipRect(d.hDC, d.rcItem.left, d.rcItem.top, d.rcItem.right, d.rcItem.bottom);
    return true;
}

// Itens owner-draw perdem o atalho pela letra sublinhada: refaz a busca aqui.
static LRESULT MenuChar(HMENU menu, WCHAR ch) {
    auto* p = FindPopup(menu);
    if (!p || p->native || !ch)
        return 0;
    auto up = [](WCHAR c) { return (WCHAR)(ULONG_PTR)CharUpperW((PWSTR)(ULONG_PTR)c); };
    int n = (int)p->items.size(), cur = -1;
    for (int k = 0; k < n; k++)
        if (GetMenuState(menu, (UINT)k, MF_BYPOSITION) & MF_HILITE)
            cur = k;
    for (int pass = 0; pass < 2; pass++) {
        std::vector<int> hit;
        for (int k = 0; k < n; k++) {
            auto& i = p->items[(size_t)k];
            if (i.text.empty() || (pass && i.accel >= 0))
                continue;
            size_t c = pass ? 0 : i.accel < 0 ? std::wstring::npos : (size_t)i.accel;
            if (c < i.text.size() && up(i.text[c]) == up(ch))
                hit.push_back(k);
        }
        if (hit.empty())
            continue;
        int to = hit[0];
        for (int k : hit)
            if (k > cur) {
                to = k;
                break;
            }
        return MAKELRESULT(to, hit.size() == 1 ? MNC_EXECUTE : MNC_SELECT);
    }
    return 0;
}

// Chamada de dentro de um subclasse da janela dona do menu.
static bool MenuMessage(HWND h, UINT m, WPARAM w, LPARAM l, LRESULT* r) {
    switch (m) {
        case WM_INITMENUPOPUP:
            if (!g_set.menus || g_unloading || GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_LAYOUTRTL)
                return false;
            *r = DefSubclassProc(h, m, w, l);
            OpenMenu(h, (HMENU)w);
            return true;
        case WM_UNINITMENUPOPUP:
            CloseMenu((HMENU)w);
            return false;
        case WM_MEASUREITEM:
            *r = TRUE;
            return ((MEASUREITEMSTRUCT*)l)->CtlType == ODT_MENU && Measure(*(MEASUREITEMSTRUCT*)l);
        case WM_DRAWITEM:
            *r = TRUE;
            return ((DRAWITEMSTRUCT*)l)->CtlType == ODT_MENU && Draw(h, *(DRAWITEMSTRUCT*)l);
        case WM_MENUCHAR:
            *r = MenuChar((HMENU)l, LOWORD(w));
            return *r != 0;
        case WM_ENTERIDLE:
            // Alguns menus ganham itens depois de abertos.
            if (w == MSGF_MENU)
                if (auto* p = LastPopup(); p && !p->native && GetMenuItemCount(p->menu) != (int)p->items.size())
                    Convert(*p);
            return false;
    }
    return false;
}

static LRESULT CALLBACK OwnerProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR) {
    InCall in;
    LRESULT r;
    return MenuMessage(h, m, w, l, &r) ? r : DefSubclassProc(h, m, w, l);
}

static bool HasFrame(HWND h) {
    std::lock_guard g(g_lock);
    for (auto* f : g_frames)
        if (f->hwnd == h)
            return true;
    return false;
}

// As janelas comuns já têm um subclasse. As demais, como as de ícones da bandeja,
// ganham um só enquanto o menu está aberto.
// GetWindowSubclass não existe na versão dos controles usada por programas antigos.
constexpr WCHAR kOwnerProp[] = L"MacUI.MenuOwner";

struct OwnerScope {
    HWND h = nullptr;
    OwnerScope(HWND owner, UINT flags) {
        if (g_set.menus && !g_unloading && owner && !(flags & TPM_NONOTIFY) && GetWindowThreadProcessId(owner, nullptr) == GetCurrentThreadId() && !HasFrame(owner) &&
            !GetPropW(owner, kOwnerProp) && SetWindowSubclass(owner, OwnerProc, 1, 0)) {
            h = owner;
            SetPropW(h, kOwnerProp, (HANDLE)1);
        }
    }
    ~OwnerScope() {
        if (h) {
            RemoveWindowSubclass(h, OwnerProc, 1);
            RemovePropW(h, kOwnerProp);
        }
    }
};

using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
TrackPopupMenuEx_t TrackPopupMenuEx_Original;
BOOL WINAPI TrackPopupMenuEx_Hook(HMENU menu, UINT flags, int x, int y, HWND owner, LPTPMPARAMS p) {
    InCall in;
    OwnerScope s(owner, flags);
    return TrackPopupMenuEx_Original(menu, flags, x, y, owner, p);
}

using TrackPopupMenu_t = decltype(&TrackPopupMenu);
TrackPopupMenu_t TrackPopupMenu_Original;
BOOL WINAPI TrackPopupMenu_Hook(HMENU menu, UINT flags, int x, int y, int reserved, HWND owner, const RECT* rc) {
    InCall in;
    OwnerScope s(owner, flags);
    return TrackPopupMenu_Original(menu, flags, x, y, reserved, owner, rc);
}

////////////////////////////////////////////////////////////////////////////////
// Barras de menus clássicas, na cor da barra de título

struct UahMenu {
    HMENU menu;
    HDC dc;
    DWORD flags;
};
struct UahDrawItem {
    DRAWITEMSTRUCT dis;
    UahMenu um;
    int position;
};

static bool MenuBarMessage(Frame& f, UINT m, WPARAM w, LPARAM l, LRESULT* r) {
    if (!f.styled || f.custom || m < 0x91 || m > 0x92 || !l)
        return false;
    HWND h = f.hwnd;
    int dpi = Dpi(h);
    COLORREF bar = BarColor(h, true);
    bool dark = GetRValue(bar) + GetGValue(bar) + GetBValue(bar) < 384;
    if (m == 0x91) {  // WM_UAHDRAWMENU
        auto* u = (UahMenu*)l;
        MENUBARINFO mi{sizeof mi};
        RECT win;
        if (!GetMenuBarInfo(h, OBJID_MENU, 0, &mi) || !GetWindowRect(h, &win))
            return false;
        RECT rc = mi.rcBar;
        OffsetRect(&rc, -win.left, -win.top);
        rc.bottom += 1;
        HBRUSH b = CreateSolidBrush(bar);
        FillRect(u->dc, &rc, b);
        DeleteObject(b);
        *r = TRUE;
        return true;
    }
    auto* u = (UahDrawItem*)l;  // WM_UAHDRAWMENUITEM
    WCHAR text[256]{};
    MENUITEMINFOW mi{sizeof mi};
    mi.fMask = MIIM_STRING | MIIM_FTYPE | MIIM_BITMAP;
    mi.dwTypeData = text;
    mi.cch = 256;
    if (!GetMenuItemInfoW(u->um.menu, (UINT)u->position, TRUE, &mi) || !text[0] || mi.hbmpItem || mi.fType & MFT_OWNERDRAW)
        return false;
    UINT st = u->dis.itemState;
    RECT rc = u->dis.rcItem;
    int cw = rc.right - rc.left, ch = rc.bottom - rc.top;
    Layer t(cw, ch);
    if (!t.px)
        return false;
    UINT32 back = 0xFF000000 | GetRValue(bar) << 16 | GetGValue(bar) << 8 | GetBValue(bar);
    std::fill_n(t.px, t.w * t.h, back);
    float s = dpi / 96.f;
    if (st & (ODS_SELECTED | ODS_HOTLIGHT))
        t.Round(1 * s, 1 * s, cw - 1 * s, ch - 1 * s, 5 * s, dark ? 0xFFFFFF : 0x000000, st & ODS_SELECTED ? .14f : .08f);
    std::wstring clean;
    int accel = -1;
    for (PCWSTR p = text; *p; p++) {
        if (*p == L'&' && *++p != L'&')
            accel = (int)clean.size();
        if (!*p)
            break;
        clean += *p;
    }
    UINT32 ink = dark ? 0xEDEEF1 : 0x1A1C20;
    float a = st & (ODS_GRAYED | ODS_DISABLED) ? .36f : st & ODS_INACTIVE ? .55f : 1;
    auto& f2 = Fonts(dpi);
    t.Text(f2.text, clean.c_str(), (int)clean.size(), {0, 0, cw, ch}, DT_CENTER, ink, a);
    if (accel >= 0 && !(st & ODS_NOACCEL)) {
        int full = MenuTextWidth(f2.text, clean), x = (cw - full) / 2;
        int a0 = MenuTextWidth(f2.text, clean.substr(0, (size_t)accel)), a1 = MenuTextWidth(f2.text, clean.substr(0, (size_t)accel + 1));
        for (int q = x + a0; q < x + a1; q++)
            t.Over(q, ch / 2 + MulDiv(8, dpi, 96), ink, a);
    }
    BitBlt(u->um.dc, rc.left, rc.top, cw, ch, t.dc, 0, 0, SRCCOPY);
    *r = TRUE;
    return true;
}

// O Windows deixa uma linha clara entre a barra de menus e o conteúdo.
static void CoverMenuLine(Frame& f) {
    if (!f.styled || f.custom || !GetMenu(f.hwnd))
        return;
    MENUBARINFO mi{sizeof mi};
    RECT win;
    if (!GetMenuBarInfo(f.hwnd, OBJID_MENU, 0, &mi) || !GetWindowRect(f.hwnd, &win) || IsRectEmpty(&mi.rcBar))
        return;
    RECT rc{mi.rcBar.left - win.left, mi.rcBar.bottom - win.top, mi.rcBar.right - win.left, mi.rcBar.bottom - win.top + 1};
    HDC dc = GetWindowDC(f.hwnd);
    HBRUSH b = CreateSolidBrush(BarColor(f.hwnd, true));
    FillRect(dc, &rc, b);
    DeleteObject(b);
    ReleaseDC(f.hwnd, dc);
}

////////////////////////////////////////////////////////////////////////////////
// Explorador de Arquivos no estilo Finder
//
// As abas, a barra de endereço e a barra de comandos do Explorador ficam em uma única
// janela filha, que é ocultada. No lugar dela entra uma barra própria, e o conteúdo
// da pasta sobe para ocupar o espaço que sobrou.

constexpr float kBarH = 52, kTabsH = 34, kStatusH = 26;
constexpr WCHAR kFinderClass[] = L"MacUI.Finder";

std::recursive_mutex g_drawLock;  // cada janela do Explorador tem a própria thread

enum FinderAction { FA_CLOSE = 1, FA_MIN, FA_ZOOM, FA_BACK, FA_FORWARD, FA_TITLE, FA_ICONS, FA_LIST, FA_COLUMNS, FA_GALLERY, FA_SORT, FA_NEWFOLDER, FA_SHARE, FA_MORE, FA_SEARCH, FA_CLEAR, FA_NEWTAB, FA_ENTER, FA_TAB = 100, FA_TABCLOSE = 200 };

struct Finder {
    HWND top{}, bar{}, tab{}, tip{};
    std::vector<HWND> tabs;
    std::map<HWND, HWND> panes;  // painel de navegação de cada aba
    std::vector<std::pair<Rect, int>> regs;
    std::wstring title, info, path, home, query;  // home: pasta em que a busca começou
    int hot = 0, down = 0, view = 0, side = 0;
    bool back = false, forward = false, active = true, selection = false, results = false, gone = false;
    int field = 0;  // 0 nenhum, 1 caminho, 2 busca
    TextField text;
    HHOOK hook{};
    POINT press{};
};

constexpr UINT_PTR kRedrawTimer = 3;

struct FinderLook {
    bool dark;
    UINT32 side, content;
    D2D1_COLOR_F ink, dim, faint, hover, fill, line;
};

static FinderLook Look() {
    if (g_hc.on) {  // o fundo e o texto do tema; os realces viram contornos (Canvas::Plate)
        const UINT32 back = g_hc.window;
        const auto ink = C(g_hc.text), none = C(back, 0);
        return {Luminance(back) < .18f, back, back, ink, ink, C(g_hc.gray), none, none, ink};
    }
    if (AppsDark())
        return {true, 0x232428, 0x191919, C(0xFFFFFF, .92f), C(0xFFFFFF, .52f), C(0xFFFFFF, .24f), C(0xFFFFFF, .09f), C(0xFFFFFF, .10f), C(0xFFFFFF, .09f)};
    return {false, 0xEFF0F4, 0xFFFFFF, C(0x16181D, .94f), C(0x16181D, .54f), C(0x16181D, .26f), C(0x16181D, .07f), C(0x16181D, .065f), C(0x000000, .09f)};
}

static float FinderScale(const Finder& f) { return Dpi(f.top) / 96.f; }
static float FinderHeight(const Finder& f) { return kBarH + (f.tabs.size() > 1 ? kTabsH : 0); }

// Desenha em uma camada opaca e copia para a janela.
static void Present(HDC dc, int w, int h, float scale, const std::function<void(Canvas&)>& f) {
    if (w <= 0 || h <= 0)
        return;
    std::lock_guard l(g_drawLock);
    try {
        if (!G) {
            auto g = std::make_unique<Gfx>();
            g->Init(StrSetting(L"font"), false);
            G = std::move(g);
        }
        Layer t(w, h);
        if (!t.px)
            return;
        G->DrawOn(t.dc, w, h, scale, f);
        GdiFlush();
        for (int i = 0; i < w * h; i++)  // a moldura do Explorador é translúcida
            t.px[i] |= 0xFF000000;
        BitBlt(dc, 0, 0, w, h, t.dc, 0, 0, SRCCOPY);
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Explorador: %08X", (int)e.code());
    }
}

static HWND FindDeep(HWND root, PCWSTR cls) {
    if (HWND h = FindWindowExW(root, nullptr, cls, nullptr))
        return h;
    for (HWND h = nullptr; (h = FindWindowExW(root, h, nullptr, nullptr));) {
        if (HWND r = FindDeep(h, cls))
            return r;
    }
    return nullptr;
}

// Painel de navegação de uma aba. A procura percorre todas as janelas dela, então a
// resposta fica guardada enquanto valer.
static HWND NavPane(Finder& f, HWND tab) {
    if (!tab)
        return nullptr;
    HWND& ns = f.panes[tab];
    if (!ns || !IsChild(tab, ns))
        ns = FindDeep(tab, L"NamespaceTreeControl");
    return ns;
}

////////////////////////////////////////////////////////////////////////////////
// Navegação

static com_ptr<IShellBrowser> Browser(const Finder& f) {
    com_ptr<IShellBrowser> b;
    if (f.tab && IsWindow(f.tab))
        b.copy_from((IShellBrowser*)SendMessageW(f.tab, WM_USER + 7, 0, 0));  // CWM_GETISHELLBROWSER
    return b;
}

static com_ptr<IShellView> View(const Finder& f) {
    com_ptr<IShellView> v;
    if (auto b = Browser(f))
        b->QueryActiveShellView(v.put());
    return v;
}

static void FinderClick(Finder& f, int id);
static void LayoutFinder(Finder& f);

static bool Browse(const Finder& f, const std::wstring& where) {
    PIDLIST_ABSOLUTE id = nullptr;
    auto b = Browser(f);
    if (!b || where.empty() || FAILED(SHParseDisplayName(where.c_str(), nullptr, &id, 0, nullptr)) || !id)
        return false;
    HRESULT hr = b->BrowseObject(id, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
    CoTaskMemFree(id);
    return SUCCEEDED(hr);
}

// Abre uma pasta de busca do Windows. Aceita os mesmos filtros do Explorador, como
// "tipo:imagem" ou "tamanho:>1MB".
static HRESULT Search(const Finder& f, const std::wstring& query, const std::wstring& where) {
    com_ptr<ISearchFolderItemFactory> folder;
    PIDLIST_ABSOLUTE id = nullptr;
    auto b = Browser(f);
    HRESULT hr = b ? Ui::SearchFolder(query, where, folder) : E_FAIL;
    if (SUCCEEDED(hr)) {
        folder->SetDisplayName(Tr(L"Resultados da Busca", L"Search Results"));
        hr = folder->GetIDList(&id);
    }
    if (SUCCEEDED(hr))
        hr = b->BrowseObject(id, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
    CoTaskMemFree(id);
    return hr;
}

static void InvokeVerb(const Finder& f, const char* verb, UINT scope) {
    com_ptr<IContextMenu> m;
    auto v = View(f);
    if (!v || FAILED(v->GetItemObject(scope, __uuidof(IContextMenu), m.put_void())))
        return;
    HMENU h = CreatePopupMenu();
    m->QueryContextMenu(h, 0, 1, 0x7FFF, CMF_NORMAL);
    CMINVOKECOMMANDINFO ci{sizeof ci};
    ci.hwnd = f.top;
    ci.lpVerb = verb;
    ci.nShow = SW_SHOWNORMAL;
    m->InvokeCommand(&ci);
    DestroyMenu(h);
}

static void FocusView(const Finder& f) {
    if (auto v = View(f)) {
        HWND h = nullptr;
        if (SUCCEEDED(v->GetWindow(&h)) && h)
            SetFocus(h);
    }
}

static void Chord(const Finder& f, std::initializer_list<WORD> keys) {
    FocusView(f);
    Ui::SendChord(keys);
}

static void PaintFinder(Finder& f) {
    if (f.bar)
        InvalidateRect(f.bar, nullptr, FALSE);
}

static void ReadFinder(Finder& f) {
    std::wstring title, info, path;
    int view = f.view;
    bool back = false, forward = false, selection = false;
    auto v = View(f);
    if (auto fv = v ? v.try_as<IFolderView2>() : nullptr) {
        com_ptr<IShellItem> it;
        PWSTR s = nullptr;
        if (SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(it.put())))) {
            if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &s)))
                title = s;
            CoTaskMemFree(s);
            s = nullptr;
            if (SUCCEEDED(it->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &s)))
                path = s;
            CoTaskMemFree(s);
        }
        int n = 0, sel = 0, size = 0;
        FOLDERVIEWMODE mode = FVM_AUTO;
        fv->ItemCount(SVGIO_ALLVIEW, &n);
        fv->ItemCount(SVGIO_SELECTION, &sel);
        fv->GetViewModeAndIconSize(&mode, &size);
        selection = sel > 0;
        info = sel ? std::to_wstring(sel) + Tr(L" de ", L" of ") + std::to_wstring(n) + (n == 1 ? Tr(L" selecionado", L" selected") : Tr(L" selecionados", L" selected")) : n == 0 ? Tr(L"Nenhum item", L"No items") : std::to_wstring(n) + (n == 1 ? Tr(L" item", L" item") : Tr(L" itens", L" items"));
        view = mode == FVM_DETAILS ? FA_LIST : mode == FVM_LIST || mode == FVM_SMALLICON ? FA_COLUMNS : mode == FVM_ICON && size > 160 ? FA_GALLERY : mode == FVM_ICON || mode == FVM_TILE ? FA_ICONS : 0;
    }
    if (title.empty()) {
        WCHAR t[260]{};
        InternalGetWindowText(f.top, t, 260);
        title = t;
        if (size_t p = title.rfind(L" - "); p != title.npos)
            title.resize(p);
    }
    if (path.find(L"search-ms:") != path.npos) {
        f.results = true;
    } else if (f.results) {
        f.results = false;
        f.home.clear();
    }
    if (f.results)
        title = Tr(L"Resultados da Busca", L"Search Results");
    if (auto b = Browser(f)) {
        static const GUID sid = {0x7EBFDD80, 0xAD18, 0x11D3, {0xA4, 0xC5, 0x00, 0xC0, 0x4F, 0x72, 0xD6, 0xB8}};
        com_ptr<ITravelLogStg> log;
        auto sp = b.try_as<IServiceProvider>();
        DWORD n = 0, p = 0;
        if (sp && SUCCEEDED(sp->QueryService(sid, __uuidof(ITravelLogStg), log.put_void()))) {
            log->GetCount(0x10 /*TLEF_RELATIVE_BACK*/, &p);
            log->GetCount(0x20 /*TLEF_RELATIVE_FORE*/, &n);
        }
        back = p > 0;
        forward = n > 0;
    }
    int side = 0;
    if (HWND tree = NavPane(f, f.tab); tree && IsWindowVisible(tree)) {
        RECT r;
        GetWindowRect(GetParent(tree), &r);
        MapWindowPoints(nullptr, f.top, (POINT*)&r, 2);
        side = r.right;
    }
    if (title == f.title && info == f.info && path == f.path && view == f.view && back == f.back && forward == f.forward && side == f.side && selection == f.selection)
        return;
    f.title = title;
    f.info = info;
    f.path = path;
    f.view = view;
    f.back = back;
    f.forward = forward;
    f.side = side;
    f.selection = selection;
    PaintFinder(f);
}

////////////////////////////////////////////////////////////////////////////////
// Barra

static void DrawFinder(Finder& f, Canvas& c, float W, float H) {
    auto k = Look();
    f.regs.clear();
    auto add = [&](Rect r, int id) { f.regs.push_back({r, id}); };
    auto hot = [&](int id) { return f.hot == id; };
    float side = std::min(f.side / FinderScale(f), W);
    c.dc->Clear(C(k.content));
    c.dc->FillRectangle({0, 0, side, H}, c.Brush(C(k.side)).get());

    int light = f.hot >= FA_CLOSE && f.hot <= FA_ZOOM ? f.hot - 1 : -1;
    const bool atRight = !g_set.left;
    const float lights = atRight ? W - 61 : 21;
    DrawTrafficLights(c, lights, 26, f.active, light, f.down && f.down == f.hot ? f.down - 1 : -1, k.dark, true, IsZoomed(f.top), atRight);
    for (int i = 0; i < 3; i++) {
        const float x0 = lights - 10 + LightSlot(i, atRight) * 20.f;
        add({x0, 15, x0 + 20, 37}, FA_CLOSE + i);
    }

    auto ink = f.active ? k.ink : k.dim;
    float x = std::max(side, atRight ? 0.f : 78.f) + 12;
    // Voltar e avançar
    c.Plate({x, 11, x + 66, 41}, 15, k.fill);
    for (int i = 0; i < 2; i++) {
        bool on = i ? f.forward : f.back;
        Rect r{x + i * 33.f, 11, x + 33 + i * 33.f, 41};
        if (on && hot(FA_BACK + i))
            c.Plate({r.left + 2, r.top + 2, r.right - 2, r.bottom - 2}, 13, k.hover, true);
        c.Icon(i ? L"\uE76C" : L"\uE76B", r, 13, on ? ink : k.faint);
        if (on)
            add(r, FA_BACK + i);
    }
    c.dc->FillRectangle({x + 33, 18, x + 34, 34}, c.Brush(k.line).get());
    x += 80;

    // Da direita para a esquerda: busca, mais, compartilhar, nova pasta, ordem, modos
    float right = atRight ? W - 80 : W - 12, room = right + 12 - x;
    bool wide = room > 640, editing = f.field == 1;  // o caminho em edição ocupa o lugar dos botões
    float sw = wide ? 190 : 34;
    if (f.field == 2)
        sw = std::max(sw, 190.f);
    Rect sr{right - sw, 11, right, 41};
    c.Plate(sr, 15, hot(FA_SEARCH) && sw < 40 ? k.hover : k.fill, hot(FA_SEARCH) && sw < 40);
    bool typing = f.field == 2, results = !f.home.empty();
    if (typing)
        c.Stroke({sr.left + 1, sr.top + 1, sr.right - 1, sr.bottom - 1}, 14, C(AccentColor(), .8f), 2);
    c.Icon(L"\uE721", {sr.left + 2, sr.top, sr.left + 32, sr.bottom}, 13, sw < 40 ? ink : k.dim);
    add(sr, FA_SEARCH);
    if (sw > 40) {
        Rect tr{sr.left + 32, sr.top, sr.right - (typing || results ? 28 : 10), sr.bottom - 1};
        if (typing)
            c.Clip(tr, 0, [&] { f.text.Draw(c, tr, 13, Tr(L"Buscar", L"Search"), true, k.ink, k.dim); });
        else if (results)
            c.Text(f.query, tr, 13, ink);
        else
            c.Text(Tr(L"Buscar", L"Search"), tr, 13, k.dim);
        if (results || (typing && !f.text.s.empty())) {
            c.Dot(sr.right - 16, 26, 7.5f, k.dim);
            c.Icon(L"\uE711", {sr.right - 24, 18, sr.right - 8, 34}, 7.5f, C(k.content));
            add({sr.right - 28, 11, sr.right, 41}, FA_CLEAR);
        }
    }
    right = sr.left - 10;
    const struct {
        int id;
        PCWSTR glyph;
        float need;
        bool on;
    } tools[] = {{FA_MORE, L"\uE712", 0, true}, {FA_SHARE, L"\uE72D", 560, f.selection}, {FA_NEWFOLDER, L"\uE8F4", 500, true}, {FA_SORT, L"\uE8CB", 440, true}};
    for (auto& t : tools) {
        if (editing || room < t.need)
            continue;
        Rect r{right - 34, 11, right, 41};
        if (t.on && hot(t.id))
            c.Plate(r, 15, k.hover, true);
        c.Icon(t.glyph, r, 16, t.on ? ink : k.faint);
        if (t.on)
            add(r, t.id);
        right -= 37;
    }
    if (room > 380 && !editing) {
        const PCWSTR g[] = {L"\uE8A9", L"\uE8FD", nullptr, L"\uE8B9"};
        right -= 6;
        Rect box{right - 136, 11, right, 41};
        c.Plate(box, 15, k.fill);
        for (int i = 0; i < 4; i++) {
            Rect r{box.left + i * 34, 11, box.left + (i + 1) * 34, 41};
            const bool chosen = f.view == FA_ICONS + i;
            const auto mark = chosen && g_hc.on ? OnAccent() : ink;
            if (chosen)
                c.Fill({r.left + 2, r.top + 2, r.right - 2, r.bottom - 2}, 13, g_hc.on ? C(AccentColor()) : k.dark ? C(0xFFFFFF, .16f) : C(0xFFFFFF));
            else if (hot(FA_ICONS + i))
                c.Plate({r.left + 2, r.top + 2, r.right - 2, r.bottom - 2}, 13, k.hover, true);
            if (g[i]) {
                c.Icon(g[i], r, 15, mark);
            } else {
                float x0 = r.left + 9.5f, y0 = 19.5f;
                c.Stroke({x0, y0, x0 + 15, y0 + 13}, 2.5f, mark, 1.15f);
                for (float d : {5.f, 10.f})
                    c.Line(x0 + d, y0, x0 + d, y0 + 13, mark, 1.15f);
            }
            add(r, FA_ICONS + i);
        }
        right = box.left - 14;
    }

    // Título ou edição do caminho
    if (editing) {
        Rect r{x - 6, 11, right, 41};
        c.Plate(r, 9, k.fill);
        c.Stroke({r.left + 1, r.top + 1, r.right - 1, r.bottom - 1}, 8, C(AccentColor(), .8f), 2);
        Rect tr{r.left + 11, r.top, r.right - 10, r.bottom - 1};
        c.Clip(tr, 0, [&] { f.text.Draw(c, tr, 13, Tr(L"Ir para a pasta…", L"Go to folder…"), true, k.ink, k.dim); });
    } else if (right - x > 40) {
        float tw = std::min(TextWidth(f.title, 15, 700), right - x);
        if (hot(FA_TITLE))
            c.Plate({x - 8, 7, x + std::max(tw, 60.f) + 10, 45}, 9, k.hover, true);
        c.Text(f.title, {x, 9, right, 29}, 15, ink, 700);
        c.Text(f.info, {x, 27, right, 43}, 11, k.dim);
        add({x - 8, 7, x + std::max(tw, 60.f) + 10, 45}, FA_TITLE);
    }

    if (f.tabs.size() < 2)
        return;
    // Abas
    c.dc->FillRectangle({0, kBarH, W, H}, c.Brush(C(k.side)).get());
    float n = (float)f.tabs.size(), w = (W - 16 - 34) / n;
    for (size_t i = 0; i < f.tabs.size(); i++) {
        Rect r{8 + i * w + 2, kBarH + 3, 8 + (i + 1) * w - 2, H - 5};
        bool cur = f.tabs[i] == f.tab, over = hot(FA_TAB + (int)i) || hot(FA_TABCLOSE + (int)i);
        c.Plate(r, 13, cur ? (k.dark ? C(0xFFFFFF, .15f) : C(0xFFFFFF)) : over ? k.hover : k.fill, cur || over);
        WCHAR t[260]{};
        InternalGetWindowText(f.tabs[i], t, 260);
        c.Center(t, {r.left + 26, r.top, r.right - 26, r.bottom - 1}, 12, cur ? k.ink : k.dim, cur ? 600 : 400);
        add(r, FA_TAB + (int)i);
        if (over) {
            Rect x2{r.left + 4, r.top + 3, r.left + 24, r.bottom - 3};
            if (hot(FA_TABCLOSE + (int)i))
                c.Plate(x2, 10, k.hover, true);
            c.Icon(L"\uE711", x2, 8, k.ink);
            add(x2, FA_TABCLOSE + (int)i);
        }
    }
    Rect plus{W - 38, kBarH + 3, W - 10, H - 5};
    if (hot(FA_NEWTAB))
        c.Plate(plus, 13, k.hover, true);
    c.Icon(L"\uE710", plus, 12, k.ink);
    add(plus, FA_NEWTAB);
}

static void SetField(Finder& f, int which) {
    f.field = which;
    f.text = {};
    if (which) {
        if (which == 1) {
            f.text.Set(f.path);
            f.text.anchor = 0;
        } else if (!f.home.empty()) {
            f.text.Set(f.query);
            f.text.anchor = 0;
        }
        SetFocus(f.bar);
        SetTimer(f.bar, 2, 530, nullptr);
    } else {
        KillTimer(f.bar, 2);
        if (GetFocus() == f.bar)
            FocusView(f);
    }
    PaintFinder(f);
}

static void ClearSearch(Finder& f) {
    std::wstring h = f.home;
    f.home.clear();
    SetField(f, 0);
    if (!h.empty())
        Browse(f, h);
}

static void RunSearch(Finder& f) {
    std::wstring q = f.text.s, where = f.home.empty() ? f.path : f.home;
    if (q.empty()) {
        ClearSearch(f);
        return;
    }
    if (HRESULT hr = Search(f, q, where); SUCCEEDED(hr)) {
        f.home = where;
        f.query = q;
    } else {
        Wh_Log(L"Busca: %08X", (int)hr);
        MessageBeep(MB_ICONWARNING);
    }
}

static void GoToPath(Finder& f) {
    std::wstring t = f.text.s;
    while (!t.empty() && (t.back() == L' ' || t.back() == L'"'))
        t.pop_back();
    while (!t.empty() && (t.front() == L' ' || t.front() == L'"'))
        t.erase(0, 1);
    WCHAR full[MAX_PATH * 4]{};
    ExpandEnvironmentStringsW(t.c_str(), full, MAX_PATH * 4);
    SetField(f, 0);
    DWORD at = GetFileAttributesW(full);
    bool file = at != INVALID_FILE_ATTRIBUTES && !(at & FILE_ATTRIBUTE_DIRECTORY);
    if (t.empty() || (!file && Browse(f, full)))
        return;
    if ((INT_PTR)ShellExecuteW(f.top, nullptr, full, nullptr, nullptr, SW_SHOWNORMAL) <= 32)
        MessageBeep(MB_ICONWARNING);
}

////////////////////////////////////////////////////////////////////////////////
// Comandos

static const PROPERTYKEY kColName = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 10};
static const PROPERTYKEY kColDate = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 14};
static const PROPERTYKEY kColType = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 4};
static const PROPERTYKEY kColSize = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 12};

static bool SameKey(const PROPERTYKEY& a, const PROPERTYKEY& b) { return IsEqualGUID(a.fmtid, b.fmtid) && a.pid == b.pid; }

static UINT BarMenu(const Finder& f, HMENU m, int region) {
    Rect r{};
    for (auto& i : f.regs)
        if (i.second == region)
            r = i.first;
    float s = FinderScale(f);
    POINT p{(LONG)(r.left * s), (LONG)((r.bottom + 5) * s)};
    ClientToScreen(f.bar, &p);
    UINT id = (UINT)TrackPopupMenuEx(m, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN, p.x, p.y, f.top, nullptr);
    DestroyMenu(m);
    return id;
}

static void SortMenu(Finder& f) {
    auto v = View(f);
    auto fv = v ? v.try_as<IFolderView2>() : nullptr;
    if (!fv)
        return;
    const PROPERTYKEY* keys[] = {&kColName, &kColDate, &kColType, &kColSize};
    const PCWSTR names[] = {Tr(L"Nome", L"Name"), Tr(L"Data de Modificação", L"Date Modified"), Tr(L"Tipo", L"Type"), Tr(L"Tamanho", L"Size")};
    SORTCOLUMN sc{};
    PROPERTYKEY group{};
    BOOL up = TRUE;
    fv->GetSortColumns(&sc, 1);
    fv->GetGroupBy(&group, &up);
    HMENU m = CreatePopupMenu(), g = CreatePopupMenu();
    bool grouped = false;
    for (int i = 0; i < 4; i++) {
        AppendMenuW(m, SameKey(sc.propkey, *keys[i]) ? MF_CHECKED : 0, (UINT_PTR)(1 + i), names[i]);
        bool on = SameKey(group, *keys[i]);
        grouped |= on;
        AppendMenuW(g, on ? MF_CHECKED : 0, (UINT_PTR)(21 + i), names[i]);
    }
    InsertMenuW(g, 0, MF_BYPOSITION | (grouped ? 0 : MF_CHECKED), 20, Tr(L"Nenhum", L"None"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, sc.direction == SORT_ASCENDING ? MF_CHECKED : 0, 10, Tr(L"Crescente", L"Ascending"));
    AppendMenuW(m, sc.direction == SORT_DESCENDING ? MF_CHECKED : 0, 11, Tr(L"Decrescente", L"Descending"));
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_POPUP, (UINT_PTR)g, Tr(L"Agrupar por", L"Group By"));
    UINT id = BarMenu(f, m, FA_SORT);
    if (id >= 1 && id <= 4) {
        sc.propkey = *keys[id - 1];
        sc.direction = id == 1 || id == 3 ? SORT_ASCENDING : SORT_DESCENDING;
        fv->SetSortColumns(&sc, 1);
    } else if (id == 10 || id == 11) {
        sc.direction = id == 10 ? SORT_ASCENDING : SORT_DESCENDING;
        fv->SetSortColumns(&sc, 1);
    } else if (id >= 20 && id <= 24) {
        PROPERTYKEY none{};
        fv->SetGroupBy(id == 20 ? none : *keys[id - 21], TRUE);
    }
}

static void ShowOption(Finder& f, DWORD mask) {
    SHELLSTATEW s{};
    SHGetSetSettings(&s, mask, FALSE);
    if (mask == SSF_SHOWALLOBJECTS)
        s.fShowAllObjects = !s.fShowAllObjects;
    else
        s.fShowExtensions = !s.fShowExtensions;
    SHGetSetSettings(&s, mask, TRUE);
    if (auto v = View(f))
        v->Refresh();
}

static void MoreMenu(Finder& f) {
    SHELLSTATEW s{};
    SHGetSetSettings(&s, SSF_SHOWALLOBJECTS | SSF_SHOWEXTENSIONS, FALSE);
    UINT sel = f.selection ? 0 : MF_GRAYED;
    bool paste = IsClipboardFormatAvailable(CF_HDROP) || IsClipboardFormatAvailable(RegisterClipboardFormatW(L"Shell IDList Array"));
    HMENU m = CreatePopupMenu();
    auto add = [&](UINT id, PCWSTR t, UINT fl = 0) { AppendMenuW(m, id ? fl : MF_SEPARATOR, id, t); };
    add(1, Tr(L"Nova Pasta\tCtrl+Shift+N", L"New Folder\tCtrl+Shift+N"));
    add(2, Tr(L"Nova Aba\tCtrl+T", L"New Tab\tCtrl+T"));
    add(3, Tr(L"Nova Janela\tCtrl+N", L"New Window\tCtrl+N"));
    add(0, nullptr);
    add(4, Tr(L"Recortar\tCtrl+X", L"Cut\tCtrl+X"), sel);
    add(5, Tr(L"Copiar\tCtrl+C", L"Copy\tCtrl+C"), sel);
    add(6, Tr(L"Colar\tCtrl+V", L"Paste\tCtrl+V"), paste ? 0 : MF_GRAYED);
    add(7, Tr(L"Renomear\tF2", L"Rename\tF2"), sel);
    add(8, Tr(L"Excluir\tDel", L"Delete\tDel"), sel);
    add(9, Tr(L"Compartilhar…", L"Share…"), sel);
    add(0, nullptr);
    add(10, Tr(L"Selecionar Tudo\tCtrl+A", L"Select All\tCtrl+A"));
    add(11, Tr(L"Ir para a Pasta…\tCtrl+L", L"Go to Folder…\tCtrl+L"));
    add(12, Tr(L"Mostrar Visualização\tAlt+P", L"Show Preview\tAlt+P"));
    add(0, nullptr);
    add(13, Tr(L"Mostrar Itens Ocultos", L"Show Hidden Items"), s.fShowAllObjects ? MF_CHECKED : 0);
    add(14, Tr(L"Mostrar Extensões", L"Show Extensions"), s.fShowExtensions ? MF_CHECKED : 0);
    add(0, nullptr);
    add(15, Tr(L"Propriedades\tAlt+Enter", L"Properties\tAlt+Enter"));
    add(16, Tr(L"Opções do Explorador…", L"File Explorer Options…"));
    switch (BarMenu(f, m, FA_MORE)) {
        case 1:
            FinderClick(f, FA_NEWFOLDER);
            break;
        case 2:
            FinderClick(f, FA_NEWTAB);
            break;
        case 3:
            Chord(f, {VK_CONTROL, 'N'});
            break;
        case 4:
            InvokeVerb(f, "cut", SVGIO_SELECTION);
            break;
        case 5:
            InvokeVerb(f, "copy", SVGIO_SELECTION);
            break;
        case 6:
            InvokeVerb(f, "paste", SVGIO_BACKGROUND);
            break;
        case 7:
            Chord(f, {VK_F2});
            break;
        case 8:
            InvokeVerb(f, "delete", SVGIO_SELECTION);
            break;
        case 9:
            InvokeVerb(f, "Windows.ModernShare", SVGIO_SELECTION);
            break;
        case 10:
            Chord(f, {VK_CONTROL, 'A'});
            break;
        case 11:
            SetField(f, 1);
            break;
        case 12:
            Chord(f, {VK_MENU, 'P'});
            break;
        case 13:
            ShowOption(f, SSF_SHOWALLOBJECTS);
            break;
        case 14:
            ShowOption(f, SSF_SHOWEXTENSIONS);
            break;
        case 15:
            InvokeVerb(f, "properties", f.selection ? SVGIO_SELECTION : SVGIO_BACKGROUND);
            break;
        case 16:
            ShellExecuteW(f.top, nullptr, L"rundll32.exe", L"shell32.dll,Options_RunDLL 0", nullptr, SW_SHOWNORMAL);
            break;
    }
}

// Como no Finder, o título mostra as pastas acima da atual.
static void PathMenu(Finder& f) {
    auto v = View(f);
    auto fv = v ? v.try_as<IFolderView>() : nullptr;
    com_ptr<IShellItem> it;
    if (!fv || FAILED(fv->GetFolder(IID_PPV_ARGS(it.put()))))
        return;
    std::vector<std::wstring> paths;
    HMENU m = CreatePopupMenu();
    while (it && paths.size() < 20) {
        PWSTR n = nullptr, p = nullptr;
        if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &n)) && SUCCEEDED(it->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING, &p))) {
            paths.push_back(p);
            AppendMenuW(m, 0, paths.size(), n);
        }
        CoTaskMemFree(n);
        CoTaskMemFree(p);
        com_ptr<IShellItem> up;
        if (FAILED(it->GetParent(up.put())))
            break;
        it = up;
    }
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, 0, 100, Tr(L"Copiar Caminho", L"Copy Path"));
    AppendMenuW(m, 0, 101, Tr(L"Ir para a Pasta…\tCtrl+L", L"Go to Folder…\tCtrl+L"));
    UINT id = BarMenu(f, m, FA_TITLE);
    if (id > 1 && id <= paths.size())
        Browse(f, paths[id - 1]);
    else if (id == 101)
        SetField(f, 1);
    else if (id == 100) {
        TextField t;
        t.Set(f.path);
        t.anchor = 0;
        t.Copy();
    }
}

static void SetView(Finder& f, int id) {
    auto v = View(f);
    auto fv = v ? v.try_as<IFolderView2>() : nullptr;
    if (!fv)
        return;
    const struct {
        FOLDERVIEWMODE mode;
        int size;
    } to[] = {{FVM_ICON, 96}, {FVM_DETAILS, 16}, {FVM_LIST, 16}, {FVM_ICON, 256}};
    auto& t = to[id - FA_ICONS];
    fv->SetViewModeAndIconSize(t.mode, t.size);
    ReadFinder(f);
}

// Comandos do próprio Explorador (tabela de atalhos do explorerframe.dll).
enum { CMD_CLOSETAB = 0xA021, CMD_NEWFOLDER = 0xA027, CMD_NEXTTAB = 0xA033, CMD_NEWTAB = 0xA21B, CMD_TAB1 = 0xA221 };

static void SelectTab(Finder& f, int i) {
    HWND want = f.tabs[(size_t)i];
    auto front = [&] { return FindWindowExW(f.top, nullptr, L"ShellTabWindowClass", nullptr); };
    if (i < 8)
        SendMessageW(front(), WM_COMMAND, (WPARAM)(CMD_TAB1 + i), 0);
    // A ordem pode ser outra, ou haver mais de oito abas: avança até chegar nela.
    for (size_t n = 0; n < f.tabs.size() && front() != want; n++)
        SendMessageW(front(), WM_COMMAND, CMD_NEXTTAB, 0);
    LayoutFinder(f);
}

static void FinderClick(Finder& f, int id) {
    switch (id) {
        case FA_CLOSE:
        case FA_MIN:
        case FA_ZOOM:
            Press(f.top, id - FA_CLOSE);
            break;
        case FA_BACK:
        case FA_FORWARD:
            if (auto b = Browser(f))
                b->BrowseObject(nullptr, SBSP_SAMEBROWSER | (id == FA_BACK ? SBSP_NAVIGATEBACK : SBSP_NAVIGATEFORWARD));
            break;
        case FA_TITLE:
            PathMenu(f);
            break;
        case FA_ICONS:
        case FA_LIST:
        case FA_COLUMNS:
        case FA_GALLERY:
            SetView(f, id);
            break;
        case FA_SORT:
            SortMenu(f);
            break;
        case FA_NEWFOLDER:
            FocusView(f);
            SendMessageW(f.tab, WM_COMMAND, CMD_NEWFOLDER, 0);
            break;
        case FA_SHARE:
            InvokeVerb(f, "Windows.ModernShare", SVGIO_SELECTION);
            break;
        case FA_MORE:
            MoreMenu(f);
            break;
        case FA_SEARCH:
            if (f.field != 2)
                SetField(f, 2);
            break;
        case FA_CLEAR:
            ClearSearch(f);
            break;
        case FA_ENTER:
            if (f.field)
                f.field == 2 ? RunSearch(f) : GoToPath(f);
            break;
        case FA_NEWTAB:
            SendMessageW(f.tab, WM_COMMAND, CMD_NEWTAB, 0);
            break;
        default:
            if (id >= FA_TABCLOSE && id - FA_TABCLOSE < (int)f.tabs.size())
                SendMessageW(f.tabs[(size_t)(id - FA_TABCLOSE)], WM_COMMAND, CMD_CLOSETAB, 0);
            else if (id >= FA_TAB && id - FA_TAB < (int)f.tabs.size())
                SelectTab(f, id - FA_TAB);
    }
}

static int FinderHit(const Finder& f, LPARAM l) {
    float s = FinderScale(f), x = GET_X_LPARAM(l) / s, y = GET_Y_LPARAM(l) / s;
    for (size_t i = f.regs.size(); i-- > 0;)
        if (Inside(f.regs[i].first, x, y))
            return f.regs[i].second;
    return 0;
}

static PCWSTR TipText(const Finder& f) {
    switch (f.hot) {
        case FA_BACK: return Tr(L"Voltar", L"Back");
        case FA_FORWARD: return Tr(L"Avançar", L"Forward");
        case FA_TITLE: return Tr(L"Mostrar o caminho", L"Show the path");
        case FA_ICONS: return Tr(L"Ícones", L"Icons");
        case FA_LIST: return Tr(L"Lista", L"List");
        case FA_COLUMNS: return Tr(L"Colunas", L"Columns");
        case FA_GALLERY: return Tr(L"Galeria", L"Gallery");
        case FA_SORT: return Tr(L"Ordenar e agrupar", L"Sort and group");
        case FA_NEWFOLDER: return Tr(L"Nova pasta", L"New folder");
        case FA_SHARE: return Tr(L"Compartilhar", L"Share");
        case FA_MORE: return Tr(L"Mais ações", L"More actions");
        case FA_NEWTAB: return Tr(L"Nova aba", L"New tab");
    }
    return L"";
}

static void AddTip(Finder& f) {
    f.tip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0, 0, 0, f.bar, nullptr, g_inst, nullptr);
    if (AppsDark() && !g_hc.on)
        SetWindowTheme(f.tip, L"DarkMode_Explorer", nullptr);
    TTTOOLINFOW t{sizeof t};
    t.uFlags = TTF_SUBCLASS;
    t.hwnd = f.bar;
    t.uId = 1;
    t.lpszText = LPSTR_TEXTCALLBACKW;
    SendMessageW(f.tip, TTM_ADDTOOLW, 0, (LPARAM)&t);
}

// A área da dica acompanha o botão sob o cursor.
static void MoveTip(Finder& f) {
    TTTOOLINFOW t{sizeof t};
    t.hwnd = f.bar;
    t.uId = 1;
    float s = FinderScale(f);
    if (*TipText(f))
        for (auto& r : f.regs)
            if (r.second == f.hot)
                t.rect = {(LONG)(r.first.left * s), (LONG)(r.first.top * s), (LONG)(r.first.right * s), (LONG)(r.first.bottom * s)};
    SendMessageW(f.tip, TTM_POP, 0, 0);
    SendMessageW(f.tip, TTM_NEWTOOLRECTW, 0, (LPARAM)&t);
}

static LRESULT CALLBACK FinderProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    InCall in;
    if (m == WM_NCCREATE)
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCTW*)l)->lpCreateParams);
    auto* p = (Finder*)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (!p)
        return DefWindowProcW(h, m, w, l);
    Finder& f = *p;
    switch (m) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            RECT r;
            GetClientRect(h, &r);
            float s = FinderScale(f);
            Present(dc, r.right, r.bottom, s, [&](Canvas& c) { DrawFinder(f, c, r.right / s, r.bottom / s); });
            EndPaint(h, &ps);
            return 0;
        }
        case WM_TIMER:
            if (w == 1) {
                // Em segundo plano, a pasta muda pouco e ninguém está mexendo nela.
                SetTimer(h, 1, GetForegroundWindow() == f.top ? 350 : 1500, nullptr);
                if (!IsIconic(f.top)) {
                    LayoutFinder(f);
                    ReadFinder(f);
                }
            } else if (w == kRedrawTimer) {
                KillTimer(h, w);
                LayoutFinder(f);
                RedrawWindow(f.top, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
            } else {
                f.text.blink = !f.text.blink;
                PaintFinder(f);
            }
            return 0;
        case WM_SETCURSOR: {
            POINT c;
            GetCursorPos(&c);
            ScreenToClient(h, &c);
            int hit = FinderHit(f, MAKELPARAM(c.x, c.y));
            bool edge = !hit && !IsZoomed(f.top) && c.y < MulDiv(5, Dpi(f.top), 96), beam = (hit == FA_SEARCH && f.field == 2) || (f.field == 1 && !hit && c.y < MulDiv(41, Dpi(f.top), 96) && c.x > f.side + MulDiv(90, Dpi(f.top), 96));
            SetCursor(LoadCursorW(nullptr, edge ? IDC_SIZENS : beam ? IDC_IBEAM : IDC_ARROW));
            return TRUE;
        }
        case WM_MOUSEMOVE: {
            int hit = FinderHit(f, l);
            if (hit != f.hot) {
                f.hot = hit;
                MoveTip(f);
                PaintFinder(f);
            }
            TRACKMOUSEEVENT t{sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            return 0;
        }
        case WM_MOUSELEAVE:
            f.hot = 0;
            PaintFinder(f);
            return 0;
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            f.down = FinderHit(f, l);
            if (f.down) {
                SetCapture(h);
                PaintFinder(f);
                return 0;
            }
            if (f.field)
                SetField(f, 0);
            POINT c{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            bool edge = !IsZoomed(f.top) && c.y < MulDiv(5, Dpi(f.top), 96);
            ClientToScreen(h, &c);
            if (m == WM_LBUTTONDBLCLK)
                Press(f.top, 2);
            else
                SendMessageW(f.top, WM_NCLBUTTONDOWN, edge ? HTTOP : HTCAPTION, MAKELPARAM(c.x, c.y));
            return 0;
        }
        case WM_LBUTTONUP: {
            int was = f.down;
            f.down = 0;
            if (GetCapture() == h)
                ReleaseCapture();
            PaintFinder(f);
            if (was && FinderHit(f, l) == was) {
                if (was == FA_SEARCH)
                    FinderClick(f, was);  // já pode receber o que for digitado
                else
                    PostMessageW(h, WM_APP, (WPARAM)was, 0);
            }
            return 0;
        }
        case WM_MBUTTONUP:
            if (int id = FinderHit(f, l); id >= FA_TAB)
                PostMessageW(h, WM_APP, (WPARAM)(FA_TABCLOSE + id % 100), 0);
            return 0;
        case WM_RBUTTONUP: {
            POINT c{GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ClientToScreen(h, &c);
            PostMessageW(f.top, 0x313 /*WM_POPUPSYSTEMMENU*/, 0, MAKELPARAM(c.x, c.y));
            return 0;
        }
        case WM_NOTIFY:
            if (auto* n = (NMTTDISPINFOW*)l; n->hdr.code == TTN_GETDISPINFOW)
                n->lpszText = (PWSTR)TipText(f);
            return 0;
        case WM_APP:
            FinderClick(f, (int)w);
            return 0;
        case WM_KILLFOCUS:
            if (f.field)
                SetField(f, 0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

// O laço do Explorador trata os atalhos antes das janelas: o texto digitado na barra
// e os atalhos dela são capturados aqui.
static LRESULT CALLBACK FinderKeys(int code, WPARAM w, LPARAM l) {
    InCall in;
    auto* m = (MSG*)l;
    if (code != HC_ACTION || w != PM_REMOVE || m->message < WM_KEYFIRST || m->message > WM_KEYLAST)
        return CallNextHookEx(nullptr, code, w, l);
    HWND top = GetAncestor(m->hwnd, GA_ROOT);
    HWND bar = top ? FindWindowExW(top, nullptr, kFinderClass, nullptr) : nullptr;
    auto* f = bar ? (Finder*)GetWindowLongPtrW(bar, GWLP_USERDATA) : nullptr;
    if (!f)
        return CallNextHookEx(nullptr, code, w, l);
    bool ctrl = GetKeyState(VK_CONTROL) < 0, alt = GetKeyState(VK_MENU) < 0, shift = GetKeyState(VK_SHIFT) < 0;
    WPARAM k = m->wParam;
    if (m->message == WM_KEYDOWN || m->message == WM_SYSKEYDOWN) {
        int want = (ctrl && !shift && !alt && k == 'L') || (alt && !ctrl && k == 'D') || (!ctrl && !alt && k == VK_F4) ? 1 : (ctrl && !shift && !alt && (k == 'F' || k == 'E')) || (!ctrl && !alt && k == VK_F3) ? 2 : 0;
        if (want) {
            SetField(*f, want);
            m->message = WM_NULL;
            return 0;
        }
    }
    if (m->hwnd != bar || !f->field)
        return CallNextHookEx(nullptr, code, w, l);
    if (m->message == WM_KEYDOWN && k == VK_ESCAPE) {
        f->field == 2 ? ClearSearch(*f) : SetField(*f, 0);
    } else if (m->message == WM_KEYDOWN && k == VK_RETURN) {
        PostMessageW(bar, WM_APP, FA_ENTER, 0);
    } else if (m->message == WM_KEYDOWN || m->message == WM_CHAR) {
        if (m->message == WM_KEYDOWN && !(ctrl && !alt))
            TranslateMessage(m);
        f->text.Key(m->message, k);
        PaintFinder(*f);
    }
    if (m->message != WM_SYSKEYDOWN && m->message != WM_SYSKEYUP && m->message != WM_SYSCHAR)
        m->message = WM_NULL;
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Barra lateral

struct SideIcon {
    PCWSTR names, glyph;
};
static const SideIcon kSideIcons[] = {
    {L"|início|página inicial|home|", L"\uE80F"},
    {L"|galeria|gallery|", L"\uE8B9"},
    {L"|área de trabalho|desktop|", L"\uE7F4"},
    {L"|downloads|", L"\uE896"},
    {L"|documentos|documents|", L"\uE8A5"},
    {L"|imagens|pictures|", L"\uEB9F"},
    {L"|músicas|música|music|", L"\uE8D6"},
    {L"|vídeos|videos|", L"\uE8B2"},
    {L"|lixeira|recycle bin|", L"\uE74D"},
    {L"|este computador|this pc|", L"\uE977"},
    {L"|rede|network|", L"\uE774"},
    {L"|linux|", L"\uE756"},
    {L"|acesso rápido|quick access|favoritos|", L"\uE734"},
    {L"|bibliotecas|libraries|", L"\uE8F1"},
};

static PCWSTR SideGlyph(const std::wstring& name, bool plainFolder) {
    std::wstring n = L"|" + Lower(name) + L"|";
    for (auto& i : kSideIcons)
        if (wcsstr(i.names, n.c_str()))
            return i.glyph;
    if (name.size() > 4 && name[name.size() - 4] == L'(' && name[name.size() - 2] == L':')
        return L"\uEDA2";  // unidade de disco
    if (n.find(L"onedrive") != n.npos || n.find(L"google drive") != n.npos || n.find(L"dropbox") != n.npos || n.find(L"proton drive") != n.npos || n.find(L"icloud") != n.npos)
        return L"\uE753";
    return plainFolder ? L"\uE8B7" : nullptr;
}

static void PaintTree(HWND h, HDC out, HTREEITEM hover) {
    RECT cr;
    GetClientRect(h, &cr);
    HWND top = GetAncestor(h, GA_ROOT);
    float s = Dpi(top) / 96.f, W = cr.right / s;
    auto k = Look();
    static const int folderIcon = [] {
        SHFILEINFOW fi{};
        SHGetFileInfoW(L"x", FILE_ATTRIBUTE_DIRECTORY, &fi, sizeof fi, SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES);
        return fi.iIcon;
    }();
    struct Row {
        RECT rc, text;
        std::wstring name;
        UINT state;
        int image, kids;
        bool first;  // primeira de uma seção: a metade de cima fica livre
        HTREEITEM item;
    };
    std::vector<Row> rows;
    int unit = TreeView_GetItemHeight(h);
    for (HTREEITEM i = TreeView_GetFirstVisible(h); i; i = TreeView_GetNextVisible(h, i)) {
        Row r{};
        r.item = i;
        if (!TreeView_GetItemRect(h, i, &r.rc, FALSE) || r.rc.top > cr.bottom)
            break;
        TreeView_GetItemRect(h, i, &r.text, TRUE);
        WCHAR t[260]{};
        TVITEMW v{};
        v.mask = TVIF_TEXT | TVIF_STATE | TVIF_IMAGE | TVIF_CHILDREN | TVIF_HANDLE;
        v.hItem = i;
        v.stateMask = 0xFFFF;
        v.pszText = t;
        v.cchTextMax = 260;
        SendMessageW(h, TVM_GETITEMW, 0, (LPARAM)&v);
        r.name = t;
        r.state = v.state;
        r.image = v.iImage;
        r.kids = v.cChildren;
        r.first = r.rc.bottom - r.rc.top > unit * 3 / 2;
        rows.push_back(r);
    }
    int section = 0;
    for (HTREEITEM i = TreeView_GetRoot(h); i && !rows.empty() && i != rows[0].item; i = TreeView_GetNextVisible(h, i)) {
        TVITEMEXW v{};
        v.mask = TVIF_INTEGRAL | TVIF_HANDLE;
        v.hItem = i;
        SendMessageW(h, TVM_GETITEMW, 0, (LPARAM)&v);
        section += v.iIntegral > 1;
    }
    HIMAGELIST images = TreeView_GetImageList(h, TVSIL_NORMAL);
    Present(out, cr.right, cr.bottom, s, [&](Canvas& c) {
        c.dc->Clear(C(k.side));
        for (auto& r : rows) {
            float y0 = r.rc.top / s, y1 = r.rc.bottom / s, tx = r.text.left / s + 4;
            if (r.first) {
                y0 = y1 - unit / s;
                c.Text(section++ ? Tr(L"Locais", L"Locations") : Tr(L"Favoritos", L"Favorites"), {18, y0 - 22, W, y0 - 1}, 11.5f, k.dim, 600);
            }
            bool sel = r.state & TVIS_SELECTED, drop = r.state & TVIS_DROPHILITED;
            Rect pill{8, y0 + 1, W - 8, y1 - 1};
            const bool marked = g_hc.on && (sel || drop);  // o destaque cheio, com o texto que vai sobre ele
            if (marked)
                c.Fill(pill, 7, C(AccentColor()));
            else if (sel || drop)
                c.Fill(pill, 7, drop ? C(AccentColor(), .35f) : k.dark ? C(0xFFFFFF, .13f) : C(0x16181D, .10f));
            else if (r.item == hover)
                c.Plate(pill, 7, k.hover, true);
            PCWSTR g = SideGlyph(r.name, r.image == folderIcon);
            Rect ir{tx - 27, y0, tx - 5, y1};
            if (g) {
                c.Icon(g, ir, 15.5f, marked ? OnAccent() : C(AccentColor()));
            } else if (images) {
                int iw = 16, ih = 16;
                ImageList_GetIconSize(images, &iw, &ih);
                Layer t(iw, ih);
                ImageList_Draw(images, r.image, t.dc, 0, 0, ILD_TRANSPARENT);
                GdiFlush();
                com_ptr<ID2D1Bitmap> b;
                if (t.px)
                    c.dc->CreateBitmap({(UINT32)iw, (UINT32)ih}, t.px, (UINT32)iw * 4, D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)), b.put());
                float cx = (ir.left + ir.right) / 2, cy = (y0 + y1) / 2;
                if (b)
                    c.dc->DrawBitmap(b.get(), Rect{cx - 8, cy - 8, cx + 8, cy + 8});
            }
            c.Text(r.name, {tx, y0, W - 12, y1 - 1}, 13, marked ? OnAccent() : k.ink, sel ? 600 : 400);
            if (r.kids && (hover || r.state & TVIS_EXPANDED))
                c.Icon(r.state & TVIS_EXPANDED ? L"\uE70D" : L"\uE76C", {tx - 43, y0, tx - 27, y1}, 8, marked ? OnAccent() : k.dim);
        }
        SCROLLINFO si{sizeof si, SIF_ALL};
        if (hover && GetScrollInfo(h, SB_VERT, &si) && si.nMax >= (int)si.nPage && si.nPage) {
            float H = cr.bottom / s - 8, len = std::max(28.f, H * si.nPage / (si.nMax + 1)), at = (H - len) * si.nPos / std::max(1, si.nMax + 1 - (int)si.nPage);
            c.Fill({W - 7, 4 + at, W - 3, 4 + at + len}, 2, k.faint);
        }
    });
}

constexpr WCHAR kTreeProp[] = L"MacUI.Tree";

static LRESULT CALLBACK TreeProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR ref) {
    InCall in;
    auto& hover = *(HTREEITEM*)ref;
    switch (m) {
        case WM_ERASEBKGND:
            return 1;
        case WM_NCCALCSIZE:
            return 0;  // sem a barra de rolagem nativa: a posição aparece sobre a lista
        case WM_NCPAINT:
            return 0;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(h, &ps);
            PaintTree(h, dc, hover);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_PRINTCLIENT:
            PaintTree(h, (HDC)w, hover);
            return 0;
        case WM_MOUSEMOVE: {
            TVHITTESTINFO t{};
            t.pt = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            HTREEITEM i = TreeView_HitTest(h, &t);
            LRESULT r = DefSubclassProc(h, m, w, l);
            if (i != hover) {
                hover = i;
                InvalidateRect(h, nullptr, FALSE);
            }
            TRACKMOUSEEVENT e{sizeof e, TME_LEAVE, h, 0};
            TrackMouseEvent(&e);
            return r;
        }
        case WM_MOUSELEAVE:
            hover = nullptr;
            InvalidateRect(h, nullptr, FALSE);
            break;
        case WM_VSCROLL:
        case WM_MOUSEWHEEL:
        case WM_KEYDOWN:
        case WM_LBUTTONDOWN:
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case TVM_EXPAND:
        case TVM_SELECTITEM:
        case WM_SIZE: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            InvalidateRect(h, nullptr, FALSE);
            return r;
        }
        case WM_NCDESTROY:
            RemoveWindowSubclass(h, TreeProc, id);
            RemovePropW(h, kTreeProp);
            delete &hover;
            break;
    }
    return DefSubclassProc(h, m, w, l);
}

////////////////////////////////////////////////////////////////////////////////
// Posição das partes

static void ContentRect(const Finder& f, RECT* r) {
    GetClientRect(f.top, r);
    float s = FinderScale(f);
    if (IsZoomed(f.top)) {  // a borda superior fica fora da tela
        MONITORINFO mi{sizeof mi};
        POINT p{0, 0};
        ClientToScreen(f.top, &p);
        GetMonitorInfoW(MonitorFromWindow(f.top, MONITOR_DEFAULTTONEAREST), &mi);
        r->top = std::max(0L, mi.rcWork.top - p.y);
    }
    r->top += (int)(FinderHeight(f) * s + .5f);
    // A barra de status do Explorador fica abaixo da borda da janela: a contagem de
    // itens já aparece sob o título.
    if (RegDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"ShowStatusBar", 1))
        r->bottom += (int)(kStatusH * s + .5f);
}

// Uma aba arrastada para outra janela muda de dono: ele é procurado a cada vez.
static Finder* FinderOf(HWND tab) {
    HWND top = GetAncestor(tab, GA_PARENT);
    std::lock_guard l(g_lock);
    for (auto* f : g_frames)
        if (f->hwnd == top)
            return f->finder && !f->finder->gone ? f->finder : nullptr;
    return nullptr;
}

static LRESULT CALLBACK TabProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR) {
    InCall in;
    if (m == WM_WINDOWPOSCHANGING) {
        LRESULT r = DefSubclassProc(h, m, w, l);
        auto* p = (WINDOWPOS*)l;
        if (Finder* f = !(p->flags & SWP_NOSIZE) || !(p->flags & SWP_NOMOVE) ? FinderOf(h) : nullptr) {
            RECT c;
            ContentRect(*f, &c);
            if (c.bottom > c.top) {
                p->x = c.left;
                p->y = c.top;
                p->cx = c.right - c.left;
                p->cy = c.bottom - c.top;
                p->flags &= ~(UINT)(SWP_NOSIZE | SWP_NOMOVE);
            }
        }
        return r;
    }
    if (m == WM_NCDESTROY)
        RemoveWindowSubclass(h, TabProc, id);
    return DefSubclassProc(h, m, w, l);
}

// Mantém ocultas as partes da barra original.
static LRESULT CALLBACK HiddenProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR) {
    InCall in;
    if (m == WM_WINDOWPOSCHANGING) {
        auto* p = (WINDOWPOS*)l;
        p->flags &= ~(UINT)SWP_SHOWWINDOW;
    } else if (m == WM_NCDESTROY) {
        RemoveWindowSubclass(h, HiddenProc, id);
    }
    return DefSubclassProc(h, m, w, l);
}

// A lista lateral cobre também a margem à esquerda dela.
static LRESULT CALLBACK SinkProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR) {
    InCall in;
    if (m == WM_WINDOWPOSCHANGING) {
        auto* p = (WINDOWPOS*)l;
        if (!(p->flags & (SWP_NOSIZE | SWP_NOMOVE)) && p->x > 0 && p->x < 12) {
            p->cx += p->x;
            p->x = 0;
        }
    } else if (m == WM_NCDESTROY) {
        RemoveWindowSubclass(h, SinkProc, id);
    }
    return DefSubclassProc(h, m, w, l);
}

static void Subclass(HWND h, SUBCLASSPROC p, DWORD_PTR ref) {
    if (h)
        SetWindowSubclass(h, p, 7, ref);
}

static void Nudge(HWND h) {
    RECT r;
    GetWindowRect(h, &r);
    MapWindowPoints(nullptr, GetParent(h), (POINT*)&r, 2);
    SetWindowPos(h, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top, SWP_NOZORDER | SWP_NOACTIVATE);
}

static void LayoutFinder(Finder& f) {
    if (f.gone || IsIconic(f.top))
        return;
    std::vector<HWND> found;
    HWND current = nullptr;
    for (HWND h = nullptr; (h = FindWindowExW(f.top, h, L"ShellTabWindowClass", nullptr));) {
        found.push_back(h);
        if (!current && IsWindowVisible(h))
            current = h;  // a aba ativa é a primeira na ordem das janelas
    }
    if (found.empty())
        return;
    size_t before = f.tabs.size();
    auto left = [&](HWND h) { return std::find(found.begin(), found.end(), h) == found.end(); };
    std::erase_if(f.tabs, left);
    std::erase_if(f.panes, [&](auto& i) { return left(i.first); });
    for (size_t i = found.size(); i-- > 0;)
        if (std::find(f.tabs.begin(), f.tabs.end(), found[i]) == f.tabs.end())
            f.tabs.push_back(found[i]);
    bool changed = before != f.tabs.size() || (current && current != f.tab);
    if (current)
        f.tab = current;
    if (!f.bar) {
        f.bar = CreateWindowExW(WS_EX_NOPARENTNOTIFY, kFinderClass, L"", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 1, 1, f.top, nullptr, g_inst, &f);
        if (!f.bar)
            return;
        f.hook = SetWindowsHookExW(WH_GETMESSAGE, FinderKeys, nullptr, GetCurrentThreadId());
        SetTimer(f.bar, 1, 350, nullptr);
        MARGINS none{};
        DwmExtendFrameIntoClientArea(f.top, &none);
        AddTip(f);
        changed = true;
    }
    for (PCWSTR c : {L"Microsoft.UI.Content.DesktopChildSiteBridge", L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS"})
        if (HWND h = FindWindowExW(f.top, nullptr, c, nullptr)) {
            Subclass(h, HiddenProc, 0);
            if (GetWindowLongW(h, GWL_STYLE) & WS_VISIBLE)
                ShowWindow(h, SW_HIDE);
        }
    RECT c;
    ContentRect(f, &c);
    int bh = (int)(FinderHeight(f) * FinderScale(f) + .5f);
    RECT now;
    GetWindowRect(f.bar, &now);
    MapWindowPoints(nullptr, f.top, (POINT*)&now, 2);
    RECT want{c.left, c.top - bh, c.right, c.top};
    if (!EqualRect(&now, &want) || !IsWindowVisible(f.bar) || GetWindow(f.top, GW_CHILD) != f.bar) {
        SetWindowPos(f.bar, HWND_TOP, want.left, want.top, want.right - want.left, bh, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        PaintFinder(f);
    }
    for (HWND t : f.tabs) {
        Subclass(t, TabProc, 0);
        RECT r;
        GetWindowRect(t, &r);
        MapWindowPoints(nullptr, f.top, (POINT*)&r, 2);
        if (!EqualRect(&r, &c))
            Nudge(t);
        HWND ns = NavPane(f, t), tree = ns ? FindWindowExW(ns, nullptr, L"SysTreeView32", nullptr) : nullptr;
        if (tree && !GetPropW(tree, kTreeProp)) {
            auto* hot = new HTREEITEM{};
            SetPropW(tree, kTreeProp, hot);
            SetWindowSubclass(tree, TreeProc, 7, (DWORD_PTR)hot);
            Subclass(GetParent(ns), SinkProc, 0);
            Nudge(GetParent(ns));
            SetWindowPos(tree, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            InvalidateRect(tree, nullptr, FALSE);
        }
    }
    if (changed) {
        ReadFinder(f);
        PaintFinder(f);
    }
}

static void RemoveFinder(Finder& f) {
    f.gone = true;
    if (!f.bar)
        return;
    UnhookWindowsHookEx(f.hook);
    for (HWND t : f.tabs) {
        if (!IsWindow(t))
            continue;
        RemoveWindowSubclass(t, TabProc, 7);
        HWND ns = NavPane(f, t), tree = ns ? FindWindowExW(ns, nullptr, L"SysTreeView32", nullptr) : nullptr;
        if (HANDLE hot = tree ? RemovePropW(tree, kTreeProp) : nullptr) {
            RemoveWindowSubclass(tree, TreeProc, 7);
            delete (HTREEITEM*)hot;
            SetWindowPos(tree, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            InvalidateRect(tree, nullptr, TRUE);
        }
        if (ns)
            RemoveWindowSubclass(GetParent(ns), SinkProc, 7);
    }
    HWND bar = f.bar;
    f.bar = nullptr;
    SetWindowLongPtrW(bar, GWLP_USERDATA, 0);
    DestroyWindow(bar);
    for (PCWSTR c : {L"Microsoft.UI.Content.DesktopChildSiteBridge", L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS"})
        if (HWND h = FindWindowExW(f.top, nullptr, c, nullptr)) {
            RemoveWindowSubclass(h, HiddenProc, 7);
            ShowWindow(h, SW_SHOWNA);
        }
    // Um redimensionamento faz o Explorador recolocar cada parte no lugar original.
    RECT r;
    GetWindowRect(f.top, &r);
    if (IsZoomed(f.top)) {
        RECT c;
        GetClientRect(f.top, &c);
        SendMessageW(f.top, WM_SIZE, SIZE_MAXIMIZED, MAKELPARAM(c.right, c.bottom));
    } else {
        SetWindowPos(f.top, nullptr, 0, 0, r.right - r.left, r.bottom - r.top - 1, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        SetWindowPos(f.top, nullptr, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

// Mensagens da janela principal do Explorador. O original já foi chamado.
static void FinderMessage(Finder& f, UINT m, WPARAM w) {
    switch (m) {
        case WM_SHOWWINDOW:
        case WM_WINDOWPOSCHANGED:
            LayoutFinder(f);
            break;
        case WM_NCACTIVATE:
            f.active = w;
            if (f.bar && w)
                SetTimer(f.bar, 1, 30, nullptr);
            PaintFinder(f);
            break;
        case WM_SETTEXT:
            if (f.bar)
                ReadFinder(f);
            break;
        case WM_DPICHANGED:
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
        case WM_SETTINGCHANGE:
            // Uma troca de tema gera vários avisos seguidos: redesenha uma vez só.
            LoadAccent();
            LoadContrast();
            if (f.bar)
                SetTimer(f.bar, kRedrawTimer, 30, nullptr);
            else
                LayoutFinder(f);
            break;
    }
}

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

////////////////////////////////////////////////////////////////////////////////
// Pastas azuis e menu de contexto clássico

// Matiz entre o vermelho e o amarelo, em graus, ou -1 nas demais cores.
static float WarmHue(UINT32 p, float& s, int& v) {
    int r = p >> 16 & 255, g = p >> 8 & 255, b = p & 255, lo = std::min({r, g, b});
    v = std::max({r, g, b});
    s = v ? (float)(v - lo) / v : 0;
    if (v != r || v == lo || g < b)
        return -1.f;
    return 60.f * (g - b) / (v - lo);
}

static bool FolderYellow(UINT32 p) {
    int a = p >> 24, v;
    float s, h = WarmHue(p, s, v);
    return a >= 200 && h >= 34 && h <= 55 && s > .3f && v > a * .78f;
}

// Reconhece a pasta amarela do Windows e troca só a cor dela.
static bool PaintFolderBlue(UINT32* px, int n) {
    int solid = 0, yellow = 0, x0 = n, x1 = -1, y0 = n, y1 = -1;
    for (int i = 0; i < n * n; i++) {
        if (px[i] >> 24 < 200)
            continue;
        solid++;
        x0 = std::min(x0, i % n);
        x1 = std::max(x1, i % n);
        y0 = std::min(y0, i / n);
        y1 = std::max(y1, i / n);
        yellow += FolderYellow(px[i]);
    }
    float w = (float)(x1 - x0 + 1) / n, h = (float)(y1 - y0 + 1) / n;
    if (solid * 10 < n * n * 4 || yellow * 100 < solid * 42 || w < .78f || h < .55f || h > .9f || w < h)
        return false;
    for (int i = 0; i < n * n; i++) {
        float s;
        int v;
        float hh = WarmHue(px[i], s, v);
        if (hh < 24 || hh > 60 || s < .12f)
            continue;
        float V = v * .97f, S = s * .84f, t = (212 - (hh - 24) * .28f) / 60 - 3;  // entre o ciano e o azul
        auto ch = [&](float k) { return (UINT32)(V * (1 - S * k) + .5f); };
        px[i] = (px[i] & 0xFF000000) | ch(1) << 16 | ch(std::clamp(t, 0.f, 1.f)) << 8 | ch(0);
    }
    return true;
}

static HMODULE ModuleOf(void* address) {
    HMODULE m = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (PCWSTR)address, &m);
    return m;
}

// O Windows guarda ícones já prontos em um cache comum a todos os processos. Eles são
// gerados em um bitmap quadrado só deles, que precisa continuar com a cor original.
static bool IsIconBitmap(HDC dc) {
    BITMAP b{};
    POINT o{}, v{};
    GetWindowOrgEx(dc, &o);
    GetViewportOrgEx(dc, &v);
    return GetObjectW(GetCurrentObject(dc, OBJ_BITMAP), sizeof b, &b) && b.bmWidth == abs(b.bmHeight) && !o.x && !o.y && !v.x && !v.y;
}

// Amostra de 64 pontos, lida direto da memória da imagem. Uma pasta tem pelo menos 17% de
// amarelo, o que daria uns 11 deles: quase todos os outros ícones são descartados aqui.
static bool MaybeFolder(HDC s, int sx, int sy, int n) {
    DIBSECTION d{};
    POINT o{};
    if (GetObjectW(GetCurrentObject(s, OBJ_BITMAP), sizeof d, &d) != sizeof d || !d.dsBm.bmBits || d.dsBm.bmBitsPixel != 32 || !LPtoDP(s, &(o = {sx, sy}), 1))
        return true;  // sem acesso direto: decide pela cópia
    int w = d.dsBm.bmWidth, h = abs(d.dsBm.bmHeight), down = 0, up = 0;
    if (o.x < 0 || o.y < 0 || o.x + n > w || o.y + n > h)
        return true;
    GdiFlush();
    // O Windows não informa se as linhas estão de cima para baixo ou ao contrário: testa os
    // dois casos.
    auto yellow = [&](int x, int y) { return FolderYellow(*(UINT32*)((BYTE*)d.dsBm.bmBits + (size_t)y * d.dsBm.bmWidthBytes + x * 4)); };
    for (int i = 0; i < 64; i++) {
        int x = o.x + (i % 8 * 2 + 1) * n / 16, y = o.y + (i / 8 * 2 + 1) * n / 16;
        down += yellow(x, y);
        up += yellow(x, h - 1 - y);
    }
    return down >= 3 || up >= 3;
}

// As listas de ícones são desenhadas pela biblioteca de controles comuns.
static bool FromImageList(void* caller) {
    static std::atomic<void*> yes, no;  // os últimos de cada tipo: quase sempre os mesmos
    if (caller == yes)
        return true;
    if (caller == no)
        return false;
    HMODULE m = ModuleOf(caller);
    bool r = m && GetProcAddress(m, "ImageList_DrawIndirect");
    (r ? yes : no) = caller;
    return r;
}

using GdiAlphaBlend_t = BOOL(WINAPI*)(HDC, int, int, int, int, HDC, int, int, int, int, BLENDFUNCTION);
GdiAlphaBlend_t GdiAlphaBlend_Original;
BOOL WINAPI GdiAlphaBlend_Hook(HDC d, int x, int y, int w, int h, HDC s, int sx, int sy, int sw, int sh, BLENDFUNCTION b) {
    if (sw == sh && sw >= 16 && sw <= 256 && b.AlphaFormat == AC_SRC_ALPHA && g_set.blueFolders && !g_unloading) {
        if (FromImageList(__builtin_return_address(0)) && MaybeFolder(s, sx, sy, sw) && !IsIconBitmap(d)) {
            InCall in;
            Layer t(sw, sh);
            BitBlt(t.dc, 0, 0, sw, sh, s, sx, sy, SRCCOPY);
            GdiFlush();
            if (t.px && PaintFolderBlue(t.px, sw))
                return GdiAlphaBlend_Original(d, x, y, w, h, t.dc, 0, 0, sw, sh, b);
        }
    }
    return GdiAlphaBlend_Original(d, x, y, w, h, s, sx, sy, sw, sh, b);
}

// A página Início recebe cada ícone como uma imagem só dela. O Windows lê essa imagem logo
// depois de criá-la, e é aí que ela troca de cor.
using GetDIBits_t = decltype(&GetDIBits);
GetDIBits_t GetDIBits_Original;
int WINAPI GetDIBits_Hook(HDC dc, HBITMAP bmp, UINT start, UINT lines, LPVOID bits, LPBITMAPINFO bi, UINT use) {
    int r = GetDIBits_Original(dc, bmp, start, lines, bits, bi, use);
    if (r > 0 && bits && !start && g_set.blueFolders && !g_unloading) {
        auto& h = bi->bmiHeader;
        if (h.biBitCount == 32 && h.biWidth == abs(h.biHeight) && r == h.biWidth && r >= 16 && r <= 256) {
            HMODULE storage = GetModuleHandleW(L"windows.storage.dll");
            if (storage && ModuleOf(__builtin_return_address(0)) == storage)
                if (PaintFolderBlue((UINT32*)bits, r))
                    SetDIBits(dc, bmp, start, lines, bits, bi, use);
        }
    }
    return r;
}

using CoCreateInstance_t = decltype(&CoCreateInstance);
CoCreateInstance_t CoCreateInstance_Original;
HRESULT WINAPI CoCreateInstance_Hook(REFCLSID c, LPUNKNOWN u, DWORD x, REFIID i, LPVOID* p) {
    // Sem o menu compacto do Windows 11, o Explorador abre o completo, que tem o
    // visual do MacUI.
    static const CLSID modern = {0x86CA1AA0, 0x34AA, 0x4E8B, {0xA5, 0x09, 0x50, 0xC9, 0x05, 0xBA, 0xE2, 0xA2}};
    if (g_set.menus && !g_unloading && IsEqualGUID(c, modern)) {
        if (p)
            *p = nullptr;
        return REGDB_E_CLASSNOTREG;
    }
    return CoCreateInstance_Original(c, u, x, i, p);
}

// O Explorador estende a moldura translúcida por trás da barra original, que não está
// mais lá. O conteúdo que subiu precisa de um fundo opaco.
using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original;
HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND h, const MARGINS* m) {
    static const MARGINS none{};
    if (m && FindWindowExW(h, nullptr, kFinderClass, nullptr))
        m = &none;
    return DwmExtendFrameIntoClientArea_Original(h, m);
}

static void FinderInit() {
    WCHAR path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    PCWSTR exe = wcsrchr(path, L'\\');
    g_isExplorer = exe && !_wcsicmp(exe + 1, L"explorer.exe");
    if (HMODULE g = GetModuleHandleW(L"gdi32full.dll"))
        if (auto f = (GdiAlphaBlend_t)GetProcAddress(g, "GdiAlphaBlend"))
            WindhawkUtils::SetFunctionHook(f, GdiAlphaBlend_Hook, &GdiAlphaBlend_Original);
    if (!g_isExplorer)
        return;
    WindhawkUtils::SetFunctionHook(GetDIBits, GetDIBits_Hook, &GetDIBits_Original);
    WNDCLASSW wc{};
    wc.lpfnWndProc = FinderProc;
    wc.style = CS_DBLCLKS;
    wc.hInstance = g_inst;
    wc.lpszClassName = kFinderClass;
    RegisterClassW(&wc);
    if (HMODULE g = GetModuleHandleW(L"combase.dll"))
        if (auto f = (CoCreateInstance_t)GetProcAddress(g, "CoCreateInstance"))
            WindhawkUtils::SetFunctionHook(f, CoCreateInstance_Hook, &CoCreateInstance_Original);
    if (HMODULE d = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32))
        if (auto f = (DwmExtendFrameIntoClientArea_t)GetProcAddress(d, "DwmExtendFrameIntoClientArea"))
            WindhawkUtils::SetFunctionHook(f, DwmExtendFrameIntoClientArea_Hook, &DwmExtendFrameIntoClientArea_Original);
}

static LRESULT CALLBACK FrameProc(HWND h, UINT m, WPARAM w, LPARAM l, DWORD_PTR ref) {
    InCall in;
    Frame& f = *(Frame*)ref;
    LRESULT menu;
    if (MenuMessage(h, m, w, l, &menu) || MenuBarMessage(f, m, w, l, &menu))
        return menu;
    if (m == g_msgDetach) {
        LookDetach(f);
        if (f.finder)
            RemoveFinder(*f.finder);
        RemoveOverlay(f);
        RemovePropW(h, kFrameProp);
        return 0;
    }
    if (m == g_msgUpdate) {
        if (f.explorer && !f.finder != !g_set.explorer) {
            if (f.finder) {
                RemoveFinder(*f.finder);
                delete f.finder;
                f.finder = nullptr;
            } else {
                f.finder = new Finder;
                f.finder->top = h;
            }
        }
        if (f.explorer)
            g_set.quickLook ? LookAttach(f) : LookDetach(f);
        if (f.colored)
            SetBarColor(f, true);
        Update(f, true);
        return 0;
    }
    if (f.finder && m != WM_NCDESTROY) {
        LRESULT r = DefSubclassProc(h, m, w, l);
        if (IsWindow(h) && f.finder)  // a mensagem pode ter fechado a janela
            FinderMessage(*f.finder, m, w);
        return r;
    }
    switch (m) {
        case WM_NCHITTEST: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            if (!f.styled || f.custom)
                return r;
            if (r != HTCAPTION && r != HTSYSMENU && r != HTCLOSE && r != HTMINBUTTON && r != HTMAXBUTTON && r != HTHELP)
                return r;
            int i = ButtonAt(f, {GET_X_LPARAM(l), GET_Y_LPARAM(l)});
            if (i < 0 || !ButtonEnabled(h, i))
                return HTCAPTION;
            return i == 0 ? HTCLOSE : i == 1 ? HTMINBUTTON : HTMAXBUTTON;
        }
        case WM_NCMOUSEMOVE:
            if (f.styled && !f.custom) {
                int i = w == HTCLOSE ? 0 : w == HTMINBUTTON ? 1 : w == HTMAXBUTTON ? 2 : -1;
                if (i != f.hover) {
                    f.hover = i;
                    if (i < 0)
                        f.pressed = -1;
                    Paint(f);
                }
                TRACKMOUSEEVENT t{sizeof t, TME_LEAVE | TME_NONCLIENT, h, 0};
                TrackMouseEvent(&t);
            }
            break;
        case WM_NCMOUSELEAVE:
            if (f.styled && !f.custom && f.hover >= 0) {
                f.hover = f.pressed = -1;
                Paint(f);
            }
            break;
        case WM_NCLBUTTONDOWN:
        case WM_NCLBUTTONDBLCLK:
            if (f.styled && !f.custom && (w == HTCLOSE || w == HTMINBUTTON || w == HTMAXBUTTON)) {
                f.pressed = w == HTCLOSE ? 0 : w == HTMINBUTTON ? 1 : 2;
                Paint(f);
                return 0;
            }
            break;
        case WM_NCLBUTTONUP:
            if (f.styled && !f.custom && f.pressed >= 0) {
                int i = w == HTCLOSE ? 0 : w == HTMINBUTTON ? 1 : w == HTMAXBUTTON ? 2 : -1;
                bool hit = i == f.pressed;
                f.pressed = -1;
                Paint(f);
                if (hit)
                    Press(h, i);
                return 0;
            }
            break;
        case WM_GETTITLEBARINFOEX: {
            // Posiciona os layouts de ajuste junto ao botão verde.
            LRESULT r = DefSubclassProc(h, m, w, l);
            if (f.styled && !f.custom && l) {
                auto* t = (TITLEBARINFOEX*)l;
                float s = Dpi(h) / 96.f;
                const int slot[] = {5, 2, 3};
                for (int i = 0; i < 3; i++) {
                    int x = f.rc.left + (int)ButtonX(f, i), d = (int)(9 * s);
                    t->rgrect[slot[i]] = {x - d, f.rc.top, x + d, f.rc.bottom};
                }
            }
            return r;
        }
        case WM_NCACTIVATE: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            CoverMenuLine(f);
            if (f.active != !!w) {
                f.active = w;
                if (f.styled) {
                    if (!f.custom)
                        SetBarColor(f, true);
                    Update(f, true);
                }
            }
            return r;
        }
        case WM_NCPAINT: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            CoverMenuLine(f);
            return r;
        }
        case WM_WINDOWPOSCHANGED:
        case WM_SHOWWINDOW: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            Update(f, false);
            return r;
        }
        case WM_SETTEXT:
        case WM_STYLECHANGED:
        case WM_DPICHANGED: {
            LRESULT r = DefSubclassProc(h, m, w, l);
            if (f.styled)
                Update(f, true);
            return r;
        }
        case WM_SYSCOLORCHANGE:
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED: {
            // Chegam várias vezes a cada troca de tema: só redesenha se a cor mudou.
            LRESULT r = DefSubclassProc(h, m, w, l);
            LoadContrast();
            if (f.contrast != g_hc.on) {  // um tema de contraste entrou ou saiu
                Update(f, true);
            } else if (f.styled && f.custom) {
                SetTimer(f.overlay, 1, 100, nullptr);
            } else if (f.styled) {
                bool changed = BarColor(h, f.active) != f.color;
                if (changed)
                    SetBarColor(f, true);
                Update(f, changed);
            }
            return r;
        }
        case WM_DESTROY:
            f.busy = true;  // não recria a sobreposição durante a destruição
            break;
        case WM_NCDESTROY: {
            LookDetach(f);
            RemovePropW(h, kFrameProp);
            LRESULT r = DefSubclassProc(h, m, w, l);
            {
                std::lock_guard g(g_lock);
                std::erase(g_frames, &f);
            }
            if (f.finder && f.finder->hook)
                UnhookWindowsHookEx(f.finder->hook);
            delete f.finder;
            delete &f;
            return r;
        }
    }
    return DefSubclassProc(h, m, w, l);
}

static void Attach(HWND h) {
    if (!IsCandidate(h))
        return;
    WCHAR cls[64]{};
    GetClassNameW(h, cls, 64);
    if (!wcscmp(cls, kOverlayClass))
        return;
    auto* f = new Frame;
    f->hwnd = h;
    f->explorer = g_isExplorer && !wcscmp(cls, L"CabinetWClass");
    if (f->explorer && g_set.explorer) {
        f->finder = new Finder;
        f->finder->top = h;
    }
    {
        std::lock_guard g(g_lock);
        for (auto* i : g_frames)
            if (i->hwnd == h) {
                delete f;
                return;
            }
        g_frames.push_back(f);
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(h, FrameProc, (DWORD_PTR)f)) {
        std::lock_guard g(g_lock);
        std::erase(g_frames, f);
        delete f;
        return;
    }
    if (f->explorer && g_set.quickLook)
        LookAttach(*f);
    SetPropW(h, kFrameProp, (HANDLE)1);
}

////////////////////////////////////////////////////////////////////////////////
// Botões desenhados de fora, nos apps em que o mod não é carregado

enum { WM_HOST_STOP = WM_APP + 1, WM_HOST_SETTINGS };
enum { HOST_SCAN = 1, HOST_SOON, HOST_SETTLE };

HANDLE g_hostThread;
std::atomic<HWND> g_hostWnd;

static Frame* HostFrame(HWND h) {
    for (auto* f : g_frames)
        if (f->hwnd == h)
            return f;
    return nullptr;
}

static bool HostWants(HWND h) {
    if (!g_set.buttons || !g_set.appButtons || !IsWindow(h) || GetPropW(h, kFrameProp) || !IsCandidate(h))
        return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    return pid != GetCurrentProcessId() && !KeepsButtons(pid);
}

static void CALLBACK HostEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD);

std::map<DWORD, HWINEVENTHOOK> g_hostMoves;  // por thread dona de janelas atendidas

// Escuta o movimento só das janelas atendidas, pelo mesmo motivo de Ui::WatchMoves.
static void WatchHostMoves() {
    std::map<DWORD, DWORD> want;
    for (auto* f : g_frames) {
        DWORD pid = 0;
        if (DWORD tid = GetWindowThreadProcessId(f->hwnd, &pid))
            want[tid] = pid;
    }
    std::erase_if(g_hostMoves, [&](auto& i) { return !want.contains(i.first) && (UnhookWinEvent(i.second), true); });
    for (auto [tid, pid] : want)
        if (!g_hostMoves.contains(tid))
            if (auto k = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr, HostEvent, pid, tid, WINEVENT_OUTOFCONTEXT))
                g_hostMoves[tid] = k;
}

static BOOL CALLBACK HostFound(HWND h, LPARAM) {
    if (IsWindowVisible(h) && !Ui::IsCloaked(h) && !HostFrame(h) && HostWants(h)) {
        auto* f = new Frame;
        f->hwnd = h;
        g_frames.push_back(f);
    }
    return TRUE;
}

static void HostScan() {
    for (size_t i = 0; i < g_frames.size();) {
        Frame* f = g_frames[i];
        if (HostWants(f->hwnd)) {
            i++;
            continue;
        }
        RemoveOverlay(*f);
        g_frames.erase(g_frames.begin() + (ptrdiff_t)i);
        delete f;
    }
    EnumWindows(HostFound, 0);
    WatchHostMoves();  // antes de Update: um movimento entre os dois não se perde
    for (auto* f : g_frames)
        Update(*f, false);
}

static void CALLBACK HostEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG obj, LONG child, DWORD, DWORD) {
    HWND host = g_hostWnd;
    if (obj != OBJID_WINDOW || child != CHILDID_SELF || !h || !host)
        return;
    if (ev == EVENT_SYSTEM_FOREGROUND) {
        for (auto* f : g_frames)
            Update(*f, false);
        // A ordem das janelas pode terminar de mudar só depois do aviso.
        SetTimer(host, HOST_SETTLE, 40, nullptr);
    } else if (Frame* f = HostFrame(h)) {
        if (ev != EVENT_OBJECT_DESTROY) {
            Update(*f, false);
            return;
        }
    } else if (ev == EVENT_OBJECT_LOCATIONCHANGE || GetAncestor(h, GA_ROOT) != h || !IsCandidate(h)) {
        return;
    }
    SetTimer(host, HOST_SOON, 120, nullptr);
}

static LRESULT CALLBACK HostProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER:
            if (w == HOST_SETTLE) {
                KillTimer(h, w);
                for (auto* f : g_frames)
                    Update(*f, false);
                return 0;
            }
            if (w == HOST_SOON)
                KillTimer(h, w);
            HostScan();
            return 0;
        case WM_HOST_SETTINGS:
            LoadSettings();
            HostScan();
            return 0;
        case WM_HOST_STOP:
            DestroyWindow(h);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static DWORD WINAPI HostThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    LoadSettings();
    WNDCLASSW wc{};
    wc.lpfnWndProc = OverlayProc;
    wc.style = CS_DBLCLKS;
    wc.hInstance = g_inst;
    wc.lpszClassName = kOverlayClass;
    RegisterClassW(&wc);
    wc.lpfnWndProc = HostProc;
    wc.lpszClassName = L"MacUI.Host";
    RegisterClassW(&wc);
    HWND host = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, g_inst, nullptr);
    if (!host)
        return 1;
    g_hostWnd = host;
    const UINT fl = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
    HWINEVENTHOOK hooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr, HostEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND, nullptr, HostEvent, 0, 0, fl),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, HostEvent, 0, 0, fl),

        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr, HostEvent, 0, 0, fl),
    };
    SetTimer(host, HOST_SCAN, 1000, nullptr);
    HostScan();
    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0)
        DispatchMessageW(&m);
    g_hostWnd = nullptr;
    for (auto k : hooks)
        if (k)
            UnhookWinEvent(k);
    for (auto* f : g_frames) {
        RemoveOverlay(*f);
        delete f;
    }
    g_frames.clear();
    WatchHostMoves();  // sem janelas, solta todos
    return 0;
}

void StartHost() {
    g_host = true;
    g_hostThread = CreateThread(nullptr, 0, HostThread, nullptr, 0, nullptr);
}

void HostSettings() {
    if (HWND h = g_hostWnd)
        PostMessageW(h, WM_HOST_SETTINGS, 0, 0);
}

void StopHost() {
    if (!g_hostThread)
        return;
    for (int i = 0; i < 20 && !g_hostWnd && WaitForSingleObject(g_hostThread, 0) == WAIT_TIMEOUT; i++)
        Sleep(50);
    if (HWND h = g_hostWnd)
        PostMessageW(h, WM_HOST_STOP, 0, 0);
    WaitForSingleObject(g_hostThread, 3000);
    CloseHandle(g_hostThread);
    g_hostThread = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Ganchos

// Em x64, todos os parâmetros têm o tamanho de um ponteiro, e os excedentes cobrem
// variações entre versões do Windows. Em x86, a quantidade exata sai do próprio código
// da função ("ret n"); se ela não for reconhecida, usa a API pública, que não alcança as
// caixas de diálogo.
#ifdef _WIN64
using A = ULONG_PTR;
using NtUserCreateWindowEx_t = HWND(WINAPI*)(A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A, A);
NtUserCreateWindowEx_t NtUserCreateWindowEx_Original;
HWND WINAPI NtUserCreateWindowEx_Hook(A a, A b, A c, A d, A e, A f, A g, A h, A i, A j, A k, A l, A m, A n, A o, A p, A q, A r, A s, A t) {
    HWND wnd = NtUserCreateWindowEx_Original(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, r, s, t);
    if (wnd) {
        DWORD err = GetLastError();
        Attach(wnd);
        SetLastError(err);
    }
    return wnd;
}
#else
template <class T>
struct NtCreate;
template <size_t... I>
struct NtCreate<std::index_sequence<I...>> {
    template <size_t>
    using A = ULONG_PTR;
    static inline HWND(WINAPI* original)(A<I>...);
    static HWND WINAPI Hook(A<I>... a) {
        HWND wnd = original(a...);
        if (wnd) {
            DWORD err = GetLastError();
            Attach(wnd);
            SetLastError(err);
        }
        return wnd;
    }
};
template <size_t N>
static bool HookNtCreate(void* f, size_t n) {
    if constexpr (N < 14) {
        return false;
    } else {
        using T = NtCreate<std::make_index_sequence<N>>;
        return n == N ? WindhawkUtils::SetFunctionHook((decltype(T::original))f, T::Hook, &T::original) : HookNtCreate<N - 1>(f, n);
    }
}
// mov eax, n; mov edx, chamada; call edx; ret n
static bool HookNtCreate() {
    HMODULE win32u = GetModuleHandleW(L"win32u.dll");
    auto* p = win32u ? (const BYTE*)GetProcAddress(win32u, "NtUserCreateWindowEx") : nullptr;
    if (!p || p[0] != 0xB8 || p[5] != 0xBA || p[10] != 0xFF || p[11] != 0xD2 || p[12] != 0xC2)
        return false;
    return HookNtCreate<22>((void*)p, (size_t)(p[13] | p[14] << 8) / 4);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
using CreateWindowExA_t = decltype(&CreateWindowExA);
CreateWindowExW_t CreateWindowExW_Original;
CreateWindowExA_t CreateWindowExA_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR c, LPCWSTR n, DWORD st, int x, int y, int w, int h, HWND p, HMENU m, HINSTANCE i, LPVOID l) {
    HWND wnd = CreateWindowExW_Original(ex, c, n, st, x, y, w, h, p, m, i, l);
    if (wnd) {
        DWORD err = GetLastError();
        Attach(wnd);
        SetLastError(err);
    }
    return wnd;
}
HWND WINAPI CreateWindowExA_Hook(DWORD ex, LPCSTR c, LPCSTR n, DWORD st, int x, int y, int w, int h, HWND p, HMENU m, HINSTANCE i, LPVOID l) {
    HWND wnd = CreateWindowExA_Original(ex, c, n, st, x, y, w, h, p, m, i, l);
    if (wnd) {
        DWORD err = GetLastError();
        Attach(wnd);
        SetLastError(err);
    }
    return wnd;
}
#endif

static BOOL CALLBACK EnumExisting(HWND h, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId())
        Attach(h);
    return TRUE;
}

static BOOL Init() {
    HMODULE user = GetModuleHandleW(L"user32.dll");
    if (!user)  // processo sem interface gráfica
        return FALSE;
    LoadSettings();
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (PCWSTR)&EnumExisting, &g_inst);
    g_msgDetach = RegisterWindowMessageW(L"MacUI.Windows.Detach");
    g_msgUpdate = RegisterWindowMessageW(L"MacUI.Windows.Update");
    if (!g_msgDetach || !g_msgUpdate)
        return FALSE;
    WNDCLASSW wc{};
    wc.lpfnWndProc = OverlayProc;
    wc.style = CS_DBLCLKS;
    wc.hInstance = g_inst;
    wc.lpszClassName = kOverlayClass;
    RegisterClassW(&wc);
#ifdef _WIN64
    if (HMODULE win32u = GetModuleHandleW(L"win32u.dll"))
        if (auto f = (NtUserCreateWindowEx_t)GetProcAddress(win32u, "NtUserCreateWindowEx"))
            WindhawkUtils::SetFunctionHook(f, NtUserCreateWindowEx_Hook, &NtUserCreateWindowEx_Original);
#else
    if (!HookNtCreate()) {
        WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
        WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook, &CreateWindowExA_Original);
    }
#endif
    WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuEx_Hook, &TrackPopupMenuEx_Original);
    WindhawkUtils::SetFunctionHook(TrackPopupMenu, TrackPopupMenu_Hook, &TrackPopupMenu_Original);
    FinderInit();
    return TRUE;
}

static std::vector<HWND> Windows() {
    std::lock_guard g(g_lock);
    std::vector<HWND> v;
    for (auto* f : g_frames)
        v.push_back(f->hwnd);
    return v;
}

static void AfterInit() {
    EnumWindows(EnumExisting, 0);
    for (HWND h : Windows())
        PostMessageW(h, g_msgUpdate, 0, 0);
}

static void SettingsChanged() {
    LoadSettings();
    for (HWND h : Windows())
        PostMessageW(h, g_msgUpdate, 0, 0);
}

static void Uninit() {
    {
        // Um menu aberto depende deste módulo para ser desenhado: fecha antes.
        std::lock_guard l(g_menuLock);
        for (auto* p : g_popups)
            PostMessageW(p->window, 0x1E6 /*MN_CANCELMENUS*/, 0, 0);
    }
    g_unloading = true;
    for (HWND h : Windows()) {
        PostMessageW(h, WM_CANCELMODE, 0, 0);
        // A sobreposição só pode ser destruída pela thread que a criou.
        DWORD_PTR r;
        SendMessageTimeoutW(h, g_msgDetach, 0, 0, SMTO_ABORTIFHUNG, 3000, &r);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, FrameProc);
    }
    if (g_isExplorer)
        LookShutdown();
    for (int i = 0; i < 40 && g_depth; i++)
        Sleep(25);
    if (g_depth) {
        // Uma janela modal ainda está dentro de uma chamada que passou por aqui.
        // Mantém o código na memória até o app fechar, em vez de derrubá-lo.
        HMODULE m;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (PCWSTR)&EnumExisting, &m);
        return;
    }
    {
        std::lock_guard g(g_lock);
        for (auto* f : g_frames) {
            delete f->finder;
            delete f;
        }
        g_frames.clear();
    }
    UnregisterClassW(kOverlayClass, g_inst);
    if (g_isExplorer) {
        UnregisterClassW(kFinderClass, g_inst);
        std::lock_guard l(g_drawLock);
        G.reset();
    }
}

}  // namespace Win

#define Wh_ModInit ToolMod_ModInit
#define Wh_ModAfterInit ToolMod_ModAfterInit
#define Wh_ModSettingsChanged ToolMod_ModSettingsChanged
#define Wh_ModUninit ToolMod_ModUninit

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;
HANDLE g_toolModStartThread;
HANDLE g_toolModStopEvent;
bool g_toolModStarted;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

// Em uma atualização ou reinício, a interface anterior ainda pode estar saindo:
// esta espera a vez, por até 20 s. A espera não pode ficar no Wh_ModInit,
// porque enquanto ele não volta o Windhawk mostra a janela "Tarefas de
// modificação em andamento".
DWORD WINAPI ToolModStartThread(void*) {
    for (int i = 0; i < 100; i++) {
        // Nulo quando a outra é de administrador e esta não: também é esperar.
        HANDLE mutex =
            CreateMutex(nullptr, FALSE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (mutex && GetLastError() != ERROR_ALREADY_EXISTS) {
            g_toolModProcessMutex = mutex;
            if (!WhTool_ModInit()) {
                ExitProcess(1);
            }
            g_toolModStarted = true;
            return 0;
        }

        // O mutex só some quando o outro processo termina.
        if (mutex) {
            CloseHandle(mutex);
        }
        if (WaitForSingleObject(g_toolModStopEvent, 200) == WAIT_OBJECT_0) {
            return 0;
        }
    }

    Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
    ExitProcess(1);
}

// Administrador em uma conta que normalmente roda sem essa permissão. Com o UAC
// desligado todos os processos são assim de origem, e não contam.
bool IsElevatedProcess() {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }

    TOKEN_ELEVATION_TYPE type;
    DWORD size;
    bool elevated = GetTokenInformation(token, TokenElevationType, &type,
                                        sizeof(type), &size) &&
                    type == TokenElevationTypeFull;
    CloseHandle(token);
    return elevated;
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModStopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        g_toolModStartThread =
            CreateThread(nullptr, 0, ToolModStartThread, nullptr, 0, nullptr);
        if (!g_toolModStopEvent || !g_toolModStartThread) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    // Um processo elevado (como o "windhawk.exe -restart" do instalador) não
    // abre a interface: ela e tudo o que o Dock abrisse virariam administrador.
    // A bandeja do Windhawk, sem essa permissão, abre a dela.
    if (!g_isToolModProcessLauncher || IsElevatedProcess()) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    // Antes, encerra a espera: a interface não pode entrar durante a saída.
    SetEvent(g_toolModStopEvent);
    WaitForSingleObject(g_toolModStartThread, INFINITE);
    if (g_toolModStarted) {
        WhTool_ModUninit();
    }
    ExitProcess(0);
}

#undef Wh_ModInit
#undef Wh_ModAfterInit
#undef Wh_ModSettingsChanged
#undef Wh_ModUninit

////////////////////////////////////////////////////////////////////////////////
// Entradas do mod: a interface no windhawk.exe, as janelas nos demais processos

bool g_shellSide;

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH]{};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    PCWSTR exe = wcsrchr(path, L'\\');
    g_shellSide = exe && !_wcsicmp(exe + 1, L"windhawk.exe");
    return g_shellSide ? ToolMod_ModInit() : Win::Init();
}

void Wh_ModAfterInit() {
    if (g_shellSide) {
        ToolMod_ModAfterInit();
        return;
    }
    Win::AfterInit();
#ifdef _WIN64
    Flyouts::Start();
#endif
}

void Wh_ModSettingsChanged() {
    if (g_shellSide) {
        ToolMod_ModSettingsChanged();
        return;
    }
    Win::SettingsChanged();
#ifdef _WIN64
    Flyouts::SettingsChanged();
#endif
}

void Wh_ModUninit() {
    if (g_shellSide) {
        ToolMod_ModUninit();
        return;
    }
#ifdef _WIN64
    Flyouts::Stop();
#endif
    Win::Uninit();
}
