# Confere o MacUI antes de publicar: partes, versões, hash e compilação.
#
#   powershell -ExecutionPolicy Bypass -File tests\verificar.ps1
#
# Usa as funções do próprio install.ps1, então testa o que roda no computador das pessoas.
# Precisa do Windhawk instalado; com -InstalarWindhawk, instala (é o que o GitHub faz).

param([switch]$InstalarWindhawk, [switch]$SemCompilar, [switch]$ExigirTag)

$ErrorActionPreference = 'Stop'
try { [Console]::OutputEncoding = New-Object Text.UTF8Encoding $false } catch { }
$root = Split-Path $PSScriptRoot
$utf8 = New-Object Text.UTF8Encoding $false
$failures = New-Object Collections.ArrayList

function Confirm-That($ok, $name, $hint) {
    if ($ok) { Write-Host "  ok      $name"; return }
    Write-Host "  FALHOU  $name" -ForegroundColor Red
    if ($hint) { Write-Host "          $hint" }
    [void]$failures.Add($name)
}

function Get-Sha256([byte[]]$bytes) {
    $sha = [Security.Cryptography.SHA256]::Create()
    -join ($sha.ComputeHash($bytes) | ForEach-Object { $_.ToString('x2') })
}

# Conteúdo exato de um arquivo em uma tag, sem o PowerShell mexer nos finais de linha.
function Get-TaggedFile($tag, $file) {
    $info = New-Object Diagnostics.ProcessStartInfo 'git', "cat-file blob `"refs/tags/${tag}:$file`""
    $info.WorkingDirectory = $root
    $info.UseShellExecute = $false
    $info.RedirectStandardOutput = $true
    $process = [Diagnostics.Process]::Start($info)
    $memory = New-Object IO.MemoryStream
    $process.StandardOutput.BaseStream.CopyTo($memory)
    $process.WaitForExit()
    if ($process.ExitCode) { throw "O git não leu $file na tag $tag." }
    , $memory.ToArray()
}

Write-Host 'Instalador'
$bytes = [IO.File]::ReadAllBytes("$root\install.ps1")
Confirm-That ($bytes[0] -ne 0xEF) 'install.ps1 sem BOM' 'Um BOM quebra o "irm | iex".'
$tokens = $errors = $null
$script = [Management.Automation.Language.Parser]::ParseInput($utf8.GetString($bytes), [ref]$tokens, [ref]$errors)
Confirm-That (!$errors.Count) 'install.ps1 sem erro de sintaxe' ($errors | Select-Object -First 1)
if ($errors.Count) { exit 1 }

# Carrega as funções e as constantes do instalador, sem rodá-lo.
foreach ($node in $script.FindAll({ $args[0] -is [Management.Automation.Language.FunctionDefinitionAst] }, $true)) {
    . ([scriptblock]::Create($node.Extent.Text))
}
foreach ($name in 'ModId', 'ModVersion', 'ModHash') {
    $node = $script.Find({
            $args[0] -is [Management.Automation.Language.AssignmentStatementAst] -and $args[0].Left.Extent.Text -eq "`$$name"
        }, $true)
    . ([scriptblock]::Create($node.Extent.Text))
}
$Portuguese = $true
$Editor = @{ Since = $null }
function Set-Step { }

Write-Host 'DLLs antigas'
# Em uma pasta de mentira, com o registro e o pedido ao Windows trocados: nada é marcado aqui.
$fake = Join-Path ([IO.Path]::GetTempPath()) "MacUI_$([guid]::NewGuid().ToString('N'))"
$mods = Join-Path $fake 'Engine\Mods\64'
[void](New-Item -ItemType Directory -Force $mods, (Join-Path $fake 'Engine\Mods\32'), (Join-Path $mods 'local@macui_2.3_123456.dll'))
$marked = New-Object Collections.ArrayList
$renames = New-Object Collections.ArrayList
function Get-PendingRenames { $renames }
function Register-DeleteOnReboot($path) {
    [void]$marked.Add($path)
    [void]$renames.Add("\??\$path")
    [void]$renames.Add('')
    $true
}
$current = 'local@macui_9.9_111111.dll'
$free = 'local@macui_2.4_414437.dll', 'LOCAL@MACUI_2.4.4_5.DLL'
$busy = 'local@macui_2.4.4_643632.dll'
$others = 'local@macui-shell_1.0_123456.dll', 'local@macui_2.4_414437.dll.bak', 'local@macuix_2.4_414437.dll', 'local@macui_antigo.dll',
    'local@macui_2.4_414437_copia.dll', 'outro-mod_1.0_123456.dll'
