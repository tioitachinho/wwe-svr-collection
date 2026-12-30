[CmdletBinding(DefaultParameterSetName = 'Launcher')]
param(
    [Parameter(Mandatory, ParameterSetName = 'Launcher')]
    [switch]$LauncherOnly,

    [Parameter(Mandatory, ParameterSetName = 'Local')]
    [Parameter(ParameterSetName = 'FullUi')]
    [string]$Port2008,
    [Parameter(Mandatory, ParameterSetName = 'Local')]
    [Parameter(ParameterSetName = 'FullUi')]
    [string]$Port2009,
    [Parameter(Mandatory, ParameterSetName = 'Local')]
    [Parameter(ParameterSetName = 'FullUi')]
    [string]$Port2010,
    [Parameter(Mandatory, ParameterSetName = 'Local')]
    [Parameter(ParameterSetName = 'FullUi')]
    [string]$Port2011,

    [Parameter(Mandatory, ParameterSetName = 'FullUi')]
    [switch]$FullUi,
    [Parameter(ParameterSetName = 'FullUi')]
    [string]$ReleaseStaging,
    # Pacote com os ports embutidos (ports/2008..2011), como o COGBox faz em tools/package_cogbox.ps1.
    [Parameter(ParameterSetName = 'FullUi')]
    [switch]$WithPorts,
    # SHA-256 esperados dos binarios do staging (padrao: os do r2).
    [Parameter(ParameterSetName = 'FullUi')]
    [ValidatePattern('^[a-fA-F0-9]{64}$')]
    [string]$FrontendSha256 = '1965DFCDA33C2C536BF0720977D32E097AD9C401EEB456151838D8A8EAD98B73',
    [Parameter(ParameterSetName = 'FullUi')]
    [ValidatePattern('^[a-fA-F0-9]{64}$')]
    [string]$BackendSha256 = '250F2AEBBA6F6D49A1390C62770C347C5AFF31AD407BBEC3BCEC0492EFBB864F',
    # Traducoes do COGBox (lang/*.txt) a incluir; padrao: frontend/lang do repositorio.
    [Parameter(ParameterSetName = 'FullUi')]
    [string]$LangSource,
    # Contato publico da oferta de codigo-fonte GPL (ex.: pagina de Issues do repositorio). Substitui
    # <<CONTATO-OFERTA-FONTE>> nos textos; obrigatorio quando algum texto do pacote contem o marcador.
    [Parameter(ParameterSetName = 'FullUi')]
    [ValidatePattern('^https://\S+$')]
    [string]$SourceContact,
    # SO PARA TESTE NO PC DO USUARIO: poe as oito artes aprovadas (capas e fundos dele) em covers/, conferidas pelo
    # manifesto out/stage4.1/artes-aprovadas.sha256.csv. Exige "teste" no nome; nunca usar num pacote publicado.
    [Parameter(ParameterSetName = 'FullUi')]
    [switch]$PrivateArt,

    [Parameter(ParameterSetName = 'Launcher')]
    [Parameter(ParameterSetName = 'Local')]
    [string]$LauncherExe,
    [ValidatePattern('^[A-Za-z0-9][A-Za-z0-9._-]*$')]
    [string]$Name
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$root = Split-Path -Parent $PSScriptRoot
if ($FullUi) {
    if (-not $ReleaseStaging) {
        $ReleaseStaging = Join-Path $root 'out\publication-full-ui-0.1.0\release-staging'
    }
    if (-not $Name) { $Name = 'wwe-svr-collection-0.1.3' }
}
if (-not $LauncherExe) {
    $LauncherExe = Join-Path $root 'out\launcher\Release\Collection.exe'
}
if (-not $Name) {
    $Name = if ($LauncherOnly) { 'Collection-Windows-x64-v0_1_0-early-access-candidate' } else { 'Collection-local' }
}

Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem

function Assert-X64Pe([string]$Path) {
    $reader = [IO.BinaryReader]::new([IO.File]::OpenRead($Path))
    try {
        if ($reader.BaseStream.Length -lt 70 -or $reader.ReadUInt16() -ne 0x5a4d) {
            throw "PE invalido: $Path"
        }
        $reader.BaseStream.Position = 0x3c
        $header = $reader.ReadInt32()
        if ($header -lt 64 -or $header -gt ($reader.BaseStream.Length - 6)) {
            throw "Cabecalho PE invalido: $Path"
        }
        $reader.BaseStream.Position = $header
        if ($reader.ReadUInt32() -ne 0x4550 -or $reader.ReadUInt16() -ne 0x8664) {
            throw "PE Windows x64 obrigatorio: $Path"
        }
    } finally {
        $reader.Dispose()
    }
}

function Assert-DistributionPath([string]$RelativePath) {
    $parts = $RelativePath -split '/'
    foreach ($part in $parts) {
        if (-not $part -or $part -match '[<>:"\\|?*\x00-\x1f]|[ .]$' -or
            $part -match '^(CON|PRN|AUX|NUL|COM[0-9¹²³]|LPT[0-9¹²³])(\.|$)') {
            throw "Caminho invalido no pacote: $RelativePath"
        }
    }

    $extension = [IO.Path]::GetExtension($RelativePath)
    if ($extension -in '.iso', '.xiso', '.xex', '.xexp', '.img', '.xdelta', '.xvd',
        '.stfs', '.con', '.live', '.pirs', '.pac', '.arc', '.bik', '.gpd', '.sav' -or
        $parts[0] -in 'assets', 'content', 'game', 'library', 'profiles', 'userdata',
        'userdata-mods', 'saves', 'save_backups', 'cache', 'logs') {
        throw "Midia ou dados pessoais encontrados na entrada: $RelativePath"
    }

    if ($parts[0] -in 'dlc', 'mods', 'music', 'custom movies') {
        if ($parts.Length -ne 2 -or $parts[-1] -notlike 'PUT YOUR * HERE.txt') {
            throw "Dados de usuario encontrados na entrada: $RelativePath"
        }
    }
}

function Test-ExcludedPlatformPath([string]$RelativePath) {
    return (($RelativePath -split '/')[0] -in 'Android', 'Bundled Mods')
}

function Get-DistributionFiles([IO.DirectoryInfo]$Directory, [string]$Prefix = '') {
    foreach ($item in Get-ChildItem -LiteralPath $Directory.FullName -Force) {
        if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) {
            throw "Link ou junction proibido na entrada: $($item.FullName)"
        }
        $relativePath = $Prefix + $item.Name
        if (Test-ExcludedPlatformPath $relativePath) { continue }
        if ($item.PSIsContainer) {
            Get-DistributionFiles $item ($relativePath + '/')
        } else {
            [pscustomobject]@{ Source = $item.FullName; Path = $relativePath }
        }
    }
}

