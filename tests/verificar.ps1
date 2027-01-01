# Confere o MacUI antes de publicar: partes, versões, hash, traduções e compilação.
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
$Language = 'pt'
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

Write-Host 'Idiomas'
# O português e o inglês vão em cada texto; cada outro idioma tem de traduzir tudo: a tabela do
# mod (src\025_idiomas.cpp), as opções no Windhawk e as mensagens do instalador.
$known = @{ LANG_SPANISH = @{ Options = 'es-ES'; Installer = 'es' } }

# As chamadas cujo texto não está na própria linha: cada uma é conferida de outro jeito abaixo.
$indirect = 'Tr(pt, dayFirst)', 'Tr(from->pt, from->en)', 'Tr(to->pt, to->en)', 'Tr(PCWSTR pt, PCWSTR en)'
$literal = 'L"(?:[^"\\\n]|\\.)*"'
$literals = "(?:$literal\s*)+"
function Join-Literals($text) { -join ([regex]::Matches($text, $literal) | ForEach-Object { $_.Value.Substring(2, $_.Value.Length - 3) }) }
$unix = $source.Replace("`r`n", "`n")
# Sem os comentários, sem confundir o // de um endereço dentro de um texto.
$code = [regex]::Replace($unix, '(?<keep>L?"(?:[^"\\\n]|\\.)*"|L?''(?:[^''\\\n]|\\.)+'')|//[^\n]*', '${keep}')

