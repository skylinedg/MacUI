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
