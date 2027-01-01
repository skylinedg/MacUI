<h1 align="center">MacUI</h1>

<p align="center">
  <b>O Windows 11 com o jeito do macOS, nos modos claro e escuro.</b><br>
  Um mod para o <a href="https://windhawk.net">Windhawk</a>: barra de menus, ilha dinâmica, Dock,
  menu Iniciar, Central de Controle, Explorador e botões de janela.
</p>

<p align="center">
  <img alt="Windows 11 22H2 ou mais recente" src="https://img.shields.io/badge/Windows%2011-22H2%2B-0078D4">
  <img alt="Windhawk 1.7 ou mais recente" src="https://img.shields.io/badge/Windhawk-1.7%2B-5C2D91">
  <img alt="Versão 3.3" src="https://img.shields.io/badge/vers%C3%A3o-3.3-2ea44f">
  <a href="LICENSE"><img alt="Licença MIT" src="https://img.shields.io/badge/licen%C3%A7a-MIT-lightgrey"></a>
</p>

<p align="center">
  <img src="docs/hero.jpg" width="100%" alt="Área de trabalho com barra de menus, menu Iniciar, Dock e widgets, metade no modo claro e metade no escuro">
</p>

## Instalação

Abra o **Terminal** ou o **PowerShell** (tecla Windows, digite `powershell`, Enter) e cole o
comando. O instalador mostra o que vai fazer e começa sozinho em poucos segundos (Esc cancela).
O Windows pede permissão de administrador, o que é esperado: clique em **Sim**. Tudo acontece na
mesma janela, que se fecha sozinha no final:

```powershell
irm https://raw.githubusercontent.com/skylinedg/MacUI/main/install.ps1 | iex
```

É o mesmo comando nos dois casos:

- **Sem o Windhawk:** ele instala o Windhawk e depois o MacUI.
- **Com o Windhawk:** ele instala só o MacUI.

Rodar de novo atualiza o mod e mantém as suas configurações. O mod é compilado no seu
computador, pelo compilador do próprio Windhawk, o que leva cerca de um minuto.

O instalador baixa sempre uma versão publicada do mod e confere se o arquivo é exatamente o
esperado antes de instalar.

> [!TIP]
> Antes de executar, você pode ler o [`install.ps1`](install.ps1): é um único arquivo.

> **English:** MacUI is a Windhawk mod that gives Windows 11 a macOS look. Run the command
> above to install it (and Windhawk, if needed). The interface follows your Windows language:
> English, Portuguese or Spanish.

> **Español:** MacUI es un mod de Windhawk que da a Windows 11 el aspecto de macOS. Ejecuta el
> comando de arriba para instalarlo (y Windhawk, si hace falta). La interfaz sigue el idioma de
> Windows.

## Galeria

### Ilha dinâmica

