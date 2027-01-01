# Testa o MacUI sem instalar nada: casos sobre as funções do mod, imagens das telas
# comparadas com as referências e um teste de uso, em 32 e 64 bits.
#
#   powershell -ExecutionPolicy Bypass -File tests\testar.ps1
#
#   -So casos,imagens,uso   só estas partes
#   -Arquiteturas 32        só uma arquitetura
#   -Atualizar              grava as imagens geradas como referência (confira-as antes)
#   -Saida <pasta>          onde ficam os programas, imagens e diferenças (padrão: %TEMP%)
#
# Precisa do Windhawk instalado, pelo compilador dele. Veja o README desta pasta.

param(
    [ValidateSet('casos', 'imagens', 'uso')][string[]]$So = @('casos', 'imagens', 'uso'),
    [ValidateSet('32', '64')][string[]]$Arquiteturas = @('32', '64'),
    [switch]$Atualizar,
    [string]$Saida = (Join-Path ([IO.Path]::GetTempPath()) 'macui-testes')
)

$ErrorActionPreference = 'Stop'
try { [Console]::OutputEncoding = New-Object Text.UTF8Encoding $false } catch { }
$root = Split-Path $PSScriptRoot
$mod = Join-Path $root 'macui.wh.cpp'
# Fora da pasta do projeto, que pode estar em um disco sincronizado.
$saida = [IO.Path]::GetFullPath($Saida)
$referencia = Join-Path $PSScriptRoot 'referencia'
$utf8 = New-Object Text.UTF8Encoding $false
$falhas = New-Object Collections.ArrayList
$total = [Diagnostics.Stopwatch]::StartNew()

# O Windhawk é encontrado pelas funções do próprio instalador, sem rodá-lo.
$tokens = $errors = $null
$script = [Management.Automation.Language.Parser]::ParseFile("$root\install.ps1", [ref]$tokens, [ref]$errors)
foreach ($node in $script.FindAll({ $args[0] -is [Management.Automation.Language.FunctionDefinitionAst] }, $true)) {
    . ([scriptblock]::Create($node.Extent.Text))
}
$Language = 'pt'
$pasta = Find-WindhawkFolder
if (!$pasta) { throw 'O Windhawk não está instalado; o teste usa o compilador dele.' }
$compilador = (Get-WindhawkInfo $pasta).Compiler
$clang = Join-Path $compilador 'bin\clang++.exe'
# O que se testa é o arquivo gerado: ele precisa estar em dia com as partes.
& "$root\src\juntar.ps1" -Conferir
if ($LASTEXITCODE -ne 0) { exit 1 }
$meta = Get-ModMetadata ([IO.File]::ReadAllText($mod))

# Inicia um programa sem janela, guardando o que ele escrever.
function Start-Teste($programa, $argumentos) {
    $info = New-Object Diagnostics.ProcessStartInfo $programa, $argumentos
    $info.UseShellExecute = $false
    $info.CreateNoWindow = $true
    $info.RedirectStandardOutput = $true
    $info.RedirectStandardError = $true
    $info.StandardOutputEncoding = $info.StandardErrorEncoding = $utf8
    $p = [Diagnostics.Process]::Start($info)
    [pscustomobject]@{ Processo = $p; Saida = $p.StandardOutput.ReadToEndAsync(); Erros = $p.StandardError.ReadToEndAsync() }
}

# Espera, mostra o que foi escrito e devolve o código de saída.
function Wait-Teste($teste) {
    $teste.Processo.WaitForExit()
    foreach ($texto in $teste.Saida.Result, $teste.Erros.Result) {
        if ($texto.Trim()) { Write-Host $texto.TrimEnd() }
    }
    $teste.Processo.ExitCode
}

function Add-Falha($nome) {
    [void]$falhas.Add($nome)
    Write-Host "  FALHOU: $nome" -ForegroundColor Red
}

Write-Host 'Compilação'
$alvos = @{ '32' = 'i686-w64-mingw32'; '64' = 'x86_64-w64-mingw32' }
$build = Join-Path $saida 'build'
[void](New-Item -ItemType Directory -Force $build)
$relogio = [Diagnostics.Stopwatch]::StartNew()
$compilando = @{}
foreach ($arq in $Arquiteturas) {
    $exe = Join-Path $build "testes$arq.exe"
    Remove-Item $exe -ErrorAction SilentlyContinue
    $argumentos = @(
        '-std=c++23 -O1 -static -municode -w -DUNICODE -D_UNICODE'
        '-DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -D_WIN32_IE=0x0A00 -DNTDDI_VERSION=0x0A000008'
        '-D__USE_MINGW_ANSI_STDIO=0 -DWH_MOD -DWH_EDITING'
        "-DWH_MOD_ID=L\`"macui\`" -DWH_MOD_VERSION=L\`"$($meta.version)\`""
        "-target $($alvos[$arq]) `"$PSScriptRoot\principal.cpp`" -o `"$exe`""
        $meta.compilerOptions
        '-lwindowscodecs -lpsapi'
    ) -join ' '
    $compilando[$arq] = @{ Teste = Start-Teste $clang $argumentos; Exe = $exe }
}
foreach ($arq in $Arquiteturas) {
    $c = $compilando[$arq]
    if ((Wait-Teste $c.Teste) -ne 0 -or !(Test-Path $c.Exe)) {
        Add-Falha "compilação $arq bits"
    } else {
        Write-Host ('  ok      {0} bits ({1:0} s)' -f $arq, $relogio.Elapsed.TotalSeconds)
    }
}
if ($falhas.Count) { exit 1 }

