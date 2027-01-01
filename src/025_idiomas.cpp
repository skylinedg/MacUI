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