$pairs = New-Object Collections.ArrayList
$unknown = @()
$pattern = [regex]"\GTr\(\s*($literals),\s*($literals)\)"
foreach ($call in [regex]::Matches($code, '\bTr\(')) {
    $m = $pattern.Match($code, $call.Index)
    if ($m.Success) { [void]$pairs.Add(@{ Pt = (Join-Literals $m.Groups[1].Value); En = (Join-Literals $m.Groups[2].Value) }) }
    else {
        $rest = $code.Substring($call.Index, [Math]::Min(60, $code.Length - $call.Index))
        if (!@($indirect | Where-Object { $rest.StartsWith($_) }).Count) { $unknown += $rest.Split("`n")[0] }
    }
}
Confirm-That (!$unknown.Count) 'todo Tr leva os dois textos escritos nele' ($unknown -join '; ')
# Datas: o formato dos outros idiomas parte do último. Unidades: só as que são palavras.
foreach ($m in [regex]::Matches($code, "DateText\([^;]*?, ($literals), ($literals), ($literals)\)")) {
    [void]$pairs.Add(@{ Pt = (Join-Literals $m.Groups[1].Value); En = (Join-Literals $m.Groups[3].Value) })
}
foreach ($m in [regex]::Matches($code, "(?m)^\s*\{\d, [^{}\n]*?, ($literal), ($literal), L`"[^`"\n]*\|")) {
    $pt = Join-Literals $m.Groups[1].Value
    $en = Join-Literals $m.Groups[2].Value
    if ($pt -cne $en) { [void]$pairs.Add(@{ Pt = $pt; En = $en }) }
}

# O que uma tradução não pode perder: {0}, tabulações e espaços nas pontas.
function Get-Markers($text) { ([regex]::Matches($text, '\{\d\}|\\t|^ +| +$') | ForEach-Object Value | Sort-Object) -join ',' }

$languages = [regex]::Matches($code, '\{(LANG_\w+), (k\w+), std::size\(k\w+\),')
Confirm-That ($languages.Count) 'há pelo menos um idioma além do português e do inglês'
foreach ($language in $languages) {
    $id = $language.Groups[1].Value
    $info = $known[$id]
    if (!$info) { Confirm-That $false "$id conhecido pela verificação" 'Acrescente-o em $known, no verificar.ps1.'; continue }
    $name = $info.Installer
    $culture = $info.Options

    $body = [regex]::Match($code, "(?s)static const Translation $($language.Groups[2].Value)\[\] = \{(.*?)\n\};").Groups[1].Value
    $table = New-Object Collections.Hashtable # distingue maiúsculas
    foreach ($m in [regex]::Matches($body, "\{\s*($literal),\s*($literals)(?:,\s*($literal)\s*)?\}")) {
        $en = Join-Literals $m.Groups[1].Value
        $pt = if ($m.Groups[3].Success) { Join-Literals $m.Groups[3].Value }
        $table["$en`t|$pt"] = Join-Literals $m.Groups[2].Value
    }
    $used = New-Object Collections.Hashtable
    $missing = @()
    $broken = @()
    foreach ($pair in $pairs) {
        $key = "$($pair.En)`t|$($pair.Pt)"
        if (!$table.ContainsKey($key)) { $key = "$($pair.En)`t|" }
        if (!$table.ContainsKey($key)) { $missing += "`"$($pair.En)`""; continue }
        $used[$key] = $true
        # Um {0} na frente pode mudar de lugar conforme o idioma; os demais sinais, não.
        if ((Get-Markers $pair.En) -cne (Get-Markers $table[$key])) { $broken += "`"$($pair.En)`"" }
    }
    $missing = @($missing | Sort-Object -Unique)
    Confirm-That (!$missing.Count) "$name`: os textos do mod têm tradução ($($pairs.Count) usos)" ($missing -join ', ')
    $extra = @($table.Keys | Where-Object { !$used[$_] } | ForEach-Object { "`"$(($_ -split "`t")[0])`"" })
    Confirm-That (!$extra.Count) "$name`: nenhuma tradução sobrando" ($extra -join ', ')
    Confirm-That (!$broken.Count) "$name`: {0}, tabulações e espaços das pontas mantidos" ($broken -join ', ')

    $block = [regex]::Match($unix, '(?s)==WindhawkModSettings==\n/\*\n(.*?)\*/').Groups[1].Value
    $untranslated = @()
    foreach ($setting in [regex]::Split($block, '(?m)^(?=- )') | Where-Object { $_.Trim() }) {
        $key = [regex]::Match($setting, '^- (\w+):').Groups[1].Value
        foreach ($field in [regex]::Matches($setting, '(?m)^  \$(\w+):pt-BR:')) {
            $kind = $field.Groups[1].Value
            if ($setting -notmatch "(?m)^  \`$${kind}:${culture}:") { $untranslated += "$key (`$$kind)" }
        }
        # As listas de escolhas têm de ter as mesmas chaves.
        $lists = @{}
        foreach ($m in [regex]::Matches($setting, '(?m)^  \$options(:[\w-]+)?:\n((?:  - .*\n?)+)')) {
            $lists[$m.Groups[1].Value] = ([regex]::Matches($m.Groups[2].Value, '(?m)^  - ([^:]+):') | ForEach-Object { $_.Groups[1].Value }) -join ','
        }
        if ($lists.Count -and $lists[":$culture"] -cne $lists['']) { $untranslated += "$key (escolhas)" }
    }
    Confirm-That (!$untranslated.Count) "$name`: opções do mod no Windhawk traduzidas" ($untranslated -join ', ')
    Confirm-That ($unix -match "(?m)^// @description:$culture ") "$name`: descrição do mod traduzida"

    # Instalador: todo T tem o seu par na tabela, e o que muda entra por {0}, com o -f.
    $node = $script.Find({
            $args[0] -is [Management.Automation.Language.AssignmentStatementAst] -and $args[0].Left.Extent.Text -eq '$Translations'
        }, $true)
    . ([scriptblock]::Create($node.Extent.Text))
    $texts = $Translations[$name]
    $calls = @($script.FindAll({ $args[0] -is [Management.Automation.Language.CommandAst] -and $args[0].GetCommandName() -ceq 'T' }, $true))
    $missing = @()
    $english = @{}
    foreach ($call in $calls) {
        $en = $call.CommandElements[2]
        if ($en -isnot [Management.Automation.Language.StringConstantExpressionAst]) { $missing += $en.Extent.Text; continue }
        $english[$en.Value] = $true
        if (!$texts.ContainsKey($en.Value) -or (Get-Markers $en.Value) -cne (Get-Markers $texts[$en.Value])) { $missing += "`"$($en.Value)`"" }
    }
    Confirm-That (!$missing.Count) "$name`: as $($calls.Count) mensagens do instalador têm tradução" (@($missing | Sort-Object -Unique) -join ', ')
    $extra = @($texts.Keys | Where-Object { !$english[$_] })
    Confirm-That (!$extra.Count) "$name`: nenhuma mensagem sobrando no instalador" ($extra -join ', ')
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