if ($So -contains 'casos') {
    Write-Host 'Casos'
    foreach ($arq in $Arquiteturas) {
        foreach ($idioma in 'pt', 'en', 'es') {
            Write-Host "  $arq bits, $idioma"
            $env:MACUI_IDIOMA = $idioma
            $codigo = Wait-Teste (Start-Teste $compilando[$arq].Exe "casos `"$mod`"")
            if ($codigo -ne 0) { Add-Falha "casos $arq bits, $idioma (código $codigo)" }
        }
    }
    Remove-Item Env:\MACUI_IDIOMA -ErrorAction SilentlyContinue
}

if ($So -contains 'imagens') {
    Write-Host 'Imagens'
    $telas = @{ '1366x768-100' = '1366x768@96'; '2560x1600-150' = '2560x1600@144' }
    # A 32 bits é a que roda de verdade (o windhawk.exe é de 32 bits): é ela que grava
    # as referências. A de 64 bits tem de desenhar o mesmo.
    foreach ($arq in $Arquiteturas) {
        $destino = Join-Path $saida "imagens$arq"
        Remove-Item $destino, (Join-Path $saida "diferencas$arq") -Recurse -Force -ErrorAction SilentlyContinue
        $rodando = @()
        foreach ($tela in $telas.Keys | Sort-Object) {
            # Em espanhol, mais comprido, só as telas com muito texto (veja cenas.h) e só no claro.
            foreach ($cena in @('pt', 'claro', "$tela\claro"), @('pt', 'escuro', "$tela\escuro"), @('es', 'claro', "es\$tela\claro")) {
                $idioma, $modo, $nome = $cena
                $pastaCena = Join-Path $destino $nome
                [void](New-Item -ItemType Directory -Force $pastaCena)
                $env:MACUI_IDIOMA = $idioma
                $rodando += @{ Nome = $nome; Pasta = $pastaCena
                    Teste = Start-Teste $compilando[$arq].Exe "cenas `"$mod`" `"$pastaCena`" $($telas[$tela]) $modo"
                }
            }
        }
        foreach ($r in $rodando) {
            $codigo = Wait-Teste $r.Teste
            if ($codigo -ne 0) { Add-Falha "cenas $arq bits, $($r.Nome) (código $codigo)" }
        }
        if ($Atualizar -and $arq -eq $Arquiteturas[0]) {
            foreach ($r in $rodando) {
                $guardadas = Join-Path $referencia $r.Nome
                [void](New-Item -ItemType Directory -Force $guardadas)
                # Só troca o que mudou de verdade, para o histórico não crescer à toa.
                foreach ($antiga in Get-ChildItem $guardadas -Filter *.png) {
                    if (!(Test-Path (Join-Path $r.Pasta $antiga.Name))) { Remove-Item $antiga.FullName }
                }
                foreach ($nova in Get-ChildItem $r.Pasta -Filter *.png) {
                    $antiga = Join-Path $guardadas $nova.Name
                    if (!(Test-Path $antiga) -or (Get-FileHash $antiga).Hash -ne (Get-FileHash $nova.FullName).Hash) {
                        Copy-Item $nova.FullName $antiga -Force
                        Write-Host "  referência nova: $($r.Nome)\$($nova.Name)"
                    }
                }
            }
        }
        foreach ($r in $rodando) {
            Write-Host "  $arq bits, $($r.Nome)"
            $dif = Join-Path $saida "diferencas$arq\$($r.Nome -replace '\\', '-')"
            [void](New-Item -ItemType Directory -Force (Split-Path $dif))
            $codigo = Wait-Teste (Start-Teste $compilando[$arq].Exe "comparar `"$referencia\$($r.Nome)`" `"$($r.Pasta)`" `"$dif`"")
            if ($codigo -ne 0) { Add-Falha "imagens $arq bits, $($r.Nome): veja $dif" }
        }
    }
    Remove-Item Env:\MACUI_IDIOMA -ErrorAction SilentlyContinue
}

if ($So -contains 'uso') {
    Write-Host 'Uso'
    $env:MACUI_IDIOMA = 'pt'
    foreach ($arq in $Arquiteturas) {
        Write-Host "  $arq bits"
        $codigo = Wait-Teste (Start-Teste $compilando[$arq].Exe "uso `"$mod`"")
        if ($codigo -ne 0) { Add-Falha "teste de uso $arq bits (código $codigo)" }
    }
    Remove-Item Env:\MACUI_IDIOMA -ErrorAction SilentlyContinue
}

$tempo = '{0:0} s' -f $total.Elapsed.TotalSeconds
if ($falhas.Count) {
    Write-Host "`n$($falhas.Count) falha(s) em ${tempo}:" -ForegroundColor Red
    foreach ($f in $falhas) { Write-Host "  $f" }
    exit 1
}
Write-Host "`nTudo certo em $tempo."
