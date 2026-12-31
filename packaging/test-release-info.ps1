# Estraga uma informacao por vez numa copia dos textos e confere que a montagem pararia, com o erro certo.
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$root = Split-Path -Parent $PSScriptRoot
. (Join-Path $PSScriptRoot 'ports.ps1')
. (Join-Path $PSScriptRoot 'release-info.ps1')
$v = Get-CollectionVersion $root
$work = Join-Path $root ('out\release-info-test-' + [guid]::NewGuid().ToString('N'))
$texts = 'CHANGELOG.md', 'NOVIDADES.txt', 'README.md', 'README.pt-BR.md', 'README.en.md', 'THIRD_PARTY_NOTICES.md', 'packaging\CREDITS.md',
    'frontend\src\app.h', 'frontend\src\games.cpp', 'frontend\lang\ports-pt-BR.txt'
$utf8 = [Text.UTF8Encoding]::new($false)
$ev = [regex]::Escape($v)
$p = $portReleases['2009'].Version.TrimStart('v'); $ep = [regex]::Escape($p)
$cases = @(
    @('CHANGELOG.md', "(?m)^## $ev ", '## 9.9.9 ', 'falta a entrada'),
    @('CHANGELOG.md', '(?m)^### Novidades', '### Outra coisa', '### Novidades'),
    @('CHANGELOG.md', "(?m)^### What's new", '### Outra coisa', "What's new"),
    @('CHANGELOG.md', "(?m)^### Novidades\r?\n", "### Novidades`n- a mais`n", 'em portugues e'),
    # as duas versoes anteriores tambem aparecem na caixa: sem texto ou sem data, para
    @('CHANGELOG.md', '(?ms)(^## .*?^## .*?^## .*?)^### Novidades', '$1### Outra coisa', 'nao tem "### Novidades"'),
    @('CHANGELOG.md', '(?ms)\A(.*?^## .*?^## [^\n]*?) — \d{4}-\d\d-\d\d', '$1', 'falta a data no titulo'),
    @('README.pt-BR.md', "Collection $ev Early", 'Collection 0.0.1 Early', 'README.pt-BR.md: o titulo'),
    @('README.en.md', "Collection $ev Early", 'Collection 0.0.1 Early', 'README.en.md: o titulo'),
    @('README.md', "atual: $ev", 'atual: 0.0.1', 'README.md: '),
    @('README.pt-BR.md', "SVR2009-NATIVE v$ep", 'SVR2009-NATIVE v1.0', 'README.pt-BR.md: port do 2009 aparece como 1.0'),
    @('README.en.md', $portReleases['2009'].Commit, 'abc', 'README.en.md: falta o commit do port do 2009'),
    @('THIRD_PARTY_NOTICES.md', "SVR2009-NATIVE v$ep", 'SVR2009-NATIVE v1.0', 'THIRD_PARTY_NOTICES.md: port do 2009'),
    @('packaging\CREDITS.md', "(SVR2009-RECOMP\)) v$ep", '$1 v1.0', 'CREDITS.md: port do 2009'),
    @('frontend\lang\ports-pt-BR.txt', "(?m)^## 2009 $ep", '## 2009 1.0', 'faltam as novidades do port do 2009'),
    @('README.en.md', '(?m)^\| SmackDown vs\. Raw 2007 \|[^\n]*\n', '', 'README.en.md: lista os jogos'),
    @('frontend\src\games.cpp', 'SmackDown vs\. Raw 2007"', 'SmackDown vs. Raw 2012"', 'Jogos do launcher'),
    @('frontend\src\app.h', "COLLECTION_VERSION `"$ev`"", 'COLLECTION_VERSION "9.9.9"', 'falta a entrada da 9.9.9')
)
try {
    foreach ($t in $texts) {
        $to = Join-Path $work $t
        $null = New-Item -ItemType Directory -Force -Path (Split-Path -Parent $to)
        Copy-Item -LiteralPath (Join-Path $root $t) -Destination $to
    }
    $null = Update-ReleaseInfo -Root $work -Ports $portReleases
    foreach ($c in $cases) {
        $file = Join-Path $work $c[0]
        $good = [IO.File]::ReadAllText($file)
        $bad = [regex]::Replace($good, $c[1], $c[2])
        if ($bad -ceq $good) { throw "O teste nao mudou $($c[0]) ($($c[1]))." }
        [IO.File]::WriteAllText($file, $bad, $utf8)
        $message = ''
        try { $null = Update-ReleaseInfo -Root $work -Ports $portReleases } catch { $message = $_.Exception.Message }
        if (-not $message.Contains($c[3])) { throw "Nao parou com `"$($c[3])`": $message" }
        [IO.File]::WriteAllText($file, $good, $utf8)
    }
    # NOVIDADES.txt velho: nao e erro, e refeito
    $file = Join-Path $work 'NOVIDADES.txt'
    $good = [IO.File]::ReadAllText($file)
    [IO.File]::WriteAllText($file, [regex]::Replace($good, "(?ms)^## Versão $ev[^\n]*\n.*?(?=^## )", ''), $utf8)
    $null = Update-ReleaseInfo -Root $work -Ports $portReleases
    if ([IO.File]::ReadAllText($file).Replace("`r`n", "`n") -cne $good.Replace("`r`n", "`n")) { throw 'NOVIDADES.txt nao foi refeito.' }
    # nome do pacote de outra versao
    $message = ''
    try { $null = Update-ReleaseInfo -Root $work -Ports $portReleases -Name 'wwe-svr-collection-9.9.9' } catch { $message = $_.Exception.Message }
    if (-not $message.Contains('nome do pacote')) { throw "Nao parou pelo nome: $message" }
    "Informacoes da versao: $($cases.Count + 1) erros de proposito recusados e NOVIDADES.txt refeito: OK."
} finally {
    if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
