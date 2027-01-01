# O Windhawk exige o mod em um arquivo só: o macui.wh.cpp é a junção das partes desta pasta.
#
#   powershell -ExecutionPolicy Bypass -File src\juntar.ps1             gera o macui.wh.cpp
#   powershell -ExecutionPolicy Bypass -File src\juntar.ps1 -Conferir   só confere se ele está em dia
#
# As partes são os arquivos NNN_nome.cpp, juntados na ordem do número, com uma linha em branco
# entre elas. Edite as partes, nunca o arquivo gerado. Detalhes no README desta pasta de testes
# (tests\README.md).

param([switch]$Conferir)

$ErrorActionPreference = 'Stop'
try { [Console]::OutputEncoding = New-Object Text.UTF8Encoding $false } catch { }
$alvo = Join-Path (Split-Path $PSScriptRoot) 'macui.wh.cpp'
$utf8 = New-Object Text.UTF8Encoding $false

# O disco sincronizado cria cópias "Name clash": um arquivo a mais aqui é um erro, e não
# uma parte a mais do mod.
$arquivos = @(Get-ChildItem -LiteralPath $PSScriptRoot -Force | Where-Object Name -ne 'juntar.ps1')
$estranhos = @($arquivos | Where-Object { $_.PSIsContainer -or $_.Name -cnotmatch '^\d{3}_[a-z0-9_]+\.cpp$' })
if ($estranhos.Count) {
    Write-Host "Há o que não é parte do mod em ${PSScriptRoot}:" -ForegroundColor Red
    $estranhos | ForEach-Object { Write-Host "  $($_.Name)" }
    Write-Host 'Uma parte se chama NNN_nome.cpp (só minúsculas sem acento, números e _).'
    exit 1
}
$partes = @($arquivos | Sort-Object Name)
if (!$partes.Count) { Write-Host 'Nenhuma parte encontrada.' -ForegroundColor Red; exit 1 }

# Finais de linha LF, que é como o GitHub entrega o arquivo e como o hash do instalador é feito.
$textos = @($partes | ForEach-Object { [IO.File]::ReadAllText($_.FullName, $utf8).Replace("`r`n", "`n").TrimEnd("`n") })
$texto = ($textos -join "`n`n") + "`n"
$atual = if (Test-Path -LiteralPath $alvo) { [IO.File]::ReadAllText($alvo, $utf8).Replace("`r`n", "`n") } else { '' }

if ($atual -ceq $texto) {
    if (!$Conferir) { Write-Host "macui.wh.cpp já está em dia ($($partes.Count) partes)." }
    exit 0
}
if (!$Conferir) {
    [IO.File]::WriteAllText($alvo, $texto, $utf8)
    Write-Host "macui.wh.cpp gerado de $($partes.Count) partes."
    exit 0
}

# Diz onde está a primeira diferença, na parte e na linha, para achar o que foi mudado.
$novas = $texto.Split("`n")
$velhas = $atual.Split("`n")
$i = 0
while ($i -lt $novas.Count -and $i -lt $velhas.Count -and $novas[$i] -ceq $velhas[$i]) { $i++ }
$inicio = 0
for ($p = 0; $p -lt $partes.Count; $p++) {
    $linhas = $textos[$p].Split("`n").Count + 1
    if ($i -lt $inicio + $linhas -or $p -eq $partes.Count - 1) { break }
    $inicio += $linhas
}
Write-Host 'O macui.wh.cpp não corresponde às partes de src\.' -ForegroundColor Red
Write-Host "Primeira diferença: linha $($i + 1) do macui.wh.cpp; linha $($i - $inicio + 1) de src\$($partes[$p].Name)."
Write-Host 'Se a mudança está nas partes, rode src\juntar.ps1. Se foi feita direto no arquivo gerado,'
Write-Host 'leve-a para a parte antes, porque juntar de novo a apaga.'
exit 1