foreach ($name in @($free) + $busy + $current + $others) { [IO.File]::WriteAllText((Join-Path $mods $name), 'x') }
$held = [IO.File]::Open((Join-Path $mods $busy), 'Open', 'Read', 'Read')
try {
    Remove-OldDlls $mods $current
    $left = @(Get-ChildItem -LiteralPath $mods -Force | ForEach-Object Name)
    Confirm-That (!@($free | Where-Object { $left -contains $_ }).Count) 'as que não estão em uso saem na hora'
    Confirm-That (!@(@($others) + $current + $busy + 'local@macui_2.3_123456.dll' | Where-Object { $left -notcontains $_ }).Count) `
        'a atual, outros arquivos e pastas ficam'
    Confirm-That ($marked.Count -eq 1 -and $marked[0] -eq (Join-Path $mods $busy)) 'a que está em uso fica marcada para o reinício'
    Remove-OldDlls $mods $current
    Confirm-That ($marked.Count -eq 1) 'instalar de novo não marca a mesma DLL outra vez'

    # Entradas como as que o Windows e outros programas deixam, que têm de ser entendidas.
    $renames.Clear()
    $renames.AddRange(@('\??\C:\a\um.dll', '', '*1\??\C:\b\dois.dll', '!\??\C:\c\tres.dll'))
    Confirm-That ((@(Get-PendingFiles) -join '|') -eq 'C:\a\um.dll|C:\b\dois.dll|C:\c\tres.dll') 'as entradas do registro são lidas sem o prefixo'

    # Um nome já usado em outra arquitetura ou marcado para sair não é repetido.
    $renames.Clear()
    $renames.AddRange(@("\??\$fake\Engine\Mods\32\local@macui_9.9_222222.dll", ''))
    $draws = New-Object Collections.Queue
    111111, 222222, 333333 | ForEach-Object { $draws.Enqueue($_) }
    function Get-Random { $draws.Dequeue() }
    $name = New-DllName @{ AppData = $fake } '9.9'
    Remove-Item function:Get-Random
    Confirm-That ($name -eq 'local@macui_9.9_333333.dll') 'a DLL nova não usa um nome ocupado ou marcado' "Veio $name"
} finally {
    $held.Close()
    Remove-Item -LiteralPath $fake -Recurse -Force -ErrorAction SilentlyContinue
}

Write-Host 'Partes'
& "$root\src\juntar.ps1" -Conferir
Confirm-That ($LASTEXITCODE -eq 0) 'macui.wh.cpp corresponde às partes de src\' 'Rode src\juntar.ps1 e confira o git diff.'

Write-Host 'Versão'
$source = [IO.File]::ReadAllText("$root\macui.wh.cpp")
$meta = Get-ModMetadata $source
$readme = [IO.File]::ReadAllText("$root\README.md")
Confirm-That ($readme.Contains("alt=`"Versão $ModVersion`"") -and $readme.Contains("-$ModVersion-2ea44f")) "README mostra a versão $ModVersion"
Confirm-That ([version]$meta.version -ge [version]$ModVersion) "código ($($meta.version)) não é mais antigo que o instalador ($ModVersion)"

$tag = "v$ModVersion"
if (& git -C $root tag -l $tag) {
    $hash = Get-Sha256 (Get-TaggedFile $tag 'macui.wh.cpp')
    Confirm-That ($hash -eq $ModHash) "hash do instalador confere com a tag $tag" "O da tag é $hash"
} else {
    # Versão ainda não publicada: vale o arquivo daqui, com os finais de linha que o GitHub entrega.
    if ($ExigirTag) { Confirm-That $false "tag $tag publicada" 'O instalador aponta para uma versão que não existe.' }
    else { Write-Host "  aviso   a tag $tag ainda não existe: publique-a antes de o main receber isto" }
    $hash = Get-Sha256 ($utf8.GetBytes($source.Replace("`r`n", "`n")))
    Confirm-That ($meta.version -eq $ModVersion) 'código e instalador na mesma versão'
    Confirm-That ($hash -eq $ModHash) 'hash do instalador confere com o código' "Use em `$ModHash: $hash"
}

Write-Host 'Opções'
$defaults = Get-DefaultSettings $source
Confirm-That ($defaults.Count -gt 10) "$($defaults.Count) opções lidas pelo instalador"

if (!$SemCompilar) {
    Write-Host 'Compilação'
    if ($InstalarWindhawk -and !(Find-WindhawkFolder)) {
        [Net.ServicePointManager]::SecurityProtocol = [Net.ServicePointManager]::SecurityProtocol -bor [Net.SecurityProtocolType]::Tls12
        Install-Windhawk
    }
    $folder = Find-WindhawkFolder
    if (!$folder) { throw 'O Windhawk não está instalado. Use -InstalarWindhawk para instalar.' }
    $wh = Get-WindhawkInfo $folder
    function Get-Arm64 { $true } # confere as três arquiteturas em qualquer computador
    $work = Join-Path ([IO.Path]::GetTempPath()) "MacUI_$([guid]::NewGuid().ToString('N'))"
    [void](New-Item -ItemType Directory $work)
    try {
        [IO.File]::WriteAllText("$work\macui.wh.cpp", $source, $utf8)
        $clock = [Diagnostics.Stopwatch]::StartNew()
        $built = Build-Mod $wh $meta "$work\macui.wh.cpp" $work 'teste.dll'
        Confirm-That ($built.Count -eq 3) ('{0} em {1:0} s' -f ($built -join ', '), $clock.Elapsed.TotalSeconds)
    } catch {
        $log = Join-Path $env:TEMP 'MacUI-erro.log'
        if (Test-Path $log) { Get-Content $log -TotalCount 40 | ForEach-Object { Write-Host "          $_" } }
        Confirm-That $false $_.Exception.Message
    } finally {
        Remove-Item $work -Recurse -Force -ErrorAction SilentlyContinue
    }
}

if ($failures.Count) { Write-Host "`n$($failures.Count) falha(s)." -ForegroundColor Red; exit 1 }
Write-Host "`nTudo certo."