Uma cápsula preta no meio da barra de menus. Com música tocando, ela mostra a capa e uma onda;
o mouse parado sobre ela abre o cartão com os controles, e um clique leva ao app que está
tocando. As teclas de volume
fazem o aviso descer dela. Ela também avisa, por alguns segundos, quando um aparelho Bluetooth
conecta (com a bateria dele), quando o carregador é ligado ou a bateria está fraca, quando um
pendrive é ligado (com um botão para abrir), quando o Wi-Fi conecta ou cai e quando a saída de
som muda. Se você aceitar, mostra também as [notificações dos apps](#notificações-na-ilha). Sem
nada acontecendo, ela some.

<img src="docs/ilha.jpg" width="100%" alt="Ilha dinâmica compacta na barra de menus, o aviso de volume e o cartão da música com os controles">

### Central de Controle, Bluetooth e calendário

Cada dispositivo Bluetooth aparece com o próprio ícone e um anel com a carga da bateria.

<img src="docs/central-claro.jpg" width="100%" alt="Central de Controle, lista Bluetooth com bateria e calendário no modo claro">
<img src="docs/central-escuro.jpg" width="100%" alt="Central de Controle, lista Bluetooth com bateria e calendário no modo escuro">

### Wi-Fi, som e bateria

<img src="docs/paineis-claro.jpg" width="100%" alt="Painéis de Wi-Fi, som e bateria no modo claro">
<img src="docs/paineis-escuro.jpg" width="100%" alt="Painéis de Wi-Fi, som e bateria no modo escuro">

### Explorador de Arquivos no estilo Finder

Barra única, quatro modos de exibição, abas, barra lateral, busca e pastas azuis.

<img src="docs/explorador.jpg" width="100%" alt="Explorador de Arquivos com botões coloridos, barra lateral e barra de ferramentas única">

### Dock

Vidro, ampliação, indicadores de apps abertos e menus de contexto. Dá para arrastar os ícones,
ver prévias ao vivo das janelas, soltar arquivos num app ou na Lixeira e ver quantas
notificações cada app tem.

<img src="docs/dock.jpg" width="100%" alt="Dock com o ícone ampliado sob o mouse, nos modos claro e escuro">

### Menu Iniciar e busca

Fixados, todos os apps, recentes e busca de apps, ajustes e arquivos. A busca também faz
contas e conversões.

<img src="docs/busca.jpg" width="100%" alt="Busca no menu Iniciar, nos modos claro e escuro">

<details>
<summary><b>Telas inteiras em 2560×1600</b></summary>
<br>
<img src="docs/inicio-claro.jpg" width="100%" alt="Área de trabalho no modo claro com o menu Iniciar aberto">
<img src="docs/inicio-escuro.jpg" width="100%" alt="Área de trabalho no modo escuro com o menu Iniciar aberto">
</details>

### Menus e avisos

<img src="docs/menus.jpg" width="60%" alt="Menu Arquivo da barra e confirmação de reinício">

<sub>As telas da interface foram desenhadas pelo próprio código do mod, com dados de
demonstração, sobre o papel de parede do Windows 11. O Explorador é uma captura da janela.</sub>

## O que muda

| Parte | Como fica |
| --- | --- |
| Barra de menus | App ativo, menus, Wi-Fi, Bluetooth, bateria, volume, busca, central, relógio e notificações. Uma em cada monitor |
| Ilha dinâmica | Música em reprodução, com capa, onda e controles, o volume, os avisos de Bluetooth, carregador, bateria, USB, Wi-Fi e saída de som e, se você quiser, as notificações dos apps. Preta nos dois modos, como a da Apple |
| Dock | Oculto até o mouse tocar a borda inferior da tela. Vidro, ampliação, indicadores e menus de contexto. Mostra os apps fixados na sua barra de tarefas e encolhe os ícones quando eles não cabem. Arraste para reordenar ou remover, pare o mouse num app aberto para ver as janelas dele e solte arquivos num app ou na Lixeira. Com vários monitores, vai para a tela do mouse |
| Menu Iniciar | Fixados, todos os apps, recentes e busca de apps, ajustes e arquivos. A busca faz contas e conversões, perdoa erro de digitação, entende siglas e põe primeiro os apps mais usados. Nos recentes, o botão direito copia, recorta, compartilha, compacta em ZIP e mais |
| Central de Controle | Wi-Fi, Bluetooth, modo avião, não perturbe, modo escuro, brilho, som e mídia. O som tem um volume para cada app, e uma rede Wi-Fi nova que só pede senha é conectada ali mesmo |
| Bluetooth | Ícone de cada dispositivo e um anel com a carga da bateria |
| Janelas | Botões vermelho, amarelo e verde, à direita ou à esquerda, com título centralizado |
| Menus | Menus de contexto, das barras de menus e do sistema em vidro, com ícones |
| Explorador | Barra única, quatro modos de exibição, abas, barra lateral, busca e pastas azuis. **Espaço** abre uma prévia de imagem, PDF ou texto |
| Painéis do Windows | Notificações, calendário, Projetar (Win+P) e Transmitir (Win+K) com o vidro, os cantos e a cor de destaque do MacUI |
| Cantos ativos | Uma ação ao levar o mouse a um canto da tela, como mostrar a área de trabalho ou bloquear. Vêm desligados |
| Cor de destaque | O azul do MacUI ou a cor do Windows, ajustada quando preciso para o texto continuar legível |
| Extras | Widgets de clima (com a previsão de alguns dias ao clicar) e calendário, indicador de volume (com a ilha desligada) e "Sobre o Windows" |

A interface segue o idioma do Windows: português ou espanhol e, nos demais, inglês. As opções
do mod no Windhawk e as mensagens do instalador também.

## Atalhos

| Atalho | Ação |
| --- | --- |
| Tecla Windows | Menu Iniciar |
| Win+S | Busca no centro da tela |
| Win+A | Central de Controle |
| Ctrl+L, no Explorador | Editar o caminho |
| Ctrl+F, no Explorador | Buscar na pasta |
| Ctrl+T, no Explorador | Nova aba |
| Espaço, no Explorador | Prévia do arquivo selecionado |

## Configurações

Abra o Windhawk, escolha o MacUI e entre em **Configurações**. Dá para ajustar, entre
outras coisas, o modo claro ou escuro, o papel de parede, o lado dos botões das janelas, os
apps e o comportamento do Dock,
a cidade do clima (vazia, ela é detectada) e cada parte do mod, que pode ser ligada ou
desligada separadamente.

## Bom saber

- **Modo escuro:** Central de Controle > *Modo Escuro*. Em *Aparência*, dá para fixar um modo
  ou alternar por horário. No horário, com o widget de clima ligado, a troca segue o nascer e o
  pôr do sol de verdade, que vêm junto da previsão e valem por até uma semana sem internet. Sem
  o widget, sem esses horários ou com uma cidade de outro fuso nas opções, é às 6h e às 18h.
- **Alto contraste:** com um tema de contraste do Windows ligado, o MacUI troca o vidro por um
  fundo opaco e usa as cores do tema, sem precisar reiniciar; ao desligar o tema, volta ao
  normal. Nos apps, a barra de título, os botões da janela, os menus e os painéis do Windows
  ficam como o próprio Windows os desenha. Os ícones dos apps, as capas e as pastas azuis
  continuam coloridos, e o modo e o papel de parede das opções esperam o tema sair.
- **Contas e conversões:** digite no menu Iniciar ou na busca (Win+S) algo como `12*(3+4)`,
  `200 + 10%` ou `10 km em milhas`; **Enter** copia o resultado. Vale para comprimento, peso,
  temperatura, volume, área, velocidade, tempo e tamanho de arquivo. Moedas não: dependeriam de
  um serviço na internet.
- **Achar um app:** a busca aceita a sigla (as iniciais das palavras) e, quando nada combina,
  perdoa uma letra errada (duas, em nomes compridos). Os apps que você mais abre pelo Iniciar e
  pelo Dock aparecem primeiro.
- **Clima:** clique no widget para ver a previsão dos próximos dias. A temperatura aparece em
  Fahrenheit quando o país ou região do Windows usa essa escala.
- **Calendário:** a semana começa no dia escolhido nas configurações de região do Windows.
- **Ilha dinâmica:** mostra a música dos apps que aparecem nos controles de mídia do Windows.
  Pausada, ela fica mais 30 segundos e some. Nas opções, *Ilha dinâmica* a desliga (o
  indicador de volume volta a ser o de antes) e *Manter a ilha à vista em repouso* a deixa
  sempre na barra. Para abrir espaço no meio, um nome de app comprido é encurtado e, em telas
  estreitas, os últimos menus vão para **»** e o relógio mostra só a hora.
- **Ir para o app que está tocando:** clique na ilha, ou na capa e no nome no cartão. O app que
  já está aberto vem para a frente, também se estiver minimizado, com uma animação; nenhum outro
  é aberto. Em um navegador, o MacUI escolhe a janela e a aba pelo nome do que toca. Um app que
  só está na bandeja é chamado como pelo menu Iniciar, para mostrar a janela que já tem.
- **Botões das janelas:** em *Lado dos botões das janelas*, **Direita** (o padrão) deixa os três
  no mesmo lugar em todos os apps. **Esquerda**, como no macOS, muda nas janelas comuns, no
  Explorador, no *Sobre o Windows* e nas prévias do Dock; Chrome, Edge, VS Code, Office e os
  outros apps que desenham a própria barra continuam à direita.
- **Avisos da ilha:** cada tipo tem sua opção (*Ilha: aparelhos Bluetooth*, *Ilha: carregador e
  bateria fraca* e *Ilha: unidades USB, Wi-Fi e saída de som*). Ao ligar o computador, ao voltar
  do repouso e com a tela apagada, o que já estava conectado não é anunciado. A bateria fraca
  avisa em 20% e em 10%, uma vez até carregar de novo. O botão **Abrir** de um pendrive só abre a
  pasta no Explorador: nada dele é executado. Em tela cheia ou na tela bloqueada, os avisos não
  aparecem nem ficam guardados, menos o de bateria fraca, que aparece quando você volta. Os
  avisos são do MacUI, e não do Windows: o *Não Perturbe* não os esconde (as notificações dos
  apps são diferentes: veja abaixo).
- **Brilho:** a opção *Indicador de brilho do MacUI* mostra o brilho junto do volume quando você
  o muda. Ela vem desligada porque o Windows também mostra o indicador dele para as teclas de
  brilho, e o MacUI não consegue escondê-lo. Mudanças automáticas (sensor, economia de energia,
  troca de tomada para bateria) não abrem aviso.
- **Vários monitores:** há uma barra em cada tela, e os menus, a Central e o Iniciar abrem na
  tela em que você está. O Dock é um só: para levá-lo a outra tela, deixe o mouse um instante na
  borda de baixo dela. Nas opções, dá para deixar a barra só na principal ou o Dock parado nela.
  Um app em tela cheia esconde a barra e o Dock apenas na tela dele.
- **Prévia com o Espaço:** no Explorador, selecione uma imagem, um PDF ou um arquivo de texto e
  aperte **Espaço**; **Espaço** de novo, **Esc** ou o botão vermelho fecham. Com a prévia aberta,
  as setas trocam de arquivo, e a roda do mouse rola o texto ou passa as páginas do PDF. Enquanto
  você digita (renomeando, buscando ou procurando um arquivo pelo nome), o Espaço só escreve.
  Nada do arquivo é executado, e o que está só na nuvem não é baixado. A opção *Prévia de
  arquivos com a barra de espaço* desliga.
- **Volume por app:** a página de som (clique no ícone de som da barra) lista os apps com som
  aberto, cada um com o seu controle; um clique no ícone do app silencia só ele.
- **Rede Wi-Fi nova:** clique nela no painel de Wi-Fi e digite a senha. O MacUI não a guarda
  nem a registra: ela vai para o Windows, que só guarda a rede se a conexão der certo, cifrada,
  como pelo painel dele (*Configurações > Rede e Internet > Wi-Fi > Gerenciar redes
  conhecidas*). Redes de empresa, abertas ou com WEP abrem o painel do Windows.
- **Cantos ativos:** nas opções, *Canto superior esquerdo* e as outras três escolhem a ação de
  cada canto, em todos os monitores. O mouse precisa parar um instante no canto.
  Em tela cheia e durante um arraste, nada acontece.
- **Cor de destaque:** em *Cor de destaque*, escolha a cor do Windows. Ela vale para as chaves,
  os botões, o item selecionado e os links, e acompanha a troca feita com o MacUI aberto.
- **Bandeja do sistema:** logo do Windows > *Mostrar Barra de Tarefas*.
- **Dock:** leve o mouse até a borda inferior da tela para exibi-lo. Em *Comportamento do
  Dock*, ele pode ficar sempre visível.
- **Arrumar o Dock:** arraste um ícone para mudá-lo de lugar. Levado para longe do Dock, ele
  mostra **Remover**; soltando ali, o app sai do Dock (a barra de tarefas do Windows não muda).
  **Esc** cancela. A partir do primeiro arraste a ordem é do MacUI, e o que você fixar depois,
  inclusive na barra de tarefas, entra no fim. Para devolver um app removido, use *Manter no
  Dock* no menu Iniciar.
- **Prévias das janelas:** deixe o mouse parado meio segundo sobre um app aberto. Um clique
  traz a janela para a frente, também se estiver minimizada; o **×** (ou o botão do meio) pede
  para fechar, como o × da própria janela, e o app pode perguntar se você quer salvar. A opção
  *Prévias das janelas no Dock* desliga.
- **Soltar arquivos:** em um app, o arquivo abre nele; na **Lixeira**, vai para a Lixeira do
  Windows. O que não puder ser recuperado depois (pendrive, rede, arquivo grande demais ou
  Lixeira desligada) é recusado, e nada é apagado de vez. Apps da Loja só recebem os tipos de
  arquivo que declaram.
- **Número no ícone:** com as [notificações na ilha](#notificações-na-ilha) aceitas, o Dock
  mostra quantas cada app tem na central do Windows. A opção *Número de notificações no Dock*
  desliga.
- **Bateria Bluetooth:** o anel aparece nos dispositivos que informam a carga ao Windows. Os
  outros mostram apenas "Conectado".
- **Versões novas:** quando sair uma, o menu do logo do Windows avisa. Para atualizar, rode o
  comando de instalação outra vez.
- **Busca de arquivos:** usa o índice do Windows e procura pelo nome, na pasta do usuário.
  Aceita filtros, como `ext:pdf`.

## Notificações na ilha

Elas vêm **desligadas**. Alguns segundos depois de ligar o computador, com você diante dele, a
ilha faz um convite **uma única vez**: **Ativar** ou **Agora não**. Se você recusar ou ignorar,
ela não pergunta de novo. A qualquer momento, a opção *Ilha: notificações*, nas configurações
do mod, liga ou desliga; o que estiver escolhido nela vale mais que a resposta ao convite.

Com elas ligadas:

- Cada aviso mostra o ícone e o nome do app, o título e até duas linhas de texto, por alguns
  segundos. Várias seguidas se juntam num cartão só.
- **Clicar** abre o app. O **×** dispensa só aquela notificação, também na central do Windows.
  Se o tempo acabar, nada é dispensado: ela continua na central (Win+N).
- Em tela cheia, na tela bloqueada e com o **Não Perturbe**, a ilha não mostra nada. O que
  chega nessa hora fica na central do Windows.
- *Ilha: esconder o conteúdo das notificações* mostra só de que app é, sem título nem texto.
- Programas antigos, que o Windows não identifica, aparecem com um sino no lugar do ícone.
- Os botões e o campo de resposta de uma notificação continuam só no aviso do Windows.
- No Dock, o ícone do app ganha o número de notificações dele que estão na central. Para isso
  só o app de cada uma é olhado. O número muda quando chega um aviso e é conferido a cada meio
  minuto.
- O aviso do Windows no canto da tela continua aparecendo. A opção experimental *Ilha: ocultar
  o aviso do Windows* o esconde enquanto a ilha mostra a mesma notificação. Ela nunca esconde
  avisos com botões ou campo de resposta, e, se algo der errado, o do Windows aparece
  normalmente. Ele pode piscar antes de sumir. Ainda não foi testada em muitos computadores.

Se o Windows não permitir a leitura, a ilha explica uma vez e nada muda nos avisos. A permissão
fica em *Configurações > Privacidade e segurança > Notificações*.

## Desinstalar

No Windhawk, desative ou remova o MacUI. A barra de tarefas, o tema, o papel de parede e as
janelas voltam ao que eram. O Windhawk continua instalado; se não quiser mais, remova-o em
*Configurações > Aplicativos*.

## Limitações

- Chrome, Edge, Claude e VS Code desenham a própria barra de título: os botões coloridos
  ficam à direita, no lugar dos originais, também com a opção *Esquerda*.
- A aba que está tocando é achada pelo título: em um site que não o põe na aba, o clique na ilha
  traz o navegador sem trocar de aba.
- Janelas de apps executados como administrador podem manter os botões originais, como a do
  próprio editor do Windhawk.
- Menus que o próprio app desenha, como os do Chrome e do Office, não mudam.
- Os menus Arquivo, Editar e Visualizar da barra enviam os atalhos comuns (Ctrl+S, Ctrl+C
  etc.) ao app ativo. Não leem os menus próprios de cada app.
- Com vários monitores, a ilha, os widgets e o indicador de volume ficam na tela principal.
- As prévias são as miniaturas do próprio Windows. Sem uma (alguns apps minimizados), aparece o
  ícone do app.
- Arquivos arrastados de um programa aberto como administrador não chegam ao Dock, e a prévia
  não fecha janelas de um app desses: só o traz para a frente.
- A prévia com o Espaço vale nas janelas do Explorador: não na área de trabalho nem nas janelas
  de abrir e salvar. Vídeo, música, documentos do Office e arquivos dentro de um ZIP ou de um
  celular ficam sem ela. Imagens HEIC e AVIF dependem de o Windows ter o decodificador instalado.
- Apps sem um programa que o MacUI possa chamar (como os instalados pelo navegador) e
  interpretadores de comandos não recebem arquivos soltos.
- O número só aparece quando o Windows sabe de que app é a notificação, e esse app está no Dock.
- A ilha faz parte da barra de menus: com a barra desligada nas opções, não há ilha, e nenhum
  dos avisos dela. Sem ilha, só o volume e o brilho têm indicador. Ela some quando um app fica em
  tela cheia e na tela bloqueada.
- A bateria de um aparelho Bluetooth só aparece quando ele a informa ao Windows.
- No painel de Wi-Fi, só redes domésticas novas (WPA2 ou WPA3 pessoal, ou WPA antiga) pedem a
  senha ali; redes ocultas não aparecem.
- O volume por app mostra os apps com som aberto na saída atual.
- O aviso de Wi-Fi e o de saída de som não aparecem com a Central de Controle aberta.
- A ilha não responde nem aciona os botões de uma notificação, e não mostra as imagens dela.
- O aviso de volume da ilha aparece com as teclas de volume do teclado. Quando outro app muda
  o volume, só o ícone da barra muda.
- Com um app de administrador em primeiro plano, a tecla Windows abre o Iniciar original.
- Em computadores ARM64, o instalador compila o mod, mas ele não foi testado neles.

## Se algo der errado

- **Um app não se deu bem com o mod:** inclua o executável na lista de exclusão, na aba
  *Avançado*, e em *Apps com barra própria que mantêm os botões originais*, nas configurações.
- **A barra de tarefas não voltou:** reinicie o Explorador pelo Gerenciador de Tarefas
  (Ctrl+Shift+Esc).

<details>
<summary><b>Instalação manual</b> (inclusive para o Windhawk portátil, que o instalador não cobre)</summary>

1. No Windhawk, clique em **Criar um novo mod**, apague o exemplo e cole o conteúdo de
   [`macui.wh.cpp`](macui.wh.cpp).
2. Clique em **Compilar mod** (Ctrl+B) e saia do modo de edição.

Para atualizar, abra o mod, clique em **Editar**, substitua todo o código e compile de novo.

Se você usava os antigos mods **MacUI Shell** e **MacUI Windows**, remova-os: o MacUI
substitui os dois.
</details>

## Privacidade

O widget de clima busca a previsão no open-meteo.com. Para saber onde você está, usa a
localização do Windows, quando ela está ligada, ou o seu endereço de internet, consultado no
bigdatacloud.net. Se você informar uma cidade nas opções, só o nome dela é enviado. Do mesmo
pedido vêm os próximos dias e o nascer e o pôr do sol; os horários do sol ficam guardados no
computador, para o modo escuro. *Buscar na Web*, no menu Iniciar, abre no navegador uma
pesquisa do Google com o texto digitado, e só quando você escolhe essa opção.

Para pôr primeiro os apps que você mais usa, o MacUI conta quantas vezes cada um foi aberto
pelo Iniciar e pelo Dock. Ficam guardados só no computador o identificador do app e a contagem:
nunca o que você digita na busca, e nada disso é enviado. Se você desligar no Windows o
rastreamento de abertura de apps (em *Configurações > Privacidade e segurança*), o MacUI
para de contar e apaga o que tinha. Contas e conversões são feitas no próprio computador.

Uma vez por dia, o MacUI pergunta ao GitHub (`api.github.com`) qual é o número da versão mais
recente. Nada vai junto além da própria consulta; como em qualquer site, o GitHub vê o seu
endereço de internet. Quando há uma versão mais nova, o menu do logo do Windows oferece a
página dela, e nada é baixado nem instalado sozinho. Para não consultar, desligue *Avisar
quando houver versão nova* nas opções do mod.

Para a ilha dinâmica, o MacUI lê o título, o artista e a capa do que está tocando e, para os
avisos, o nome e a bateria dos aparelhos Bluetooth pareados (sem procurar aparelhos novos), o
nome da rede Wi-Fi, o da saída de som e o rótulo das unidades removíveis. Tudo isso é só
mostrado na tela: não é guardado, registrado nem enviado. Quando você clica na ilha, ele também
lê os títulos das janelas abertas e, se o som vem de um navegador, os nomes das abas, só para
achar a que está tocando; o conteúdo das páginas não é lido.

**Notificações:** só se você aceitar o convite ou ligar a opção, o MacUI lê as notificações que
o Windows guarda na central: de que app são, o título e o texto. Elas podem trazer mensagens
pessoais. O MacUI as mostra na ilha e as apaga da própria memória quando o aviso sai; não grava
nada em arquivos nem em registros e não envia nada para fora do computador. Para não mostrar o
texto na tela (numa apresentação, por exemplo), use *Ilha: esconder o conteúdo das
notificações*. Desligada a opção, a leitura para.

No Dock, as prévias das janelas são imagens ao vivo desenhadas pelo próprio Windows: o MacUI
não lê, não copia e não guarda o que elas mostram. Os arquivos soltos no Dock só são entregues
ao app escolhido ou à Lixeira do Windows. Com as notificações aceitas, o número sobre cada
ícone é contado sem ler o título nem o texto: só fica na memória de que app é cada uma. A ordem
dos ícones fica guardada no computador, com a identidade dos apps.

A prévia com o Espaço lê o arquivo selecionado só para mostrá-lo na tela: nada dele é guardado,
registrado, executado nem enviado.

Nenhum outro dado sai do computador.

## Licença

[MIT](LICENSE). O MacUI não tem vínculo com a Apple nem com a Microsoft. Windows, macOS e os
ícones dos apps são marcas dos respectivos donos.