function Copy-Port([string]$Source, [string]$Target, [string[]]$RequiredFiles) {
    $item = Get-Item -LiteralPath $Source
    if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) {
        throw "Use o ZIP original ou uma pasta sem redirecionamentos: $Source"
    }

    New-Item -ItemType Directory -Path $Target | Out-Null
    if ($item.PSIsContainer) {
        foreach ($file in Get-DistributionFiles $item) {
            Assert-DistributionPath $file.Path
            $destination = Join-Path $Target $file.Path
            [IO.Directory]::CreateDirectory((Split-Path -Parent $destination)) | Out-Null
            [IO.File]::Copy($file.Source, $destination)
        }
    } elseif ($item.Extension -eq '.zip') {
        $archive = [IO.Compression.ZipFile]::OpenRead($item.FullName)
        try {
            foreach ($entry in $archive.Entries) {
                $name = $entry.FullName.Replace('\', '/')
                $path = $name.TrimEnd('/')
                if ($name.EndsWith('/') -or (Test-ExcludedPlatformPath $path)) { continue }
                Assert-DistributionPath $path
                $destination = Join-Path $Target $path
                [IO.Directory]::CreateDirectory((Split-Path -Parent $destination)) | Out-Null
                [IO.Compression.ZipFileExtensions]::ExtractToFile($entry, $destination)
            }
        } finally {
            $archive.Dispose()
        }
    } else {
        throw "Entrada invalida: forneca o ZIP Windows da release ou a pasta extraida: $Source"
    }

    foreach ($file in $RequiredFiles) {
        $path = Join-Path $Target $file
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
            throw "Arquivo obrigatorio ausente na raiz da release: $Source -> $file"
        }
    }
    foreach ($file in Get-ChildItem -LiteralPath $Target -File) {
        if ($file.Extension -in '.exe', '.dll') { Assert-X64Pe $file.FullName }
    }
}

