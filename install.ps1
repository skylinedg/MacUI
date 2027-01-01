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

    $RepoRaw = 'https://raw.githubusercontent.com/skylinedg/MacUI'
    # A versão que este instalador baixa e o SHA-256 do macui.wh.cpp dela. Mudam juntos, no
    # commit que recebe a tag; tests/verificar.ps1 confere os dois.
    $ModVersion = '3.1'
    $ModHash = 'f73cf482b98ba8fc79400197e7917be5d0b9104c7b1a0d0e6d675e3edd5a6529'
    $ModId = 'local@macui'
    $OldModIds = 'local@macui-shell', 'local@macui-windows'
    $Language = (Get-UICulture).TwoLetterISOLanguageName

    # Preenchido só na segunda metade do instalador: a que roda escondida, com permissão de
    # administrador, e manda o andamento para a janela que a pessoa está vendo.
    $Pipe = $global:MacUIPipe
    # O arquivo deste script, quando ele não veio direto da internet.
    $ScriptFile = if ($PSCommandPath) { $PSCommandPath } else { $global:MacUIFile }
    $Interactive = try { !$Pipe -and ![Console]::IsInputRedirected -and ![Console]::IsOutputRedirected } catch { $false }
    # Tela redesenhada no lugar; sem isso, o instalador apenas escreve linha após linha.
    $Live = try { $Interactive -and $Host.UI.SupportsVirtualTerminal } catch { $false }
    $Clock = [Diagnostics.Stopwatch]::StartNew()
    $Link = @{ Writer = $null }
    $Editor = @{ Since = $null } # de quando em diante o editor do Windhawk é fechado
    $Screen = @{ Footer = @(); Bar = $null; Notes = @(); Steps = [ordered]@{} }

    $Pulse = [char]0x00B7, [char]0x2022, [char]0x25CF, [char]0x2022
    $Check = [string][char]0x221A
    $Cross = [string][char]0x00D7
    $Dot = [string][char]0x25CF
    $Circle = [string][char]0x25CB
    $Sep = [string][char]0x00B7

    # O português e o inglês vão escritos em cada T; os outros idiomas são tabelas pelo texto em
    # inglês (sem distinguir maiúsculas). Sem a tradução, sai o inglês, e o tests/verificar.ps1
    # acusa. {0} e {1} marcam o que entra depois, com o -f.
    $Translations = @{
        es = @{
            'The macOS look for your Windows 11' = 'El aspecto de macOS en tu Windows 11'
            'compatible' = 'compatible'
            'already installed' = 'ya instalado'
            'free and open source' = 'gratis y de código abierto'
            'built on your computer' = 'preparado en tu equipo'
            'New look' = 'Nuevo aspecto'
            'Setup takes about 1 minute.' = 'La instalación tarda cerca de 1 minuto.'
            'Windows will ask for permission. That is expected: click {0}.' = 'Windows va a pedir permiso. Es normal: haz clic en {0}.'
            'Yes' = 'Sí'
            'Open source: github.com/skylinedg/MacUI' = 'Código abierto: github.com/skylinedg/MacUI'
            'Starting in {0} s' = 'Empieza en {0} s'
            'Enter starts now  {0}  Esc cancels' = 'Enter empieza ya  {0}  Esc cancela'
            'Windows key' = 'Tecla Windows'
            'Start menu' = 'menú Inicio'
            'Control Center' = 'Centro de control'
            'search' = 'búsqueda'
            'Mouse at bottom' = 'Ratón abajo'
            'shows the Dock' = 'muestra el Dock'
            'Done! MacUI is up and running.' = '¡Listo! MacUI ya está funcionando.'
            'To undo, open Windhawk and disable MacUI.' = 'Para deshacer, abre Windhawk y desactiva MacUI.'
            'This window closes in {0} s  {1}  any key keeps it open' = 'Esta ventana se cierra en {0} s  {1}  pulsa una tecla para dejarla'
            'Setup could not finish' = 'No se pudo terminar la instalación'
            'Need help? github.com/skylinedg/MacUI/issues' = '¿Necesitas ayuda? github.com/skylinedg/MacUI/issues'
            'installing...' = 'instalando...'
            'downloading...' = 'descargando...'
            'The Windhawk installer signature does not match.' = 'La firma del instalador de Windhawk no coincide.'
            'Portable Windhawk is not supported by this installer. See the manual installation in the README.' = 'Este instalador no admite Windhawk portátil. Mira la instalación manual en el README.'
            'Windhawk {0} is too old. Update to 1.7 or later and run again.' = 'Windhawk {0} es demasiado antiguo. Actualízalo a la versión 1.7 o posterior y vuelve a ejecutar.'
            'The mod source has no {0} block.' = 'El código del mod no tiene el bloque {0}.'
            'Setting ''{0}'' has a format the installer does not understand.' = 'La opción ''{0}'' tiene un formato que el instalador no entiende.'
            'No settings found in the mod.' = 'No se encontró ninguna opción en el mod.'
            'preparing... (under 1 minute)' = 'preparando... (menos de 1 minuto)'
            'MacUI did not compile ({0}). Details in {1}' = 'MacUI no se compiló ({0}). Detalles en {1}'
            'Old mod ''{0}'' disabled (MacUI replaces it)' = 'Mod antiguo ''{0}'' desactivado (MacUI lo sustituye)'
            'The MacUI file does not match the published one, so nothing was installed. Try again later.' = 'El archivo de MacUI no coincide con el publicado, y no se instaló nada. Inténtalo más tarde.'
            'version {0} installed' = 'versión {0} instalada'
            'Could not install Windhawk. Install it from https://windhawk.net and run the command again.' = 'No se pudo instalar Windhawk. Instálalo desde https://windhawk.net y vuelve a ejecutar el comando.'
            'installed' = 'instalado'
            'preparing...' = 'preparando...'
            'turning on...' = 'activando...'
            'on' = 'activado'
            'MacUI is installed but did not show up. Open Windhawk from the Start menu.' = 'MacUI está instalado, pero no apareció. Abre Windhawk desde el menú Inicio.'
            'The installer stopped before finishing. Run the command again.' = 'El instalador se detuvo antes de terminar. Vuelve a ejecutar el comando.'
            'In the Windows prompt that appeared, click {0}.' = 'En la ventana de Windows que apareció, haz clic en {0}.'
            'Without permission, nothing was installed.' = 'Sin el permiso, no se instaló nada.'
            'Run the command again whenever you like.' = 'Cuando quieras, vuelve a ejecutar el comando.'
            'You can keep using your computer.' = 'Puedes seguir usando el equipo.'
            'MacUI requires Windows 11 22H2 or later.' = 'MacUI requiere Windows 11 22H2 o posterior.'
            'Setup cancelled. Nothing was changed.' = 'Instalación cancelada. No se cambió nada.'
        }
    }
    function T($pt, $en) {
        if ($Language -eq 'pt') { return $pt }
        $texts = $Translations[$Language]
        if ($texts -and $texts.ContainsKey($en)) { $texts[$en] } else { $en }
    }

    # ---------------------------------------------------------------- tela

    function Paint($text, $rgb) {
        if (!$Live) { return $text }
        $e = [char]27
        "$e[38;2;${rgb}m$text$e[0m"
    }
    function Blue($text) { Paint $text '64;156;255' }
    function Green($text) { Paint $text '48;209;88' }
    function Red($text) { Paint $text '255;95;87' }
    function Gray($text) { Paint $text '142;142;147' }
    function Bold($text) {
        if (!$Live) { return $text }
        $e = [char]27
        "$e[1m$text$e[0m"
    }

    function Get-StepLine($step) {
        $mark = switch ($step.State) {
            'done' { Green $Check }
            'run' { Blue $Pulse[[int][Math]::Floor($Clock.ElapsedMilliseconds / 160) % 4] }
            'fail' { Red $Cross }
            default { Gray $Circle }
        }
        $name = $step.Name.PadRight(16)
        if ($step.State -eq 'wait') { $name = Gray $name }
        "$mark  $name$(Gray $step.Detail)"
    }

    function Get-Bar($part) {
        $filled = [int][Math]::Floor(40 * $part)
        "$(Blue ([string][char]0x2588 * $filled))$(Gray ([string][char]0x2591 * (40 - $filled))) $(Gray ('{0,3}%' -f [int][Math]::Floor(100 * $part)))"
    }

    # Redesenha a tela inteira por cima da anterior, sem piscar.
    function Write-Screen {
        if (!$Live) { return }
        $lines = @(
            ''
            "$(Red $Dot) $(Paint $Dot '254;188;46') $(Green $Dot)"
            ''
            (Bold 'MacUI')
            (Gray (T 'O visual do macOS no seu Windows 11' 'The macOS look for your Windows 11'))
            (Gray ([string][char]0x2500 * 58))
            ''
        )
        foreach ($step in $Screen.Steps.Values) { $lines += Get-StepLine $step }
        $lines += ''
        if ($null -ne $Screen.Bar) { $lines += (Get-Bar $Screen.Bar), '' }
        if ($Screen.Notes) { $lines += @($Screen.Notes | ForEach-Object { Gray $_ }) + '' }
        $lines += $Screen.Footer

        $e = [char]27
        $text = ($lines | ForEach-Object { "   $_$e[K" }) -join "`n"
        Write-Host "$e[H$text$e[J" -NoNewline
    }

    function Set-Footer([string[]]$lines) {
        $Screen.Footer = $lines
        if ($Live) { Write-Screen } else { $lines | ForEach-Object { Write-Host "   $_" } }
    }

    function Send-Message([string[]]$parts) {
        if (!$Link.Writer) { return }
        try { $Link.Writer.WriteLine(($parts | ForEach-Object { $_ -replace '[\t\r\n]+', ' ' }) -join "`t") }
        catch { $Link.Writer = $null } # a janela foi fechada: a instalação termina assim mesmo
    }

    # $state: wait, run, done ou fail. $part é o quanto da etapa já foi, de 0 a 1.
    function Set-Step($id, $state, $detail, [double]$part = -1) {
        if ($Pipe) { Send-Message 'S', $id, $state, $detail, "$part"; return }
        $step = $Screen.Steps[$id]
        $changed = $step.State -ne $state
        $step.State = $state
        $step.Detail = $detail
        if ($state -eq 'done') { $step.Part = 1 } elseif ($part -ge 0) { $step.Part = [Math]::Min(1.0, $part) }
        if ($null -ne $Screen.Bar) {
            $total = 0; $done = 0
            foreach ($s in $Screen.Steps.Values) { $total += $s.Weight; $done += $s.Weight * $s.Part }
            $Screen.Bar = [Math]::Max([double]$Screen.Bar, [double]($done / $total))
        }
        if ($Live) { Write-Screen }
        elseif ($changed -and $state -ne 'wait') { Write-Host "   $(Get-StepLine $step)" }
    }

    function Add-Note($text) {
        if ($Pipe) { Send-Message 'N', $text; return }
        $Screen.Notes += $text
        if ($Live) { Write-Screen } else { Write-Host "   $text" }
    }

    function New-Step($name, $state, $detail, $weight) {
        @{ Name = $name; State = $state; Detail = $detail; Weight = $weight; Part = 0 }
    }

    function Initialize-Screen($hasWindhawk) {
        $Screen.Steps['system'] = New-Step 'Windows 11' 'done' (T 'compatível' 'compatible') 0
        $Screen.Steps['windhawk'] = if ($hasWindhawk) {
            New-Step 'Windhawk' 'done' (T 'já instalado' 'already installed') 0
        } else {
            New-Step 'Windhawk' 'wait' (T 'gratuito e de código aberto' 'free and open source') 30
        }
        $Screen.Steps['mod'] = New-Step 'MacUI' 'wait' (T 'preparado no seu computador' 'built on your computer') 65
        $Screen.Steps['activate'] = New-Step (T 'Visual novo' 'New look') 'wait' '' 5
        if ($Interactive) { try { Clear-Host } catch { } }
        if (!$Live) {
            Write-Host "`n   MacUI - $(T 'o visual do macOS no seu Windows 11' 'the macOS look for your Windows 11')`n"
        }
    }

    function Clear-Keys { while ([Console]::KeyAvailable) { [void][Console]::ReadKey($true) } }

    # Contagem regressiva: ninguém precisa apertar nada, mas dá para ler e desistir.
    function Wait-Start {
        $notice = if (Test-Admin) {
            T 'A instalação leva cerca de 1 minuto.' 'Setup takes about 1 minute.'
        } else {
            (T 'O Windows vai pedir permissão. É esperado: clique em {0}.' `
               'Windows will ask for permission. That is expected: click {0}.') -f (Bold (T 'Sim' 'Yes'))
        }
        $source = Gray (T 'Código aberto: github.com/skylinedg/MacUI' 'Open source: github.com/skylinedg/MacUI')
        if (!$Interactive) { Set-Footer $notice, $source; return $true }
        try {
            Clear-Keys
            $timer = [Diagnostics.Stopwatch]::StartNew()
            $shown = 0
            while ($timer.Elapsed.TotalSeconds -lt 6) {
                $left = [int][Math]::Ceiling(6 - $timer.Elapsed.TotalSeconds)
                if ($left -ne $shown -and ($Live -or !$shown)) {
                    $shown = $left
                    Set-Footer $notice, $source, '', ("$(Bold ((T 'Começando em {0} s' 'Starting in {0} s') -f $left))    " +
                        (Gray ((T 'Enter começa já  {0}  Esc cancela' 'Enter starts now  {0}  Esc cancels') -f $Sep)))
                }
                if ([Console]::KeyAvailable) {
                    $key = [Console]::ReadKey($true).Key
                    if ($key -eq 'Enter') { break }
                    if ($key -eq 'Escape') { return $false }
                }
                Start-Sleep -Milliseconds 40
            }
        } catch { } # consoles sem leitura de tecla, como o ISE
        $true
    }

    function Show-Done {
        $Screen.Bar = $null
        $tips = @(
            @((T 'Tecla Windows' 'Windows key'), (T 'menu Iniciar' 'Start menu')),
            @('Win + A', (T 'Central de Controle' 'Control Center')),
            @('Win + S', (T 'busca' 'search')),
            @((T 'Mouse embaixo' 'Mouse at bottom'), (T 'mostra o Dock' 'shows the Dock'))
        )
        $lines = @((Green (Bold (T 'Pronto! O MacUI já está funcionando.' 'Done! MacUI is up and running.'))), '')
        $lines += @($tips | ForEach-Object { "$(Blue $_[0].PadRight(18))$($_[1])" })
        $lines += '', (Gray (T 'Para desfazer, abra o Windhawk e desative o MacUI.' 'To undo, open Windhawk and disable MacUI.'))

        if (!$Live) { Set-Footer $lines; return }
        try {
            Clear-Keys
            $timer = [Diagnostics.Stopwatch]::StartNew()
            $shown = 0
            while ($timer.Elapsed.TotalSeconds -lt 5) {
                $left = [int][Math]::Ceiling(5 - $timer.Elapsed.TotalSeconds)
                if ($left -ne $shown) {
                    $shown = $left
                    Set-Footer ($lines + '' + (Gray ((T 'Esta janela fecha sozinha em {0} s  {1}  qualquer tecla mantém aberta' `
                                                         'This window closes in {0} s  {1}  any key keeps it open') -f $left, $Sep)))
                }
                if ([Console]::KeyAvailable) {
                    Clear-Keys
                    Set-Footer $lines
                    return
                }
                Start-Sleep -Milliseconds 80
            }
        } catch {
            Set-Footer $lines
            return
        }
        $Host.SetShouldExit(0)
    }

    function Show-Failure($message) {
        foreach ($step in $Screen.Steps.Values) { if ($step.State -eq 'run') { $step.State = 'fail' } }
        $Screen.Bar = $null
        Set-Footer (Red (Bold (T 'Não foi possível concluir a instalação' 'Setup could not finish'))), '', $message, '',
            (Gray (T 'Precisa de ajuda? github.com/skylinedg/MacUI/issues' 'Need help? github.com/skylinedg/MacUI/issues'))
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

    # Fecha o editor do Windhawk que abrir durante a instalação (o instalador dele pode
    # fazer isso), para a pessoa não ficar com uma janela que não pediu.
    function Close-Editor {
        if (!$Editor.Since) { return }
        Get-Process VSCodium -ErrorAction SilentlyContinue |
            Where-Object { $_.Path -like '*\Windhawk\UI\*' -and $_.StartTime -ge $Editor.Since } |
            Stop-Process -Force -ErrorAction SilentlyContinue
    }

    # Repete $progress enquanto $finished não responder que terminou.
    function Wait-Step($id, $detail, [scriptblock]$finished, [scriptblock]$progress) {
        while (!(& $finished)) {
            Close-Editor
            Set-Step $id 'run' $detail $(if ($progress) { & $progress } else { -1 })
            Start-Sleep -Milliseconds 120
        }
    }

    # Inicia um programa sem janela, lendo a saída dele enquanto roda.
    function Start-Quietly($file, $arguments, $folder) {
        $info = New-Object Diagnostics.ProcessStartInfo $file, $arguments
        if ($folder) { $info.WorkingDirectory = $folder }
        $info.UseShellExecute = $false
        $info.CreateNoWindow = $true
        $info.RedirectStandardOutput = $true
        $info.RedirectStandardError = $true
        $process = [Diagnostics.Process]::Start($info)
        [pscustomobject]@{
            Process = $process
            Output  = $process.StandardOutput.ReadToEndAsync()
            Errors  = $process.StandardError.ReadToEndAsync()
        }
    }

    function Get-RunResult($run) {
        $run.Process.WaitForExit()
        [pscustomobject]@{ Code = $run.Process.ExitCode; Text = $run.Output.Result + $run.Errors.Result }
    }

    # Roda um programa sem mostrar a saída dele, só a animação.
    function Invoke-Quietly($file, $arguments, $folder, $id, $detail, [scriptblock]$progress) {
        $run = Start-Quietly $file $arguments $folder
        Wait-Step $id $detail { $run.Process.HasExited } $progress
        Get-RunResult $run
    }

    function Install-Windhawk {
        $label = T 'instalando...' 'installing...'
        $clock = [Diagnostics.Stopwatch]::StartNew()
        # Sem andamento real: a barra segue o tempo habitual.
        $progress = { [Math]::Min(0.95, $clock.Elapsed.TotalSeconds / 40) }
        $winget = Get-Command winget -ErrorAction SilentlyContinue
        if ($winget) {
            [void](Invoke-Quietly $winget.Source ('install --id RamenSoftware.Windhawk --exact --source winget --silent ' +
                '--accept-source-agreements --accept-package-agreements') $null 'windhawk' $label $progress)
            if (Find-WindhawkFolder) { return }
        }
        # Sem winget: baixa o instalador oficial e confere a assinatura antes de executar.
        $setup = Join-Path $env:TEMP "windhawk_setup_$([guid]::NewGuid().ToString('N')).exe"
        try {
            $download = (New-Object Net.WebClient).DownloadFileTaskAsync(
                'https://github.com/ramensoftware/windhawk/releases/latest/download/windhawk_setup.exe', $setup)
            Wait-Step 'windhawk' (T 'baixando...' 'downloading...') { $download.IsCompleted }
            $download.GetAwaiter().GetResult()
            $signature = Get-AuthenticodeSignature $setup
            if ($signature.Status -ne 'Valid' -or $signature.SignerCertificate.Subject -notmatch 'Michael Maltsev') {
                throw (T 'A assinatura do instalador do Windhawk não confere.' 'The Windhawk installer signature does not match.')
            }
            $process = Start-Process $setup -ArgumentList '/S', '/STANDARD' -PassThru
            Wait-Step 'windhawk' $label { $process.HasExited } $progress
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
            throw ((T 'O Windhawk {0} é antigo demais. Atualize para a versão 1.7 ou mais nova e rode de novo.' `
                    'Windhawk {0} is too old. Update to 1.7 or later and run again.') -f $version)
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
            throw ((T 'O código do mod não tem o bloco {0}.' 'The mod source has no {0} block.') -f $name)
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
                throw ((T "Opção '{0}' em um formato que o instalador não entende." "Setting '{0}' has a format the installer does not understand.") -f $name)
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

    # Quantas compilações cabem ao mesmo tempo. Cada uma usa até cerca de 1 GB de memória.
    function Get-BuildSlots {
        if ([Environment]::ProcessorCount -lt 4) { return 1 }
        $freeMB = try { (Get-CimInstance Win32_OperatingSystem).FreePhysicalMemory / 1024 } catch { 0 }
        [Math]::Max(1, [int][Math]::Floor(($freeMB - 512) / 1024))
    }

    # Compila como o editor do Windhawk, uma DLL por arquitetura, em uma pasta temporária.
    function Build-Mod($wh, $meta, $sourcePath, $folder, $dllName) {
        $targets = [ordered]@{ '32' = 'i686-w64-mingw32'; '64' = 'x86_64-w64-mingw32' }
        if (Get-Arm64) { $targets['arm64'] = 'aarch64-w64-mingw32' }
        $clang = Join-Path $wh.Compiler 'bin\clang++.exe'
        $label = T 'preparando... (menos de 1 minuto)' 'preparing... (under 1 minute)'
        $slots = Get-BuildSlots
        $waiting = [Collections.Queue]@($targets.Keys)
        $builds = @{}
        # O compilador não informa o andamento: a barra segue o tempo habitual de cada parte.
        $progress = {
            $sum = 0
            foreach ($b in $builds.Values) {
                $sum += if ($b.Run.Process.HasExited) { 1 } else { [Math]::Min(0.95, $b.Clock.Elapsed.TotalSeconds / 28) }
            }
            $sum / $targets.Count
        }
        try {
            while ($waiting.Count -or @($builds.Values | Where-Object { !$_.Checked }).Count) {
                while ($waiting.Count -and @($builds.Values | Where-Object { !$_.Checked }).Count -lt $slots) {
                    $arch = $waiting.Dequeue()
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
                    $builds[$arch] = @{
                        Dll     = $dll
                        Run     = Start-Quietly $clang $arguments $wh.Compiler
                        Clock   = [Diagnostics.Stopwatch]::StartNew()
                        Checked = $false
                    }
                }
                Wait-Step 'mod' $label {
                    @($builds.Values | Where-Object { !$_.Checked -and $_.Run.Process.HasExited }).Count
                } $progress
                foreach ($arch in @($builds.Keys)) {
                    $build = $builds[$arch]
                    if ($build.Checked -or !$build.Run.Process.HasExited) { continue }
                    $build.Checked = $true
                    $result = Get-RunResult $build.Run
                    if ($result.Code -ne 0 -or !(Test-Path $build.Dll)) {
                        $log = Join-Path $env:TEMP 'MacUI-erro.log'
                        [IO.File]::WriteAllText($log, $result.Text)
                        $name = if ($arch -eq 'arm64') { 'ARM64' } else { "$arch bits" }
                        throw ((T 'O MacUI não compilou ({0}). Detalhes em {1}' 'MacUI did not compile ({0}). Details in {1}') -f $name, $log)
                    }
                }
            }
        } finally {
            # Se uma parte falhou, as outras não têm mais utilidade.
            foreach ($build in $builds.Values) {
                if (!$build.Run.Process.HasExited) {
                    # Com /T, para incluir o processo que o clang abre para compilar.
                    [void](Invoke-Quietly "$env:SystemRoot\System32\taskkill.exe" "/T /F /PID $($build.Run.Process.Id)" $null 'mod' $label)
                }
            }
        }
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

    # As entradas que o Windows vai tratar no próximo reinício, como estão no registro.
    function Get-PendingRenames {
        $key = [Microsoft.Win32.Registry]::LocalMachine.OpenSubKey('SYSTEM\CurrentControlSet\Control\Session Manager')
        if (!$key) { return }
        foreach ($name in 'PendingFileRenameOperations', 'PendingFileRenameOperations2') { $key.GetValue($name) }
        $key.Close()
    }

    # Os arquivos citados nelas, sem o prefixo \??\ do registro.
    function Get-PendingFiles {
        foreach ($entry in @(Get-PendingRenames)) {
            if ($entry) { $entry -replace '^.*?\\\?\?\\', '' }
        }
    }

    # Pede ao Windows para apagar o arquivo no próximo reinício (MOVEFILE_DELAY_UNTIL_REBOOT).
    function Register-DeleteOnReboot($path) {
        if (!('MacUI.Files' -as [type])) {
            Add-Type -Namespace MacUI -Name Files -MemberDefinition '[DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)] public static extern bool MoveFileEx(string from, IntPtr to, int flags);'
        }
        [MacUI.Files]::MoveFileEx($path, [IntPtr]::Zero, 4)
    }

    # DLLs de instalações anteriores. A que está em uso não sai agora: o Windows a apaga no
    # próximo reinício. Só saem arquivos com o nome que as DLLs do MacUI têm.
    function Remove-OldDlls($folder, $current) {
        $pattern = "^$([regex]::Escape($ModId))_\d+(\.\d+){1,3}_\d{1,10}\.dll$"
        $old = Get-ChildItem -LiteralPath $folder | Where-Object {
            !$_.PSIsContainer -and $_.Name -match $pattern -and $_.Name -ne $current
        }
        foreach ($file in $old) {
            try {
                Remove-Item -LiteralPath $file.FullName -Force -ErrorAction Stop
            } catch {
                # Sem repetir o que já foi marcado. Se falhar, a próxima instalação tenta de novo.
                try {
                    if (@(Get-PendingFiles) -notcontains $file.FullName) { [void](Register-DeleteOnReboot $file.FullName) }
                } catch { }
            }
        }
    }

    # Um nome que não exista nem esteja marcado para sair no reinício: senão, o Windows
    # apagaria a DLL recém-instalada.
    function New-DllName($wh, $version) {
        $pending = @(try { Get-PendingFiles | ForEach-Object { ($_ -split '\\')[-1] } } catch { })
        do {
            $name = '{0}_{1}_{2}.dll' -f $ModId, $version, (Get-Random -Minimum 100000 -Maximum 999999)
            $used = @('32', '64', 'arm64' | Where-Object { Test-Path -LiteralPath (Join-Path $wh.AppData "Engine\Mods\$_\$name") })
        } while ($used.Count -or $pending -contains $name)
        $name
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

        foreach ($arch in $architectures) {
            Remove-OldDlls (Join-Path $wh.AppData "Engine\Mods\$arch") $dllName
        }

        foreach ($id in $OldModIds) {
            if (!(Test-ModInstalled $wh $id)) { continue }
            $key = Open-ModKey $wh $id
            if ($key.GetValue('Disabled') -ne 1) {
                $key.SetValue('Disabled', 1, 'DWord')
                Add-Note ((T "Mod antigo '{0}' desativado (o MacUI o substitui)" "Old mod '{0}' disabled (MacUI replaces it)") -f $id)
            }
            $key.Close()
        }
    }

    # Baixa a versão publicada e só segue se o arquivo for exatamente o que foi publicado.
    function Get-ModSource($path) {
        $download = (New-Object Net.WebClient).DownloadFileTaskAsync("$RepoRaw/v$ModVersion/macui.wh.cpp", $path)
        Wait-Step 'mod' (T 'baixando...' 'downloading...') { $download.IsCompleted }
        $download.GetAwaiter().GetResult()
        if ((Get-FileHash $path -Algorithm SHA256).Hash -ne $ModHash) {
            throw (T 'O arquivo do MacUI chegou diferente do publicado, e nada foi instalado. Tente de novo mais tarde.' `
                    'The MacUI file does not match the published one, so nothing was installed. Try again later.')
        }
    }

    function Install-Mod($wh, $work) {
        $sourcePath = Join-Path $work 'macui.wh.cpp'
        # Em um clone do repositório, usa o código que está ao lado do instalador.
        $local = if ($ScriptFile) { Join-Path (Split-Path $ScriptFile) 'macui.wh.cpp' }
        if ($local -and (Test-Path $local)) {
            Copy-Item $local $sourcePath
        } else {
            Get-ModSource $sourcePath
        }
        $source = [IO.File]::ReadAllText($sourcePath)
        $meta = Get-ModMetadata $source
        $defaults = Get-DefaultSettings $source
        $dllName = New-DllName $wh $meta.version
        $architectures = Build-Mod $wh $meta $sourcePath $work $dllName
        # O Windhawk sai antes de receber a versão nova. Rodando, ele recarregaria o mod no
        # meio do reinício, e a interface nasceria sem ele, o que abre o editor na tela.
        [void](Invoke-Quietly $wh.Exe '-exit -wait -timeout 20000' $null 'mod' (T 'instalando...' 'installing...'))
        try {
            Register-Mod $wh $meta $defaults $sourcePath $work $architectures $dllName
        } catch {
            Start-Process $wh.Exe -ArgumentList '-restart', '-tray-only'
            throw
        }
        Set-Step 'mod' 'done' ((T 'versão {0} instalada' 'version {0} installed') -f $meta.version)
    }

    # A instalação em si. Precisa de permissão de administrador.
    function Invoke-Setup {
        [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12

        $Editor.Since = Get-Date
        $folder = Find-WindhawkFolder
        if (!$folder) {
            Install-Windhawk
            $folder = Find-WindhawkFolder
            if (!$folder) {
                throw (T 'Não foi possível instalar o Windhawk. Instale por https://windhawk.net e rode o comando de novo.' `
                        'Could not install Windhawk. Install it from https://windhawk.net and run the command again.')
            }
            Set-Step 'windhawk' 'done' (T 'instalado' 'installed')
        }
        $wh = Get-WindhawkInfo $folder

        Set-Step 'mod' 'run' (T 'preparando...' 'preparing...')
        $work = Join-Path $env:TEMP "MacUI_$([guid]::NewGuid().ToString('N'))"
        [void](New-Item -ItemType Directory $work)
        try {
            Install-Mod $wh $work
        } finally {
            Remove-Item $work -Recurse -Force -ErrorAction SilentlyContinue
        }

        Set-Step 'activate' 'run' (T 'ligando...' 'turning on...')
        Start-Process $wh.Exe -ArgumentList '-restart', '-tray-only'
        $timer = [Diagnostics.Stopwatch]::StartNew()
        Wait-Step 'activate' (T 'ligando...' 'turning on...') { $timer.Elapsed.TotalSeconds -ge 5 }
    }

    function Test-Interface {
        [bool](Get-CimInstance Win32_Process -Filter "Name='windhawk.exe'" |
            Where-Object { $_.CommandLine -like "*-tool-mod*$ModId*" })
    }

    # O visual só muda se o processo da interface estiver de pé. Se ele não subir depois do
    # reinício, abrir o Windhawk de novo o inicia. Isso roda na janela visível, sem
    # administrador, para a interface (e o que ela abre) não ganhar essa permissão.
    function Confirm-Interface($exe) {
        foreach ($attempt in 1..4) {
            # Tempo de a interface entrar.
            $timer = [Diagnostics.Stopwatch]::StartNew()
            Wait-Step 'activate' (T 'ligando...' 'turning on...') { $timer.Elapsed.TotalSeconds -ge 3 }
            if (Test-Interface) { Set-Step 'activate' 'done' (T 'ligado' 'on'); return }
            # Com administrador, quem abre a interface é a bandeja do Windhawk: só espera.
            if (!(Test-Admin)) { Start-Process $exe -ArgumentList '-tray-only' }
        }
        throw (T 'O MacUI foi instalado, mas não apareceu. Abra o Windhawk pelo menu Iniciar.' `
                'MacUI is installed but did not show up. Open Windhawk from the Start menu.')
    }

    # Pede a permissão ao Windows e roda a instalação em um processo sem janela, mostrando o
    # andamento aqui. Devolve $false se a pessoa negar a permissão.
    function Invoke-Elevated {
        # Para rodar o arquivo local, o PowerShell precisa de permissão para executar scripts.
        if ($ScriptFile) {
            $policy = '-ExecutionPolicy Bypass '
            $run = "& '$($ScriptFile -replace "'", "''")'"
        } else {
            $policy = ''
            $run = "irm $RepoRaw/main/install.ps1 | iex"
        }
        $stopped = T 'O instalador parou antes de terminar. Rode o comando de novo.' `
                     'The installer stopped before finishing. Run the command again.'
        $name = "MacUI-$([guid]::NewGuid().ToString('N'))"
        $server = New-Object IO.Pipes.NamedPipeServerStream($name, [IO.Pipes.PipeDirection]::In, 1,
            [IO.Pipes.PipeTransmissionMode]::Byte, [IO.Pipes.PipeOptions]::Asynchronous, 1048576, 0)
        try {
            $connect = $server.BeginWaitForConnection($null, $null)
            Set-Footer ((T 'Na janela do Windows que apareceu, clique em {0}.' `
                           'In the Windows prompt that appeared, click {0}.') -f (Bold (T 'Sim' 'Yes')))
            try {
                $process = Start-Process powershell.exe -Verb RunAs -WindowStyle Hidden -PassThru `
                    -ArgumentList "-NoProfile $policy-Command `"`$global:MacUIPipe = '$name'; $run`""
            } catch {
                Set-Footer (T 'Sem a permissão, nada foi instalado.' 'Without permission, nothing was installed.'),
                    (T 'Quando quiser, rode o comando de novo.' 'Run the command again whenever you like.')
                return $false
            }

            $Screen.Bar = 0
            Set-Footer (Gray (T 'Pode continuar usando o computador.' 'You can keep using your computer.'))
            $timer = [Diagnostics.Stopwatch]::StartNew()
            while (!$connect.IsCompleted) {
                if ($process.HasExited -or $timer.Elapsed.TotalSeconds -gt 90) { throw $stopped }
                Write-Screen
                Start-Sleep -Milliseconds 100
            }
            $server.EndWaitForConnection($connect)

            $reader = New-Object IO.StreamReader($server, [Text.Encoding]::UTF8)
            $read = $reader.ReadLineAsync()
            while ($true) {
                while ($read.IsCompleted) {
                    if ($null -eq $read.Result) { throw $stopped }
                    $message = $read.Result -split "`t"
                    switch ($message[0]) {
                        'S' { Set-Step $message[1] $message[2] $message[3] ([double]$message[4]) }
                        'N' { Add-Note $message[1] }
                        'F' { throw $message[1] }
                        'OK' { return $true }
                    }
                    $read = $reader.ReadLineAsync()
                }
                Write-Screen
                Start-Sleep -Milliseconds 100
            }
        } finally {
            $server.Dispose()
        }
    }

    # A metade escondida: instala e conta o que está fazendo para a janela visível.
    function Invoke-Worker {
        $client = New-Object IO.Pipes.NamedPipeClientStream('.', $Pipe, [IO.Pipes.PipeDirection]::Out)
        try {
            $client.Connect(15000)
            $Link.Writer = New-Object IO.StreamWriter($client, (New-Object Text.UTF8Encoding $false))
            $Link.Writer.AutoFlush = $true
            try {
                Invoke-Setup
                Send-Message 'OK'
            } catch {
                Send-Message 'F', $_.Exception.Message
            }
        } finally {
            $client.Dispose()
        }
    }

    function Install-MacUI {
        if ([Environment]::OSVersion.Version.Build -lt 22621) {
            throw (T 'O MacUI requer o Windows 11 22H2 ou mais recente.' 'MacUI requires Windows 11 22H2 or later.')
        }
        $folder = Find-WindhawkFolder
        # Um Windhawk portátil ou antigo é avisado antes de pedir qualquer permissão.
        if ($folder) { [void](Get-WindhawkInfo $folder) }

        Initialize-Screen ([bool]$folder)
        if (!(Wait-Start)) {
            Set-Footer (T 'Instalação cancelada. Nada foi alterado.' 'Setup cancelled. Nothing was changed.')
            return
        }
        if (Test-Admin) {
            $Screen.Bar = 0
            Set-Footer (Gray (T 'Pode continuar usando o computador.' 'You can keep using your computer.'))
            Invoke-Setup
        } elseif (!(Invoke-Elevated)) {
            return
        }
        Confirm-Interface (Join-Path (Find-WindhawkFolder) 'windhawk.exe')
        Show-Done
    }

    if ($Pipe) { Invoke-Worker; return }
    try {
        if ($Interactive) { try { [Console]::CursorVisible = $false } catch { } }
        Install-MacUI
    } catch {
        Show-Failure $_.Exception.Message
    } finally {
        if ($Interactive) { try { [Console]::CursorVisible = $true } catch { } }
        if ($Live) { Write-Host }
    }
}
