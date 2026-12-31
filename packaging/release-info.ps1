# Informacoes da versao. Fontes unicas:
#   numero da versao ... frontend/src/app.h (COLLECTION_VERSION; o launcher e o atualizador usam esse)
#   textos ............. CHANGELOG.md, entrada da versao: "### Novidades" (portugues) e "### What's new" (ingles)
#                          (a caixa da aba Sobre e a release mostram as 3 ultimas versoes juntas; todas precisam dos dois textos)
#   ports .............. packaging/ports.ps1
# Daqui saem o NOVIDADES.txt (aba Sobre) e o NOTAS-DA-RELEASE.md. O package.ps1 chama Update-ReleaseInfo e para se algo nao bate.
# Para so refazer e conferir, sem montar: powershell -File packaging\release-info.ps1 -Run
param([switch]$Run)

function Read-Text([string]$Path) { return [IO.File]::ReadAllText($Path).Replace("`r`n", "`n") }

function Get-CollectionVersion([string]$Root) {
    if ((Read-Text (Join-Path $Root 'frontend\src\app.h')) -notmatch '#define COLLECTION_VERSION "(\d+(?:\.\d+){2,3})"') { throw 'COLLECTION_VERSION ausente em frontend/src/app.h.' }
    return $Matches[1]
}

# O texto da secao, com os titulos em maiusculas e as linhas em branco (a caixa da aba Sobre mostra texto simples).
function Get-Section([string]$Entry, [string]$Title) {
    $m = [regex]::Match($Entry, '(?ms)^### ' + [regex]::Escape($Title) + '\n(.*?)(?=^### |\z)')
    return $m.Groups[1].Value.Trim("`n")
}

# "Versão 0.1.5 (30/12/2026)", o titulo de cada versao na caixa e na release; sem data (pacote de teste), so o numero.
function Get-VersionTitle($Item, [string]$Word, [bool]$DayFirst) {
    $d = $Item.Date
    if (-not $d) { return "$Word $($Item.Version)" }
    if ($DayFirst) { $d = $d.Substring(8, 2) + '/' + $d.Substring(5, 2) + '/' + $d.Substring(0, 4) }
    return "$Word $($Item.Version) ($d)"
}

