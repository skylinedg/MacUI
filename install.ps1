# MacUI - instalador
# Instala o Windhawk (se ainda não houver) e o mod MacUI. Rodar de novo atualiza o mod.
#
#   irm https://raw.githubusercontent.com/skylinedg/MacUI/main/install.ps1 | iex
#
# Licença MIT.

& {
    $ErrorActionPreference = 'Stop'

    $RepoRaw = 'https://raw.githubusercontent.com/skylinedg/MacUI/main'
    $ModId = 'local@macui'
    $OldModIds = 'local@macui-shell', 'local@macui-windows'
    $Portuguese = (Get-UICulture).TwoLetterISOLanguageName -eq 'pt'

    function T($pt, $en) { if ($Portuguese) { $pt } else { $en } }
    function Step($pt, $en) { Write-Host "==> $(T $pt $en)" -ForegroundColor Cyan }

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
        Step 'Instalando o Windhawk' 'Installing Windhawk'
        if (Get-Command winget -ErrorAction SilentlyContinue) {
            winget install --id RamenSoftware.Windhawk --exact --source winget --silent `
                --accept-source-agreements --accept-package-agreements | Out-Host
            if (Find-WindhawkFolder) { return }
        }
        # Sem winget: baixa o instalador oficial e confere a assinatura antes de executar.
        $setup = Join-Path $env:TEMP "windhawk_setup_$([guid]::NewGuid().ToString('N')).exe"
        (New-Object Net.WebClient).DownloadFile(
            'https://github.com/ramensoftware/windhawk/releases/latest/download/windhawk_setup.exe', $setup)
        try {
            $signature = Get-AuthenticodeSignature $setup
            if ($signature.Status -ne 'Valid' -or $signature.SignerCertificate.Subject -notmatch 'Michael Maltsev') {
                throw (T 'A assinatura do instalador do Windhawk não confere.' 'The Windhawk installer signature does not match.')
            }
            Start-Process $setup -ArgumentList '/S' -Wait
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
        foreach ($arch in $targets.Keys) {
            Step "Compilando o MacUI $($meta.version) ($arch bits), aguarde" "Compiling MacUI $($meta.version) ($arch-bit), please wait"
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
            $info = New-Object Diagnostics.ProcessStartInfo $clang, $arguments
            $info.WorkingDirectory = $wh.Compiler
            $info.UseShellExecute = $false
            $info.RedirectStandardError = $true
            $process = [Diagnostics.Process]::Start($info)
            $errors = $process.StandardError.ReadToEnd()
            $process.WaitForExit()
            if ($process.ExitCode -ne 0 -or !(Test-Path $dll)) {
                Write-Host $errors
                throw (T "A compilação para $arch bits falhou." "Compilation for $arch-bit failed.")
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
                Write-Host (T "    O mod antigo '$id' foi desativado; o MacUI o substitui." "    The old mod '$id' was disabled; MacUI replaces it.")
            }
            $key.Close()
        }
    }

    function Install-Mod($wh, $work) {
        $sourcePath = Join-Path $work 'macui.wh.cpp'
        # Em um clone do repositório, usa o código que está ao lado do instalador.
        $local = if ($PSScriptRoot) { Join-Path $PSScriptRoot 'macui.wh.cpp' }
        if ($local -and (Test-Path $local)) {
            Copy-Item $local $sourcePath
        } else {
            Step 'Baixando o MacUI' 'Downloading MacUI'
            (New-Object Net.WebClient).DownloadFile("$RepoRaw/macui.wh.cpp", $sourcePath)
        }
        $source = [IO.File]::ReadAllText($sourcePath)
        $meta = Get-ModMetadata $source
        $defaults = Get-DefaultSettings $source
        $dllName = '{0}_{1}_{2}.dll' -f $ModId, $meta.version, (Get-Random -Minimum 100000 -Maximum 999999)
        $architectures = Build-Mod $wh $meta $sourcePath $work $dllName
        Step 'Registrando o mod no Windhawk' 'Registering the mod in Windhawk'
        Register-Mod $wh $meta $defaults $sourcePath $work $architectures $dllName
    }

    function Install-MacUI {
        if ([Environment]::OSVersion.Version.Build -lt 22621) {
            throw (T 'O MacUI requer o Windows 11 22H2 ou mais recente.' 'MacUI requires Windows 11 22H2 or later.')
        }
        if (!(Test-Admin)) {
            Step 'Pedindo permissão de administrador; a instalação continua em uma nova janela' `
                'Asking for administrator permission; setup continues in a new window'
            $command = if ($PSCommandPath) { "-File `"$PSCommandPath`"" } else { "-Command `"irm $RepoRaw/install.ps1 | iex`"" }
            Start-Process powershell.exe -Verb RunAs -ArgumentList "-NoProfile -NoExit -ExecutionPolicy Bypass $command"
            return
        }
        [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12

        $folder = Find-WindhawkFolder
        if (!$folder) {
            Install-Windhawk
            $folder = Find-WindhawkFolder
            if (!$folder) {
                throw (T 'Não foi possível instalar o Windhawk. Instale por https://windhawk.net e rode o comando de novo.' `
                        'Could not install Windhawk. Install it from https://windhawk.net and run the command again.')
            }
        }
        $wh = Get-WindhawkInfo $folder

        $work = Join-Path $env:TEMP "MacUI_$([guid]::NewGuid().ToString('N'))"
        [void](New-Item -ItemType Directory $work)
        try {
            Install-Mod $wh $work
        } finally {
            Remove-Item $work -Recurse -Force -ErrorAction SilentlyContinue
        }

        Step 'Reiniciando o Windhawk' 'Restarting Windhawk'
        Start-Process $wh.Exe -ArgumentList '-restart', '-tray-only'
        Write-Host ''
        Write-Host (T 'Pronto! O MacUI está instalado. Para desfazer, desative o mod no Windhawk.' `
                'Done! MacUI is installed. To undo it, disable the mod in Windhawk.') -ForegroundColor Green
    }

    try {
        Install-MacUI
    } catch {
        Write-Host ''
        Write-Host "$(T 'Erro' 'Error'): $($_.Exception.Message)" -ForegroundColor Red
    }
}