function Write-Inventory([string]$Directory) {
    $entries = Get-ChildItem -LiteralPath $Directory -File -Recurse | Sort-Object FullName |
        ForEach-Object {
            [ordered]@{
                path = $_.FullName.Substring($Directory.Length + 1).Replace('\', '/')
                size = $_.Length
                sha256 = (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
            }
        }
    $inventory = [ordered]@{ format = 1; files = @($entries) }
    $inventory | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $Directory 'manifest.json') -Encoding UTF8
}

function Write-LauncherArchive([string]$Directory, [string]$Path) {
    $archive = [IO.Compression.ZipFile]::Open($Path, [IO.Compression.ZipArchiveMode]::Create)
    try {
        $archive.CreateEntry('ports/') | Out-Null
        foreach ($file in Get-ChildItem -LiteralPath $Directory -File -Recurse | Sort-Object FullName) {
            $relative = $file.FullName.Substring($Directory.Length + 1).Replace('\', '/')
            [IO.Compression.ZipFileExtensions]::CreateEntryFromFile(
                $archive, $file.FullName, $relative, [IO.Compression.CompressionLevel]::Optimal
            ) | Out-Null
        }
    } finally {
        $archive.Dispose()
    }
}

$output = Join-Path $root 'out'
$null = New-Item -ItemType Directory -Path $output -Force
$outputItem = Get-Item -LiteralPath $output
if ($outputItem.Attributes -band [IO.FileAttributes]::ReparsePoint) {
    throw "A pasta de saida out deve ficar na raiz do projeto e nao pode ser um link."
}

# Releases Windows oficiais dos ports (SHA-256 confirmados na API do GitHub; ver BUILD.md) e a fonte correspondente.
$portReleases = [ordered]@{
    '2008' = @{ Sha256 = '66121834227c255017b7d2819e4e58d9a3dcc6b2abd5db2629430fd4a95df77f'; Name = 'SVR2008-NATIVE'; Version = 'v3.2'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2008-RECOMP'; Commit = 'aeb3ebd00fd5320c22e43ceddbf9623c997fa59d'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2008.exe', 'svr2008_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2009' = @{ Sha256 = 'f6ec9f3779c2ed5afe2a5b622786790b583ffd0993ac742c145c3ef74978aff5'; Name = 'SVR2009-NATIVE'; Version = 'v4.2'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2009-RECOMP'; Commit = 'ed23ae7171a990a613983a9aa3c6850d78e077c5'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2009.exe', 'svr2009_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2010' = @{ Sha256 = '96379da20a707602ced8e29f93995a5bea72f89d6173619f39576aeb5a663f1f'; Name = 'SVR2010-NATIVE'; Version = 'v3.3'
                Repo = 'https://github.com/nefariousjosiah/WWE-SVR2010-RECOMP'; Commit = 'e9e8bc622f21cf0232bdbc8b65458a71bea022fc'
                License = 'GNU General Public License v3.0 (licenses/this project (GPL-3.0).txt)'; Authors = 'nefariousjosiah'
                Required = @('svr2010.exe', 'svr2010_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll') }
    '2011' = @{ Sha256 = '71ca02804841976601283f54e2cf87e37688e94bfc64a6dff5a40f4b0845b50e'; Name = 'SvR2011-PC'; Version = 'v2.2.9'
                Repo = 'https://github.com/KaikoClanworth1/wwe-svr2011-pc'; Commit = 'f57cdce4f555dae93e02ddb89546913ecd63e36a'
                License = 'MIT (LICENSE-SvR2011-port.txt); componentes LGPL-2.1 e de terceiros em Third-party notices.txt'
                Authors = 'KaikoClanworth1 e contribuidores do SvR 2011 PC port'
                Required = @('svr2011.exe', 'SvR2011 Launcher.exe', 'SvR2011 Updater.exe', 'rexruntime.dll', 'rexgpu-xenos.dll', 'rexffmpeg.dll', 'rexmspack.dll') }
}

function Write-SourceOffer([string]$Directory, [string]$Year) {
    $r = $portReleases[$Year]
    $text = @"
WWE SmackDown vs. Raw $Year - port incluido na WWE SmackDown vs. Raw Collection
================================================================================

Programa: $($r.Name) $($r.Version), de $($r.Authors).
Copiado sem alteracoes da release Windows oficial (ZIP SHA-256 $($r.Sha256)).
Licenca: $($r.License).
Avisos de terceiros: pasta licenses/ ou "Third-party notices.txt" nesta pasta.

CODIGO-FONTE CORRESPONDENTE
Repositorio: $($r.Repo)
Commit exato desta release: $($r.Commit)
Download do fonte desse commit: $($r.Repo)/archive/$($r.Commit).zip

Oferta de codigo-fonte: a Collection redistribui este programa sem modifica-lo. O codigo-fonte
completo correspondente esta publicado no endereco e no commit acima. Se esse endereco deixar de
estar disponivel, o responsavel pela Collection (TioItachinho) fornece uma copia do mesmo fonte,
pelo custo da transferencia, a quem tiver recebido este pacote, por tres anos a partir da
publicacao desta versao, mediante pedido em <<CONTATO-OFERTA-FONTE>>.

Segundo o README da release, este download nao contem arquivos do disco do jogo: o port le os
dados do jogo da sua propria copia (ISO).
"@
    [IO.File]::WriteAllText((Join-Path $Directory 'SOURCE.txt'), $text.Replace("`n", "`r`n").Replace("`r`r", "`r"), [Text.UTF8Encoding]::new($false))
}

if ($FullUi) {
    # Pacote completo: binarios ja validados + textos atuais. Nada e recompilado.
    $requiredBinaries = [ordered]@{
        'WWECollection.exe'  = $FrontendSha256
        'Collection.exe'     = $BackendSha256
        'msvcp140.dll'       = $null
        'vcruntime140.dll'   = $null
        'vcruntime140_1.dll' = $null
        # FFmpeg 9.0.2 LGPL (decodificador XMA da musica da biblioteca): as DLLs do COGBox 0.6.9, sem alteracao
        'avcodec-63.dll'     = '2B6AADC079719C701A81995E2A56915B6287294EC0DBEDCED9CCE4B815EA874E'
        'avutil-61.dll'      = '3A3C606B03B6EA7F6E940991FC90FB3AD5409E2F207BF286EC7071FB2B1F6300'
    }
    $texts = [ordered]@{
        'LICENSE'                = Join-Path $root 'LICENSE'
        'LEGAL.md'               = Join-Path $root 'LEGAL.md'
        'CHANGELOG.md'           = Join-Path $root 'CHANGELOG.md'
        'NOVIDADES.txt'          = Join-Path $root 'NOVIDADES.txt'
        'THIRD_PARTY_NOTICES.md' = Join-Path $root 'THIRD_PARTY_NOTICES.md'
        'README.pt-BR.md'        = Join-Path $root 'README.pt-BR.md'
        'README.en.md'           = Join-Path $root 'README.en.md'
        'CREDITS.md'             = Join-Path $PSScriptRoot 'CREDITS.md'
        'Update-Ports.ps1'       = Join-Path $PSScriptRoot 'Update-Ports.ps1'
        'Install-PortRelease.ps1' = Join-Path $PSScriptRoot 'Install-PortRelease.ps1'
        'Apply-CollectionUpdate.ps1' = Join-Path $PSScriptRoot 'Apply-CollectionUpdate.ps1'
        'Update-Collection.ps1'  = Join-Path $PSScriptRoot 'Update-Collection.ps1'
    }

    $stagingSource = Get-Item -LiteralPath $ReleaseStaging
    if (-not $stagingSource.PSIsContainer -or ($stagingSource.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
        throw "Pasta de binarios validados invalida: $ReleaseStaging"
    }
    $fullArchive = Join-Path $output ($Name + '.zip')
    $fullManifest = Join-Path $output ($Name + '.manifest.csv')
    if ((Test-Path -LiteralPath $fullArchive) -or (Test-Path -LiteralPath $fullManifest)) {
        throw "A saida ja existe. Escolha outro -Name: $Name"
    }

    $files = [Collections.Generic.List[object]]::new()
    foreach ($binary in $requiredBinaries.Keys) {
        $source = Join-Path $stagingSource.FullName $binary
        if (-not (Test-Path -LiteralPath $source -PathType Leaf)) { throw "Binario ausente: $source" }
        Assert-X64Pe $source
        $expected = $requiredBinaries[$binary]
        if ($expected -and (Get-FileHash -LiteralPath $source -Algorithm SHA256).Hash -ine $expected) {
            throw "SHA-256 divergente para ${binary}: esperado $expected"
        }
        $files.Add([pscustomobject]@{ Path = $binary; Source = $source })
    }
    foreach ($text in $texts.Keys) {
        if (-not (Test-Path -LiteralPath $texts[$text] -PathType Leaf)) { throw "Texto ausente: $($texts[$text])" }
        $files.Add([pscustomobject]@{ Path = $text; Source = $texts[$text] })
    }
    $licenseSource = Get-Item -LiteralPath (Join-Path $stagingSource.FullName 'licenses')
    if ($licenseSource.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw 'licenses nao pode ser um link.' }
    foreach ($license in Get-ChildItem -LiteralPath $licenseSource.FullName -Force) {
        if ($license.PSIsContainer -or ($license.Attributes -band [IO.FileAttributes]::ReparsePoint) -or
            $license.Extension -ne '.txt') {
            throw "Entrada inesperada em licenses: $($license.FullName)"
        }
        $files.Add([pscustomobject]@{ Path = 'licenses/' + $license.Name; Source = $license.FullName })
    }
    if (@($files | Where-Object Path -like 'licenses/*').Count -eq 0) { throw 'Pasta licenses vazia.' }
    # Traducoes (o frontend carrega lang/pt-BR.txt; as demais acompanham o COGBox).
    if (-not $LangSource) { $LangSource = Join-Path $root 'frontend\lang' }
    $langItem = Get-Item -LiteralPath $LangSource
    if (-not $langItem.PSIsContainer -or ($langItem.Attributes -band [IO.FileAttributes]::ReparsePoint)) { throw "Pasta lang invalida: $LangSource" }
    foreach ($lang in Get-ChildItem -LiteralPath $langItem.FullName -Force) {
        if ($lang.PSIsContainer -or $lang.Extension -ne '.txt') { throw "Entrada inesperada em lang: $($lang.FullName)" }
        $files.Add([pscustomobject]@{ Path = 'lang/' + $lang.Name; Source = $lang.FullName })
    }
    if (-not ($files | Where-Object Path -eq 'lang/pt-BR.txt')) { throw 'lang/pt-BR.txt ausente.' }
    # 0.1.3: a traducao do 2009 (textos em portugues e as operacoes sobre a ISO do jogador; nenhum arquivo do jogo)
    $wpt = Join-Path $root 'traducao\ptbr-2009.wpt'
    $magic = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($wpt), 0, 8)
    if ($magic -cne 'WWEPTBR2' -or (Get-Item -LiteralPath $wpt).Length -gt 2MB) { throw "Traducao invalida: $wpt" }
    $files.Add([pscustomobject]@{ Path = 'traducao/ptbr-2009.wpt'; Source = $wpt })
    if ($PrivateArt) {
        if ($Name -notmatch 'teste') { throw '-PrivateArt so vale para pacotes de teste (nome com "teste").' }
        $artDir = Join-Path $root 'out\stage4.1\preview-definitiva\covers'
        foreach ($art in Import-Csv -LiteralPath (Join-Path $root 'out\stage4.1\artes-aprovadas.sha256.csv')) {
            $src = Join-Path $artDir $art.file
            if ((Get-FileHash -LiteralPath $src -Algorithm SHA256).Hash -ine $art.sha256) { throw "Arte aprovada alterada: $src" }
            $files.Add([pscustomobject]@{ Path = 'covers/' + $art.file; Source = $src })
        }
    }
    $portInputs = [ordered]@{ '2008' = $Port2008; '2009' = $Port2009; '2010' = $Port2010; '2011' = $Port2011 }
    if ($WithPorts) {
        foreach ($year in $portInputs.Keys) {
            if (-not $portInputs[$year]) { throw "-WithPorts exige -Port$year (ZIP oficial da release Windows)." }
            $zipItem = Get-Item -LiteralPath $portInputs[$year]
            if ($zipItem.Extension -ne '.zip') { throw "Use o ZIP oficial da release para ${year}: $($zipItem.FullName)" }
            if ((Get-FileHash -LiteralPath $zipItem.FullName -Algorithm SHA256).Hash -ine $portReleases[$year].Sha256) {
                throw "SHA-256 do ZIP do port $year difere da release $($portReleases[$year].Version)."
            }
        }
    } elseif (@($portInputs.Values | Where-Object { $_ }).Count) {
        throw 'Use -WithPorts para incluir os ports.'
    }

    $stage = Join-Path $output ('.stage-' + [guid]::NewGuid().ToString('N'))
    $temporaryZip = $stage + '.zip'
    New-Item -ItemType Directory -Path $stage | Out-Null
    try {
        if ($WithPorts) {
            $portStage = Join-Path $stage '.ports'
            New-Item -ItemType Directory -Path $portStage | Out-Null
            foreach ($year in $portInputs.Keys) {
                $target = Join-Path $portStage $year
                # Copy-Port: Android e Bundled Mods ficam de fora; caminhos de midia e dados pessoais sao recusados.
                Copy-Port $portInputs[$year] $target $portReleases[$year].Required
                Write-SourceOffer $target $year
                if ($year -eq '2011') {
                    $mit = Join-Path $root 'upstream\wwe-svr2011-pc\LICENSE'
                    if (-not (Test-Path -LiteralPath $mit -PathType Leaf)) { throw "Licenca MIT do port 2011 ausente: $mit" }
                    [IO.File]::Copy($mit, (Join-Path $target 'LICENSE-SvR2011-port.txt'))
                    # Decisao do criador (30/11/2026): sem binarios NVIDIA DLSS no pacote. O port so oferece DLSS quando
                    # nvngx_dlss.dll esta ao lado do exe (src/native/dlss.cpp), entao a falta do arquivo e prevista.
                    foreach ($nv in 'nvngx_dlss.dll', 'NVIDIA DLSS licence.txt') {
                        $nvPath = Join-Path $target $nv
                        if (Test-Path -LiteralPath $nvPath) { Remove-Item -LiteralPath $nvPath }
                    }
                    if (@(Get-ChildItem -LiteralPath $target -Recurse -File | Where-Object { $_.Name -match '^(nvngx_|sl\.|nvapi)' }).Count) {
                        throw 'Binario NVIDIA restante no port 2011.'
                    }
                    # release_files.txt: o launcher nativo (release_check.c) acusa e baixa sozinho todo arquivo listado que
                    # falte. Tiram-se as linhas do que o pacote nao leva (DLSS, Bundled Mods, Android); o resto fica igual.
                    $listPath = Join-Path $target 'release_files.txt'
                    $listLines = [IO.File]::ReadAllText($listPath) -split "`r?`n"
                    if ($listLines[0] -notlike 'SvR2011 release *') { throw 'release_files.txt do 2011 inesperado.' }
                    $kept = @($listLines | Where-Object {
                        $relPath = ($_ -split "`t")[-1]
                        -not ($_ -match "`t" -and ($relPath -like 'Android\*' -or $relPath -like 'Bundled Mods\*' -or
                            $relPath -in 'nvngx_dlss.dll', 'NVIDIA DLSS licence.txt'))
                    })
                    $removedLines = $listLines.Count - $kept.Count
                    $newline = if ([IO.File]::ReadAllText($listPath).Contains("`r`n")) { "`r`n" } else { "`n" }
                    [IO.File]::WriteAllText($listPath, ($kept -join $newline), [Text.UTF8Encoding]::new($false))
                    [IO.File]::AppendAllText((Join-Path $target 'SOURCE.txt'), (@(
                        '', 'ALTERACOES NO PACOTE DA COLLECTION (somente o 2011)',
                        '- Nao inclui nvngx_dlss.dll nem NVIDIA DLSS licence.txt (sem binarios NVIDIA DLSS). Quem tiver',
                        '  placa compativel pode colocar o proprio nvngx_dlss.dll nesta pasta; o port so oferece DLSS com ele.',
                        '- Nao inclui Android/ nem Bundled Mods/.',
                        "- release_files.txt sem as $removedLines linhas desses arquivos, para o launcher nativo nao",
                        '  acusa-los como faltando nem tentar baixa-los. Os demais arquivos sao os da release, sem alteracao.'
                    ) -join "`r`n") + "`r`n", [Text.UTF8Encoding]::new($false))
                }
                foreach ($f in Get-ChildItem -LiteralPath $target -File -Recurse) {
                    $relative = $f.FullName.Substring($target.Length + 1).Replace('\', '/')
                    $files.Add([pscustomobject]@{ Path = "ports/$year/$relative"; Source = $f.FullName })
                }
            }
        }
        $rows = foreach ($file in $files) {
            Assert-DistributionPath $file.Path
            if ($file.Path -like 'ports/*') { Assert-DistributionPath ($file.Path -replace '^ports/\d{4}/', '') }
            $destination = Join-Path $stage $file.Path
            [IO.Directory]::CreateDirectory((Split-Path -Parent $destination)) | Out-Null
            [IO.File]::Copy($file.Source, $destination)
            # Oferta de codigo-fonte: o contato publico entra no lugar do marcador; sem ele, nada e empacotado.
            if ([IO.Path]::GetExtension($destination) -in '.md', '.txt') {
                $body = [IO.File]::ReadAllText($destination)
                if ($body.Contains('<<CONTATO-OFERTA-FONTE>>')) {
                    if (-not $SourceContact) { throw "Informe -SourceContact (contato publico da oferta de codigo-fonte): $($file.Path)" }
                    [IO.File]::WriteAllText($destination, $body.Replace('<<CONTATO-OFERTA-FONTE>>', $SourceContact), [Text.UTF8Encoding]::new($false))
                }
            }
            $item = Get-Item -LiteralPath $destination
            [pscustomobject]@{
                Path      = $file.Path
                SizeBytes = $item.Length
                SHA256    = (Get-FileHash -LiteralPath $destination -Algorithm SHA256).Hash.ToLowerInvariant()
            }
        }
        $rows = @($rows | Sort-Object Path)
        if (@($rows.Path | Sort-Object -Unique).Count -ne $rows.Count) { throw 'Caminhos duplicados no pacote.' }

        # Mesmo formato do pacote full-ui anterior: CSV UTF-8 sem BOM, CRLF, sem auto-hash.
        $lines = @('Path,SizeBytes,SHA256') + @($rows | ForEach-Object { '"{0}",{1},{2}' -f $_.Path, $_.SizeBytes, $_.SHA256 })
        $csv = ($lines -join "`r`n") + "`r`n"
        $utf8 = [Text.UTF8Encoding]::new($false)
        [IO.File]::WriteAllText((Join-Path $stage 'SHA256SUMS.csv'), $csv, $utf8)

        $portStage = Join-Path $stage '.ports'
        if (Test-Path -LiteralPath $portStage) { Remove-Item -LiteralPath $portStage -Recurse -Force }
        $entries = @($rows.Path) + 'SHA256SUMS.csv' | Sort-Object
        $archive = [IO.Compression.ZipFile]::Open($temporaryZip, [IO.Compression.ZipArchiveMode]::Create)
        try {
            foreach ($entry in $entries) {
                [IO.Compression.ZipFileExtensions]::CreateEntryFromFile(
                    $archive, (Join-Path $stage $entry), $entry, [IO.Compression.CompressionLevel]::Optimal
                ) | Out-Null
            }
        } finally {
            $archive.Dispose()
        }

        [IO.File]::Move($temporaryZip, $fullArchive)
        [IO.File]::WriteAllText($fullManifest, $csv, $utf8)
        [pscustomobject]@{
            Archive  = $fullArchive
            Manifest = $fullManifest
            SHA256   = (Get-FileHash -LiteralPath $fullArchive -Algorithm SHA256).Hash
            Files    = $entries.Count
            Bytes    = (Get-Item -LiteralPath $fullArchive).Length
        }
    } finally {
        if (Test-Path -LiteralPath $temporaryZip -PathType Leaf) { Remove-Item -LiteralPath $temporaryZip }
        if (Test-Path -LiteralPath $stage -PathType Container) {
            $resolved = (Resolve-Path -LiteralPath $stage).Path
            if ($resolved -eq $stage -and (Split-Path -Parent $resolved) -eq $outputItem.FullName) {
                Remove-Item -LiteralPath $resolved -Recurse -Force
            }
        }
    }
    return
}

$finalFolder = Join-Path $output $Name
$finalArchive = Join-Path $output ($Name + '.zip')
if ((Test-Path -LiteralPath $finalFolder) -or ($LauncherOnly -and (Test-Path -LiteralPath $finalArchive))) {
    throw "A saida ja existe. Escolha outro -Name: $Name"
}

$launcher = Get-Item -LiteralPath $LauncherExe
Assert-X64Pe $launcher.FullName

$staging = Join-Path $output ('.stage-' + [guid]::NewGuid().ToString('N'))
$temporaryArchive = $staging + '.zip'
New-Item -ItemType Directory -Path $staging | Out-Null

try {
    Copy-Item -LiteralPath $launcher.FullName -Destination (Join-Path $staging 'Collection.exe')
    $ports = Join-Path $staging 'ports'
    New-Item -ItemType Directory -Path $ports | Out-Null

    if (-not $LauncherOnly) {
        Copy-Port $Port2008 (Join-Path $ports '2008') @('svr2008.exe', 'svr2008_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll')
        Copy-Port $Port2009 (Join-Path $ports '2009') @('svr2009.exe', 'svr2009_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll')
        Copy-Port $Port2010 (Join-Path $ports '2010') @('svr2010.exe', 'svr2010_vulkan.exe', 'rexruntime.dll', 'rexgpu-xenos.dll')
        Copy-Port $Port2011 (Join-Path $ports '2011') @('svr2011.exe', 'SvR2011 Launcher.exe', 'SvR2011 Updater.exe', 'rexruntime.dll', 'rexgpu-xenos.dll', 'rexffmpeg.dll', 'rexmspack.dll')
    }

    $licenses = Join-Path $staging 'licenses'
    New-Item -ItemType Directory -Path $licenses | Out-Null
    Copy-Item -LiteralPath (Join-Path $root 'LICENSE') -Destination (Join-Path $staging 'LICENSE')
    Copy-Item -LiteralPath (Join-Path $root 'launcher\cogbox\miniz\LICENSE') -Destination (Join-Path $licenses 'miniz-LICENSE.txt')
    Copy-Item -LiteralPath (Join-Path $root 'launcher\cogbox\miniz\UNLICENSE') -Destination (Join-Path $licenses 'miniz-Unlicense.txt')
    Copy-Item -LiteralPath (Join-Path $root 'launcher\cogbox\LICENSE') -Destination (Join-Path $licenses 'COGBox-MIT.txt')
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'CREDITS.md') -Destination $staging
    Copy-Item -LiteralPath (Join-Path $root 'README.pt-BR.md') -Destination $staging
    Copy-Item -LiteralPath (Join-Path $root 'README.en.md') -Destination $staging
    Write-Inventory $staging

    if ($LauncherOnly) {
        Write-LauncherArchive $staging $temporaryArchive
        [IO.File]::Move($temporaryArchive, $finalArchive)
        Write-Output $finalArchive
    } else {
        [IO.Directory]::Move($staging, $finalFolder)
        Write-Output $finalFolder
    }
} finally {
    if (Test-Path -LiteralPath $temporaryArchive -PathType Leaf) {
        Remove-Item -LiteralPath $temporaryArchive
    }
    if (Test-Path -LiteralPath $staging -PathType Container) {
        $resolved = (Resolve-Path -LiteralPath $staging).Path
        if ($resolved -eq $staging -and (Split-Path -Parent $resolved) -eq $outputItem.FullName) {
            Remove-Item -LiteralPath $resolved -Recurse -Force
        }
    }
}
