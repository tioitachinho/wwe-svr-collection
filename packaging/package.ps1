[CmdletBinding(DefaultParameterSetName = 'Launcher')]
param(
    [Parameter(Mandatory, ParameterSetName = 'Launcher')]
    [switch]$LauncherOnly,

    [Parameter(Mandatory, ParameterSetName = 'Local')]
    [string]$Port2008,
    [Parameter(Mandatory, ParameterSetName = 'Local')]
    [string]$Port2009,
    [Parameter(Mandatory, ParameterSetName = 'Local')]
    [string]$Port2010,
    [Parameter(Mandatory, ParameterSetName = 'Local')]
    [string]$Port2011,

    [Parameter(Mandatory, ParameterSetName = 'FullUi')]
    [switch]$FullUi,
    [Parameter(ParameterSetName = 'FullUi')]
    [string]$ReleaseStaging,

    [Parameter(ParameterSetName = 'Launcher')]
    [Parameter(ParameterSetName = 'Local')]
    [string]$LauncherExe,
    [ValidatePattern('^[A-Za-z0-9][A-Za-z0-9_-]*$')]
    [string]$Name
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$root = Split-Path -Parent $PSScriptRoot
if ($FullUi) {
    if (-not $ReleaseStaging) {
        $ReleaseStaging = Join-Path $root 'out\publication-full-ui-0.1.0\release-staging'
    }
    if (-not $Name) { $Name = 'Collection-Windows-x64-v0_1_0-full-ui-r2' }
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

if ($FullUi) {
    # Pacote completo: binarios ja validados + textos atuais. Nada e recompilado.
    $requiredBinaries = [ordered]@{
        'WWECollection.exe'  = '1965DFCDA33C2C536BF0720977D32E097AD9C401EEB456151838D8A8EAD98B73'
        'Collection.exe'     = '250F2AEBBA6F6D49A1390C62770C347C5AFF31AD407BBEC3BCEC0492EFBB864F'
        'msvcp140.dll'       = $null
        'vcruntime140.dll'   = $null
        'vcruntime140_1.dll' = $null
    }
    $texts = [ordered]@{
        'LICENSE'                = Join-Path $root 'LICENSE'
        'LEGAL.md'               = Join-Path $root 'LEGAL.md'
        'CHANGELOG.md'           = Join-Path $root 'CHANGELOG.md'
        'THIRD_PARTY_NOTICES.md' = Join-Path $root 'THIRD_PARTY_NOTICES.md'
        'README.pt-BR.md'        = Join-Path $root 'README.pt-BR.md'
        'README.en.md'           = Join-Path $root 'README.en.md'
        'CREDITS.md'             = Join-Path $PSScriptRoot 'CREDITS.md'
        'Update-Ports.ps1'       = Join-Path $PSScriptRoot 'Update-Ports.ps1'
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

    $stage = Join-Path $output ('.stage-' + [guid]::NewGuid().ToString('N'))
    $temporaryZip = $stage + '.zip'
    New-Item -ItemType Directory -Path $stage | Out-Null
    try {
        $rows = foreach ($file in $files) {
            Assert-DistributionPath $file.Path
            $destination = Join-Path $stage $file.Path
            [IO.Directory]::CreateDirectory((Split-Path -Parent $destination)) | Out-Null
            [IO.File]::Copy($file.Source, $destination)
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
