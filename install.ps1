# MacUI - instalador
# Instala o Windhawk (se ainda não houver) e o mod MacUI. Rodar de novo atualiza o mod.
#
#   irm https://raw.githubusercontent.com/skylinedg/MacUI/main/install.ps1 | iex
#
# Licença MIT.

# De um arquivo, o Windows PowerShell lê este script como ANSI e troca os acentos: relê em UTF-8.
# (Um BOM resolveria, mas quebraria o "irm | iex".)
if ($PSCommandPath -and 'é'.Length -ne 1) {
    $global:MacUIFile = $PSCommandPath
    try { & ([scriptblock]::Create([IO.File]::ReadAllText($PSCommandPath, [Text.Encoding]::UTF8))) }
    finally { Remove-Variable MacUIFile -Scope Global }
    return
}

& {
    $ErrorActionPreference = 'Stop'

    $RepoRaw = 'https://raw.githubusercontent.com/skylinedg/MacUI/main'
    $ModId = 'local@macui'
    $OldModIds = 'local@macui-shell', 'local@macui-windows'
    $Portuguese = (Get-UICulture).TwoLetterISOLanguageName -eq 'pt'

    # Janela aberta por este próprio instalador, já confirmado e com permissão de administrador.
    $OwnWindow = [bool]$global:MacUIWindow
    # O arquivo deste script, quando ele não veio direto da internet.
    $ScriptFile = if ($PSCommandPath) { $PSCommandPath } else { $global:MacUIFile }
    $Interactive = try { ![Console]::IsInputRedirected -and ![Console]::IsOutputRedirected } catch { $false }
    $Ansi = try { $Interactive -and $Host.UI.SupportsVirtualTerminal } catch { $false }
    $Spinner = '|', '/', '-', '\'
    $Check = [string][char]0x221A
    $Cross = [string][char]0x00D7
    $Dot = [string][char]0x25CF
    $Bullet = [string][char]0x2022

    function T($pt, $en) { if ($Portuguese) { $pt } else { $en } }

    # ---------------------------------------------------------------- aparência

    function Paint($text, $rgb) {
        if (!$Ansi) { return $text }
        $e = [char]27
        "$e[38;2;${rgb}m$text$e[0m"
    }
    function Blue($text) { Paint $text '64;156;255' }
    function Green($text) { Paint $text '48;209;88' }
    function Red($text) { Paint $text '255;95;87' }
    function Gray($text) { Paint $text '142;142;147' }
    function Bold($text) {
        if (!$Ansi) { return $text }
        $e = [char]27
        "$e[1m$text$e[0m"
    }

    function Say($text = '') { Write-Host "   $text" }

    function Show-Header {
        if ($Interactive) { try { Clear-Host } catch { } }
        Say
        Say "$(Red $Dot) $(Paint $Dot '254;188;46') $(Green $Dot)"
        Say
        Say (Bold 'MacUI')
        Say (Gray (T 'O visual do macOS no seu Windows 11' 'The macOS look for your Windows 11'))
        Say (Gray ([string][char]0x2500 * 62))
        Say
    }

    function Show-Welcome($hasWindhawk) {
        Show-Header
        Say (Bold (T 'O que vai acontecer' 'What is going to happen'))
        Say
        $steps = @(
            T 'Preparar o MacUI no seu computador (cerca de 1 minuto)' 'Prepare MacUI on your computer (about 1 minute)'
            T 'Ligar o visual novo' 'Turn the new look on'
        )
        if ($hasWindhawk) {
            Say "$(Green $Check)  $(T 'O Windhawk já está instalado' 'Windhawk is already installed')"
        } else {
            $steps = @(T 'Instalar o Windhawk, programa gratuito e de código aberto' 'Install Windhawk, a free and open source program') + $steps
        }
        $number = 1
        foreach ($step in $steps) { Say "$(Blue ($number++))  $step" }
        Say
        Say (Bold (T 'Bom saber' 'Good to know'))
        Say
        if (!(Test-Admin)) {
            Say "$Bullet  $(T 'O Windows vai perguntar se o PowerShell pode fazer alterações.' 'Windows will ask whether PowerShell may make changes.')"
            Say "   $(T 'É esperado: responda Sim.' 'That is expected: answer Yes.')"
        }
        Say "$Bullet  $(T 'Para voltar ao Windows de sempre, desative o MacUI no Windhawk.' 'To get your usual Windows back, disable MacUI in Windhawk.')"
        Say "$Bullet  $(T 'O código é aberto:' 'The source code is open:') $(Blue 'github.com/skylinedg/MacUI')"
        Say
    }

    # Enter continua; Esc cancela.
    function Confirm-Install {
        if (!$Interactive) { return $true }
        Say "$(Bold '[Enter]') $(T 'Instalar' 'Install')      $(Bold '[Esc]') $(T 'Cancelar' 'Cancel')"
        try {
            while ($true) {
                $key = [Console]::ReadKey($true).Key
                if ($key -eq 'Enter') { return $true }
                if ($key -eq 'Escape') { return $false }
            }
        } catch {
            # Consoles sem leitura de tecla, como o ISE.
            return (Read-Host ' ') -eq ''
        }
    }

    function Get-Bar($part) {
        $part = [Math]::Min(1.0, [Math]::Max(0.0, $part))
        $filled = [int][Math]::Floor(24 * $part)
        "$(Blue ([string][char]0x2588 * $filled))$(Gray ([string][char]0x2591 * (24 - $filled))) $(Gray ('{0,3}%' -f [int](100 * $part)))"
    }

    function Clear-Line { if ($Interactive) { Write-Host ("`r" + ' ' * 76 + "`r") -NoNewline } }

    # Anima a linha atual até $finished responder que terminou.
    function Wait-Step($label, [scriptblock]$finished, [scriptblock]$progress) {
        $frame = 0
        while (!(& $finished)) {
            if ($Interactive) {
                $line = "`r   $(Blue $Spinner[$frame++ % 4])  $label"
                if ($progress) { $line += ' ' * [Math]::Max(1, 30 - $label.Length) + (Get-Bar (& $progress)) }
                Write-Host $line -NoNewline
            }
            Start-Sleep -Milliseconds 120
        }
        Clear-Line
    }

    function Complete-Step($pt, $en) {
        Clear-Line
        Say "$(Green $Check)  $(T $pt $en)"
    }

    # Roda um programa sem mostrar a saída dele, só a animação.
    function Invoke-Quietly($file, $arguments, $folder, $label, [scriptblock]$progress) {
        $info = New-Object Diagnostics.ProcessStartInfo $file, $arguments
        if ($folder) { $info.WorkingDirectory = $folder }
        $info.UseShellExecute = $false
        $info.CreateNoWindow = $true
        $info.RedirectStandardOutput = $true
        $info.RedirectStandardError = $true
        $process = [Diagnostics.Process]::Start($info)
        $output = $process.StandardOutput.ReadToEndAsync()
        $errors = $process.StandardError.ReadToEndAsync()
        Wait-Step $label { $process.HasExited } $progress
        $process.WaitForExit()
        [pscustomobject]@{ Code = $process.ExitCode; Text = $output.Result + $errors.Result }
    }

    function Show-Done {
        Say
        Say (Green (Bold (T 'Pronto! O MacUI já está funcionando.' 'Done! MacUI is up and running.')))
        Say
        Say (Bold (T 'Experimente' 'Try it'))
        Say
        $tips = @(
            @((T 'Tecla Windows' 'Windows key'), (T 'menu Iniciar' 'Start menu')),
            @('Win + A', (T 'Central de Controle' 'Control Center')),
            @('Win + S', (T 'busca' 'search')),
            @((T 'Mouse embaixo' 'Mouse at bottom'), (T 'mostra o Dock' 'shows the Dock'))
        )
        foreach ($tip in $tips) { Say "$(Blue $tip[0].PadRight(18))$($tip[1])" }
        Say
        Say (Gray (T 'Para desfazer, abra o Windhawk e desative o MacUI.' 'To undo, open Windhawk and disable MacUI.'))
    }

    function Show-Failure($message) {
        Clear-Line
        Say
        Say (Red (Bold "$Cross  $(T 'Não foi possível concluir a instalação' 'Setup could not finish')"))
        Say
        Say $message
        Say
        Say (Gray (T 'Precisa de ajuda? github.com/skylinedg/MacUI/issues' 'Need help? github.com/skylinedg/MacUI/issues'))
    }

    # A janela aberta pelo instalador só fecha depois que a pessoa ler o resultado.
    function Wait-Close {
        if (!$OwnWindow -or !$Interactive) { return }
        Say
        [void](Read-Host "   $(T 'Pressione Enter para fechar' 'Press Enter to close')")
    }

    # ---------------------------------------------------------------- instalação

    function Test-Admin {
        $id = [Security.Principal.WindowsIdentity]::GetCurrent()
        ([Security.Principal.WindowsPrincipal]$id).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
    }

    function Get-Arm64 {
        $key = 'HKLM:\SYSTEM\CurrentControlSet\Control\Session Manager\Environment'
        (Get-ItemProperty $key).PROCESSOR_ARCHITECTURE -eq 'ARM64'
    }

    # Pasta onde o Windhawk está instalado, ou $null.
    function Find-WindhawkFolder {
        $folders = @()
        foreach ($view in 'Registry64', 'Registry32') {
            $hklm = [Microsoft.Win32.RegistryKey]::OpenBaseKey('LocalMachine', $view)
            $key = $hklm.OpenSubKey('SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\Windhawk')
            if (!$key) { continue }
            $folders += $key.GetValue('InstallLocation')
            $uninstall = [string]$key.GetValue('UninstallString')
            if ($uninstall) { $folders += Split-Path $uninstall.Trim('"') }
        }
        $programFiles = if ($env:ProgramW6432) { $env:ProgramW6432 } else { $env:ProgramFiles }
        $folders += Join-Path $programFiles 'Windhawk'
        $folders | Where-Object { $_ -and (Test-Path (Join-Path $_ 'windhawk.exe')) } | Select-Object -First 1
    }

    function Install-Windhawk {
        $label = T 'Instalando o Windhawk' 'Installing Windhawk'
        $winget = Get-Command winget -ErrorAction SilentlyContinue
        if ($winget) {
            [void](Invoke-Quietly $winget.Source ('install --id RamenSoftware.Windhawk --exact --source winget --silent ' +
                '--accept-source-agreements --accept-package-agreements') $null $label)
            if (Find-WindhawkFolder) { return }
        }
        # Sem winget: baixa o instalador oficial e confere a assinatura antes de executar.
        $setup = Join-Path $env:TEMP "windhawk_setup_$([guid]::NewGuid().ToString('N')).exe"
        try {
            $download = (New-Object Net.WebClient).DownloadFileTaskAsync(
                'https://github.com/ramensoftware/windhawk/releases/latest/download/windhawk_setup.exe', $setup)
            Wait-Step (T 'Baixando o Windhawk' 'Downloading Windhawk') { $download.IsCompleted }
            $download.GetAwaiter().GetResult()
            $signature = Get-AuthenticodeSignature $setup
            if ($signature.Status -ne 'Valid' -or $signature.SignerCertificate.Subject -notmatch 'Michael Maltsev') {
                throw (T 'A assinatura do instalador do Windhawk não confere.' 'The Windhawk installer signature does not match.')
            }
            $process = Start-Process $setup -ArgumentList '/S' -PassThru
            Wait-Step $label { $process.HasExited }
        } finally {
            Remove-Item $setup -Force -ErrorAction SilentlyContinue
        }
    }

    # Caminhos e chave do Registro que o próprio Windhawk usa (windhawk.ini).
    function Get-WindhawkInfo($folder) {
        $ini = @{}
        foreach ($line in Get-Content (Join-Path $folder 'windhawk.ini')) {
            if ($line -match '^\s*(\w+)\s*=\s*(.*?)\s*$') { $ini[$Matches[1]] = $Matches[2] }
        }
        if ($ini.Portable -eq '1') {
            throw (T 'O Windhawk portátil não é suportado por este instalador. Veja a instalação manual no README.' `
                    'Portable Windhawk is not supported by this installer. See the manual installation in the README.')
        }
        $resolve = {
            param($path)
            $path = [Environment]::ExpandEnvironmentVariables($path)
            if ([IO.Path]::IsPathRooted($path)) { $path } else { Join-Path $folder $path }
        }
        $hive, $subKey = $ini.RegistryKey -split '\\', 2
        $version = (Get-Item (Join-Path $folder 'windhawk.exe')).VersionInfo.ProductVersion
        if ([version]($version -replace '[^\d.].*$') -lt [version]'1.7') {
            throw (T "O Windhawk $version é antigo demais. Atualize para a versão 1.7 ou mais nova e rode de novo." `
                    "Windhawk $version is too old. Update to 1.7 or later and run again.")
        }
        [pscustomobject]@{
            Exe      = Join-Path $folder 'windhawk.exe'
            Compiler = & $resolve $ini.CompilerPath
            Engine   = & $resolve $ini.EnginePath
            AppData  = & $resolve $ini.AppDataPath
            Hive     = if ($hive -in 'HKCU', 'HKEY_CURRENT_USER') { 'CurrentUser' } else { 'LocalMachine' }
            SubKey   = $subKey
        }
    }

    function Get-ModBlock($source, $name) {
        $pattern = "(?ms)^//[ \t]+==$name==[ \t]*\r?`$(.*?)^//[ \t]+==/$name=="
        if ($source -notmatch $pattern) {
            throw (T "O código do mod não tem o bloco $name." "The mod source has no $name block.")
        }
        $Matches[1]
    }

    function Get-ModMetadata($source) {
        $meta = @{ version = ''; compilerOptions = ''; include = @(); exclude = @(); architecture = @() }
        foreach ($line in (Get-ModBlock $source 'WindhawkMod') -split "`n") {
            if ($line -notmatch '^//\s*@(version|compilerOptions|include|exclude|architecture)\s+(.*?)\s*$') { continue }
            if ($Matches[1] -in 'version', 'compilerOptions') { $meta[$Matches[1]] = $Matches[2] }
            else { $meta[$Matches[1]] += $Matches[2] }
        }
        $meta
    }

    # Valores padrão das opções, no formato em que o Windhawk os grava.
    function Get-DefaultSettings($source) {
        $settings = [ordered]@{}
        $convert = {
            param($text)
            if ($text -eq 'true') { 1 }
            elseif ($text -eq 'false') { 0 }
            elseif ($text -match '^-?\d+$') { [int]$text }
            else { $text -replace '^"(.*)"$', '$1' }
        }
        foreach ($line in (Get-ModBlock $source 'WindhawkModSettings') -split "`r?`n") {
            if ($line -notmatch '^- ([0-9A-Za-z_-]+):\s*(.*?)\s*$') { continue }
            $name, $value = $Matches[1], $Matches[2]
            if ($value -eq '') {
                throw (T "Opção '$name' em um formato que o instalador não entende." "Setting '$name' has a format the installer does not understand.")
            }
            if ($value -match '^\[(.*)\]$') {
                $i = 0
                foreach ($item in $Matches[1] -split ',') { $settings["$name[$i]"] = & $convert $item.Trim(); $i++ }
            } else {
                $settings[$name] = & $convert $value
            }
        }
        if (!$settings.Count) { throw (T 'Nenhuma opção encontrada no mod.' 'No settings found in the mod.') }
        $settings
    }

    # Compila como o editor do Windhawk, uma DLL por arquitetura, em uma pasta temporária.
    function Build-Mod($wh, $meta, $sourcePath, $folder, $dllName) {
        $targets = [ordered]@{ '32' = 'i686-w64-mingw32'; '64' = 'x86_64-w64-mingw32' }
        if (Get-Arm64) { $targets['arm64'] = 'aarch64-w64-mingw32' }
        $clang = Join-Path $wh.Compiler 'bin\clang++.exe'
        $label = T 'Preparando o MacUI' 'Preparing MacUI'
        $done = 0
        foreach ($arch in $targets.Keys) {
            [void](New-Item -ItemType Directory -Force (Join-Path $folder $arch))
            $dll = Join-Path $folder "$arch\$dllName"
            $lib = Join-Path $wh.Engine "$arch\windhawk.lib"
            $arguments = @(
                '-std=c++23 -O2 -shared -DUNICODE -D_UNICODE'
                '-DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -D_WIN32_IE=0x0A00 -DNTDDI_VERSION=0x0A000008'
                '-D__USE_MINGW_ANSI_STDIO=0 -DWH_MOD'
                "-DWH_MOD_ID=L\`"$ModId\`" -DWH_MOD_VERSION=L\`"$($meta.version)\`""
                "`"$lib`" -x c++ `"$sourcePath`" -include windhawk_api.h -target $($targets[$arch])"
                "-Wl,--export-all-symbols -o `"$dll`""
                $meta.compilerOptions
            ) -join ' '
            # O compilador não informa o andamento: a barra segue o tempo habitual de cada parte.
            $clock = [Diagnostics.Stopwatch]::StartNew()
            $result = Invoke-Quietly $clang $arguments $wh.Compiler $label {
                ($done + [Math]::Min(0.95, $clock.Elapsed.TotalSeconds / 25)) / $targets.Count
            }
            if ($result.Code -ne 0 -or !(Test-Path $dll)) {
                $log = Join-Path $env:TEMP 'MacUI-erro.log'
                [IO.File]::WriteAllText($log, $result.Text)
                throw (T "O MacUI não compilou ($arch bits). Detalhes em $log" "MacUI did not compile ($arch-bit). Details in $log")
            }
            $done++
        }
        Complete-Step 'MacUI preparado' 'MacUI prepared'
        @($targets.Keys)
    }

    # Bibliotecas do compilador que o mod carrega em tempo de execução.
    function Copy-CompilerLibs($wh, $arch) {
        $triple = @{ '32' = 'i686'; '64' = 'x86_64'; 'arm64' = 'aarch64' }[$arch] + '-w64-mingw32'
        $from = Join-Path $wh.Compiler "$triple\bin"
        $to = Join-Path $wh.AppData "Engine\Mods\$arch"
        $files = @{ 'libc++.dll' = 'libc++.whl'; 'libunwind.dll' = 'libunwind.whl'; 'windhawk-mod-shim.dll' = 'windhawk-mod-shim.dll' }
        foreach ($name in $files.Keys) {
            $source = Get-Item (Join-Path $from $name)
            $target = Join-Path $to $files[$name]
            $current = Get-Item $target -ErrorAction SilentlyContinue
            if ($current -and $current.Length -eq $source.Length -and $current.LastWriteTimeUtc -eq $source.LastWriteTimeUtc) { continue }
            try {
                Copy-Item $source.FullName $target -Force
            } catch {
                if (!$current) { throw }
                # Em uso: renomeia o antigo e copia o novo no lugar.
                $spare = '{0}_temp{1}{2}' -f $current.BaseName, (Get-Random), $current.Extension
                Rename-Item $target $spare
                Copy-Item $source.FullName $target
            }
        }
    }

    function Open-ModKey($wh, $id, $child) {
        $hive = [Microsoft.Win32.RegistryKey]::OpenBaseKey($wh.Hive, 'Registry64')
        $path = "$($wh.SubKey)\Engine\Mods\$id"
        if ($child) { $path = "$path\$child" }
        $hive.CreateSubKey($path)
    }

    function Test-ModInstalled($wh, $id) {
        $hive = [Microsoft.Win32.RegistryKey]::OpenBaseKey($wh.Hive, 'Registry64')
        $key = $hive.OpenSubKey("$($wh.SubKey)\Engine\Mods\$id")
        [bool]($key -and $key.GetValue('LibraryFileName'))
    }

    # Grava só as opções que ainda não existem, para manter o que a pessoa já ajustou.
    function Set-ModSettings($wh, $defaults) {
        $key = Open-ModKey $wh $ModId 'Settings'
        $existing = @{}
        foreach ($name in $key.GetValueNames()) { $existing[($name -replace '\[\d+\].*$', '[0]')] = $true }
        $changed = $false
        foreach ($name in $defaults.Keys) {
            if ($existing[($name -replace '\[\d+\].*$', '[0]')]) { continue }
            $value = $defaults[$name]
            $kind = if ($value -is [int]) { 'DWord' } else { 'String' }
            $key.SetValue($name, $value, $kind)
            $changed = $true
        }
        $key.Close()
        if ($changed) {
            $mod = Open-ModKey $wh $ModId
            $mod.SetValue('SettingsChangeTime', [int][DateTimeOffset]::UtcNow.ToUnixTimeSeconds(), 'DWord')
            $mod.Close()
        }
    }

    function Register-Mod($wh, $meta, $defaults, $sourcePath, $folder, $architectures, $dllName) {
        foreach ($arch in $architectures) {
            $mods = Join-Path $wh.AppData "Engine\Mods\$arch"
            [void](New-Item -ItemType Directory -Force $mods)
            Copy-CompilerLibs $wh $arch
            Copy-Item (Join-Path $folder "$arch\$dllName") (Join-Path $mods $dllName)
        }

        $sources = Join-Path $wh.AppData 'ModsSource'
        [void](New-Item -ItemType Directory -Force $sources)
        Copy-Item $sourcePath (Join-Path $sources "$ModId.wh.cpp") -Force

        # As opções vêm antes do nome da DLL, para o mod nunca carregar sem elas.
        Set-ModSettings $wh $defaults
        $key = Open-ModKey $wh $ModId
        if ($null -eq $key.GetValue('LoggingEnabled')) { $key.SetValue('LoggingEnabled', 0, 'DWord') }
        $key.SetValue('Include', ($meta.include -join '|'), 'String')
        $key.SetValue('Exclude', ($meta.exclude -join '|'), 'String')
        $key.SetValue('Architecture', ($meta.architecture -join '|'), 'String')
        $key.SetValue('Version', $meta.version, 'String')
        $key.SetValue('LibraryFileName', $dllName, 'String')
        $key.SetValue('Disabled', 0, 'DWord')
        $key.Close()

        # DLLs de instalações anteriores. A que estiver em uso fica para a próxima vez.
        foreach ($arch in $architectures) {
            Get-ChildItem (Join-Path $wh.AppData "Engine\Mods\$arch") -Filter "${ModId}_*.dll" |
                Where-Object { $_.Name -ne $dllName } |
                ForEach-Object { Remove-Item $_.FullName -Force -ErrorAction SilentlyContinue }
        }

        foreach ($id in $OldModIds) {
            if (!(Test-ModInstalled $wh $id)) { continue }
            $key = Open-ModKey $wh $id
            if ($key.GetValue('Disabled') -ne 1) {
                $key.SetValue('Disabled', 1, 'DWord')
                Complete-Step "Mod antigo '$id' desativado (o MacUI o substitui)" "Old mod '$id' disabled (MacUI replaces it)"
            }
            $key.Close()
        }
    }

    function Install-Mod($wh, $work) {
        $sourcePath = Join-Path $work 'macui.wh.cpp'
        # Em um clone do repositório, usa o código que está ao lado do instalador.
        $local = if ($ScriptFile) { Join-Path (Split-Path $ScriptFile) 'macui.wh.cpp' }
        if ($local -and (Test-Path $local)) {
            Copy-Item $local $sourcePath
        } else {
            $download = (New-Object Net.WebClient).DownloadFileTaskAsync("$RepoRaw/macui.wh.cpp", $sourcePath)
            Wait-Step (T 'Baixando o MacUI' 'Downloading MacUI') { $download.IsCompleted }
            $download.GetAwaiter().GetResult()
        }
        $source = [IO.File]::ReadAllText($sourcePath)
        $meta = Get-ModMetadata $source
        $defaults = Get-DefaultSettings $source
        $dllName = '{0}_{1}_{2}.dll' -f $ModId, $meta.version, (Get-Random -Minimum 100000 -Maximum 999999)
        $architectures = Build-Mod $wh $meta $sourcePath $work $dllName
        Register-Mod $wh $meta $defaults $sourcePath $work $architectures $dllName
    }

    function Install-MacUI {
        if ([Environment]::OSVersion.Version.Build -lt 22621) {
            throw (T 'O MacUI requer o Windows 11 22H2 ou mais recente.' 'MacUI requires Windows 11 22H2 or later.')
        }
        $folder = Find-WindhawkFolder
        if ($OwnWindow) {
            Show-Header
        } else {
            Show-Welcome ([bool]$folder)
            if (!(Confirm-Install)) {
                Say
                Say (T 'Instalação cancelada. Nada foi alterado.' 'Setup cancelled. Nothing was changed.')
                return
            }
            if (!(Test-Admin)) {
                Start-Elevated
                return
            }
            Say
        }
        [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12

        if (!$folder) {
            Install-Windhawk
            $folder = Find-WindhawkFolder
            if (!$folder) {
                throw (T 'Não foi possível instalar o Windhawk. Instale por https://windhawk.net e rode o comando de novo.' `
                        'Could not install Windhawk. Install it from https://windhawk.net and run the command again.')
            }
        }
        Complete-Step 'Windhawk pronto' 'Windhawk ready'
        $wh = Get-WindhawkInfo $folder

        $work = Join-Path $env:TEMP "MacUI_$([guid]::NewGuid().ToString('N'))"
        [void](New-Item -ItemType Directory $work)
        try {
            Install-Mod $wh $work
        } finally {
            Remove-Item $work -Recurse -Force -ErrorAction SilentlyContinue
        }

        Start-Process $wh.Exe -ArgumentList '-restart', '-tray-only'
        Complete-Step 'MacUI ligado' 'MacUI turned on'
        Show-Done
    }

    # Abre a janela com permissão de administrador, que continua daqui sem perguntar de novo.
    function Start-Elevated {
        # Para rodar o arquivo local, o PowerShell precisa de permissão para executar scripts.
        if ($ScriptFile) {
            $policy = '-ExecutionPolicy Bypass '
            $run = "& '$($ScriptFile -replace "'", "''")'"
        } else {
            $policy = ''
            $run = "irm $RepoRaw/install.ps1 | iex"
        }
        Say
        Say (T 'Aguardando a sua permissão no Windows...' 'Waiting for your permission in Windows...')
        try {
            Start-Process powershell.exe -Verb RunAs -ArgumentList "-NoProfile $policy-Command `"`$global:MacUIWindow = `$true; $run`""
        } catch {
            Say
            Say (T 'Sem a permissão, nada foi instalado. Rode o comando de novo quando quiser.' `
                    'Without permission, nothing was installed. Run the command again whenever you like.')
            return
        }
        Say (Green (T 'A instalação continua na janela que se abriu. Pode fechar esta.' `
                    'Setup continues in the new window. You can close this one.'))
    }

    try {
        if ($OwnWindow) { try { $Host.UI.RawUI.WindowTitle = T 'Instalador do MacUI' 'MacUI Setup' } catch { } }
        if ($Interactive) { try { [Console]::CursorVisible = $false } catch { } }
        Install-MacUI
    } catch {
        Show-Failure $_.Exception.Message
    } finally {
        if ($Interactive) { try { [Console]::CursorVisible = $true } catch { } }
    }
    Wait-Close
}