function Update-ReleaseInfo([string]$Root, $Ports, [string]$Name, [string]$Exe) {
    $v = Get-CollectionVersion $Root
    $errors = [Collections.Generic.List[string]]::new()
    $read = { param($f) Read-Text (Join-Path $Root $f) }

    # 1. Versao: programa compilado e nome do pacote
    if ($Exe) {
        $bin = [Text.Encoding]::GetEncoding(28591).GetString([IO.File]::ReadAllBytes($Exe))
        if (-not $bin.Contains("Raw Collection $v Early Access")) { $errors.Add("WWECollection.exe nao foi compilado como $v (versao do app.h). Compile de novo.") }
    }
    if ($Name -and $Name -notmatch ('^wwe-svr-collection-' + [regex]::Escape($v) + '(-[a-z]+\d*)?$')) { $errors.Add("O nome do pacote ($Name) nao e da versao $v.") }

    # 2. CHANGELOG: a primeira entrada e a desta versao; ela e as duas anteriores tem as novidades nas duas linguas
    $shown = 3
    $entries = @([regex]::Matches((& $read 'CHANGELOG.md'), '(?ms)^## ([^\n]*)\n(.*?)(?=^## |\z)') | Select-Object -First $shown)
    $title = $entries[0].Groups[1].Value; $entry = $entries[0].Groups[2].Value
    $recent = [Collections.Generic.List[object]]::new()
    $count = { param($text) $lines = @($text -split "`n" | Where-Object { $_ }); $items = @($lines | Where-Object { $_ -like '- *' }).Count; "$items itens e $($lines.Count - $items) titulos" }
    if ($title -notmatch ('^' + [regex]::Escape($v) + '(\s|$)')) { $errors.Add("CHANGELOG.md: falta a entrada da $v no alto (a primeira e `"$title`").") }
    else {
        if ($entries.Count -lt $shown) { $errors.Add("CHANGELOG.md: tem $($entries.Count) versoes; a caixa de novidades mostra $shown.") }
        for ($i = 0; $i -lt $entries.Count; $i++) {
            $t = $entries[$i].Groups[1].Value; $e = $entries[$i].Groups[2].Value
            $x = ($t -split '\s')[0]; $date = [regex]::Match($t, '\d{4}-\d\d-\d\d$').Value
            $pt = Get-Section $e 'Novidades'; $en = Get-Section $e "What's new"
            if (-not $pt) { $errors.Add("CHANGELOG.md: a entrada da $x nao tem `"### Novidades`" (portugues).") }
            if (-not $en) { $errors.Add("CHANGELOG.md: a entrada da $x nao tem `"### What's new`" (ingles).") }
            if ($pt -and $en -and (& $count $pt) -ne (& $count $en)) { $errors.Add("CHANGELOG.md: as novidades da $x tem $(& $count $pt) em portugues e $(& $count $en) em ingles.") }
            # (a versao em teste pode estar sem data; as anteriores ja sairam)
            if (-not $date -and ($i -gt 0 -or $Name -ceq "wwe-svr-collection-$v")) { $errors.Add("CHANGELOG.md: falta a data no titulo da $x (`"$t`").") }
            $recent.Add([pscustomobject]@{ Version = $x; Date = $date; Pt = $pt; En = $en })
        }
    }

    # 3. Leia-me: versao no titulo
    foreach ($f in 'README.pt-BR.md', 'README.en.md') {
        $line = ((& $read $f) -split "`n")[0]
        if ($line -notmatch (' ' + [regex]::Escape($v) + ' Early Access$')) { $errors.Add("${f}: o titulo nao e da $v (`"$line`").") }
    }
    if ((& $read 'README.md') -notmatch ('Vers.o atual: ' + [regex]::Escape($v) + ' ')) { $errors.Add("README.md: `"Versao atual`" nao e $v.") }

    # 4. Ports: a versao e o commit que vao no pacote
    $portNotes = & $read 'frontend\lang\ports-pt-BR.txt'
    $docs = [ordered]@{ 'README.pt-BR.md' = $true; 'README.en.md' = $true; 'THIRD_PARTY_NOTICES.md' = $true; 'packaging\CREDITS.md' = $false }
    foreach ($year in $Ports.Keys) {
        $r = $Ports[$year]; $n = $r.Version.TrimStart('v'); $repo = $r.Repo.Substring($r.Repo.LastIndexOf('/') + 1)
        foreach ($f in $docs.Keys) {
            $text = & $read $f
            $found = @([regex]::Matches($text, '(?:' + [regex]::Escape($r.Name) + '|\[' + [regex]::Escape($repo) + '\]\([^)]*\)) v?(\d+(?:\.\d+)+)') | ForEach-Object { $_.Groups[1].Value } | Select-Object -Unique)
            if (-not $found.Count) { $errors.Add("${f}: falta o port do $year ($($r.Name) $n).") }
            foreach ($x in $found) { if ($x -ne $n) { $errors.Add("${f}: port do $year aparece como $x; o pacote leva o $n.") } }
            if ($docs[$f] -and -not $text.Contains($r.Commit)) { $errors.Add("${f}: falta o commit do port do $year ($($r.Commit)).") }
        }
        foreach ($x in [regex]::Matches($entry, [regex]::Escape($r.Name) + ' v?(\d+(?:\.\d+)+)')) {
            if ($x.Groups[1].Value -ne $n) { $errors.Add("CHANGELOG.md: port do $year aparece como $($x.Groups[1].Value); o pacote leva o $n.") }
        }
        if ($portNotes -notmatch ('(?m)^## ' + $year + ' ' + [regex]::Escape($n) + '$')) { $errors.Add("frontend/lang/ports-pt-BR.txt: faltam as novidades do port do $year $n em portugues.") }
    }

    # 5. Jogos: os do launcher, os ports do pacote e as tabelas dos leia-me
    $years = { param($text, $pattern) (@([regex]::Matches($text, $pattern) | ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique) -join ', ') }
    $games = & $years (& $read 'frontend\src\games.cpp') '"WWE SmackDown vs\. Raw (\d{4})"'
    $packed = @($Ports.Keys | Sort-Object) -join ', '
    if ($games -ne $packed) { $errors.Add("Jogos do launcher ($games) diferentes dos ports do pacote ($packed).") }
    foreach ($f in 'README.pt-BR.md', 'README.en.md', 'README.md') {
        $listed = & $years (& $read $f) '(?m)^\| SmackDown vs\. Raw (\d{4}) \|'
        if ($listed -ne $games) { $errors.Add("${f}: lista os jogos $listed; o launcher tem $games.") }
    }

    if ($errors.Count) { throw ("Informacoes da versao $v desatualizadas. Nada foi montado:`n - " + ($errors -join "`n - ")) }

    # Tudo certo: refaz o NOVIDADES.txt (as 3 ultimas versoes, como no CHANGELOG; as mais antigas ficam) e as notas da release
    $list = @($Ports.Keys | ForEach-Object { "${_}: $($Ports[$_].Version.TrimStart('v'))" }) -join ' | '
    $recent[0].Pt += "`n`nVERSÕES DOS PORTS`n- $list"
    $recent[0].En += "`n`nPORT VERSIONS`n- $list"
    $utf8 = [Text.UTF8Encoding]::new($false)
    $file = Join-Path $Root 'NOVIDADES.txt'
    $old = Read-Text $file
    $rest = [regex]::Replace($old, '(?m)^## Versão (\S+).*$', '## $1')   # (a que saiu das 3 ultimas volta ao titulo simples)
    foreach ($r in $recent) { $rest = [regex]::Replace($rest, '(?ms)^## ' + [regex]::Escape($r.Version) + '\n.*?(?=^## |\z)', '') }
    $at = $rest.IndexOf("`n## ") + 1
    $new = $rest.Substring(0, $at) + (@($recent | ForEach-Object { "## $(Get-VersionTitle $_ 'Versão' $true)`n$($_.Pt)`n`n" }) -join '') + $rest.Substring($at)
    if ($new -cne $old) { [IO.File]::WriteAllText($file, $new, $utf8) }
    # (em negrito, e nao com ###: o launcher tira os asteriscos ao mostrar a release na aba Sobre)
    $ptText = @($recent | ForEach-Object { "**$(Get-VersionTitle $_ 'Versão' $true)**`n`n$($_.Pt)" }) -join "`n`n"
    $enText = @($recent | ForEach-Object { "**$(Get-VersionTitle $_ 'Version' $false)**`n`n$($_.En)" }) -join "`n`n"

    $notes = @"
Atualização da WWE SmackDown vs. Raw Collection. Quem já tem uma versão anterior pode usar o botão vermelho ATUALIZAR PARA no alto da biblioteca.

## Novidades
$ptText

## English
$enText

Não inclui jogos, ISOs nem dados dos jogos. Projeto de fãs, sem vínculo com a WWE, THQ, Yuke's ou Microsoft. Interface baseada no COGBox, de Shagg (MIT). Licenças e código-fonte dos ports em ``THIRD_PARTY_NOTICES.md`` e no ``SOURCE.txt`` da pasta de cada port.
No games, ISOs or game data included. Fan project, not affiliated with WWE, THQ, Yuke's or Microsoft.

SHA-256 de {0}.zip: {1}

"@
    return [pscustomobject]@{ Version = $v; Notes = $notes.Replace("`r`n", "`n") }
}

# As notas ficam ao lado do pacote, com o SHA-256 dele.
function Write-ReleaseNotes($Release, [string]$Archive) {
    $path = [IO.Path]::ChangeExtension($Archive, $null).TrimEnd('.') + '.NOTAS-DA-RELEASE.md'
    $text = $Release.Notes.Replace('{0}', [IO.Path]::GetFileNameWithoutExtension($Archive)).Replace('{1}', (Get-FileHash -LiteralPath $Archive -Algorithm SHA256).Hash)
    [IO.File]::WriteAllText($path, $text, [Text.UTF8Encoding]::new($false))
    return $path
}

if ($Run) {
    $ErrorActionPreference = 'Stop'
    . (Join-Path $PSScriptRoot 'ports.ps1')
    $info = Update-ReleaseInfo -Root (Split-Path -Parent $PSScriptRoot) -Ports $portReleases
    "Informacoes da versao $($info.Version): OK. NOVIDADES.txt conferido."
}
