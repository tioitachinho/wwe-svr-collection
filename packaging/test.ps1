[CmdletBinding()]
param([string]$LauncherExe)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$root = Split-Path -Parent $PSScriptRoot
if (-not $LauncherExe) { $LauncherExe = Join-Path $root 'out\launcher\Release\Collection.exe' }
$launcher = (Get-Item -LiteralPath $LauncherExe).FullName
$package = Join-Path $PSScriptRoot 'package.ps1'
$output = Join-Path $root 'out'
$null = New-Item -ItemType Directory -Path $output -Force
if ((Get-Item -LiteralPath $output).Attributes -band [IO.FileAttributes]::ReparsePoint) {
    throw 'A pasta out deve ser uma pasta normal.'
}
Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem

$testId = 'package-test-' + [guid]::NewGuid().ToString('N')
$scratch = Join-Path $output $testId
$privateOutput = Join-Path $output ($testId + '-local')
$publicOutput = Join-Path $output ($testId + '-public.zip')
New-Item -ItemType Directory -Path $scratch | Out-Null

try {
    $ports = @{}
    foreach ($year in '2007', '2008', '2009', '2010', '2011') {
        $source = Join-Path $scratch $year
        New-Item -ItemType Directory -Path $source | Out-Null
        $files = @("svr$year.exe", 'rexruntime.dll', 'rexgpu-xenos.dll')
        if ($year -eq '2011') {
            $files += @('SvR2011 Launcher.exe', 'SvR2011 Updater.exe', 'rexffmpeg.dll', 'rexmspack.dll')
        } else {
            $files += ('svr{0}_vulkan.exe' -f $year)
        }
        foreach ($file in $files) {
            Copy-Item -LiteralPath $launcher -Destination (Join-Path $source $file)
        }
        $ports[$year] = $source
    }

    $zip = Join-Path $scratch '2008.zip'
    New-Item -ItemType Directory -Path (Join-Path $ports['2008'] 'dlc') | Out-Null
    [IO.Compression.ZipFile]::CreateFromDirectory($ports['2008'], $zip)
    $inputs = @{
        LauncherExe = $launcher
        Port2007 = $ports['2007']
        Port2008 = $zip
        Port2009 = $ports['2009']
        Port2010 = $ports['2010']
        Port2011 = $ports['2011']
        Name = $testId + '-local'
    }

    $localResult = & $package @inputs
    if ($localResult -ne $privateOutput) { throw 'Saida local inesperada.' }
    $localLauncher = Join-Path $localResult 'Collection.exe'
    function Invoke-Collection([string[]]$Arguments, [int]$Expected = 0) {
        $run = Start-Process -FilePath $localLauncher -ArgumentList $Arguments -Wait -PassThru
        if ($run.ExitCode -ne $Expected) { throw "Falha em $Arguments (codigo $($run.ExitCode))." }
    }
    function Assert-Archive([string]$Folder, [string[]]$Names) {
        $files = @(Get-ChildItem -LiteralPath $Folder -File)
        if ($files.Count -ne 1 -or $files[0].Extension -ne '.zip') { throw "Saida ZIP incorreta em $Folder." }
        $zipFile = [IO.Compression.ZipFile]::OpenRead($files[0].FullName)
        try {
            if (Compare-Object $Names @($zipFile.Entries.FullName)) { throw "Entradas incorretas em $Folder." }
            foreach ($entry in $zipFile.Entries) {
                if ($entry.Name -eq 'empty.dat') { $expectedText = '' } else { $expectedText = $entry.Name }
                $reader = [IO.StreamReader]::new($entry.Open())
                try {
                    if ($reader.ReadToEnd() -cne $expectedText) { throw "Conteudo incorreto: $($entry.FullName)." }
                } finally { $reader.Dispose() }
            }
        } finally { $zipFile.Dispose() }
    }
    $inventory = Get-Content -LiteralPath (Join-Path $localResult 'manifest.json') -Raw | ConvertFrom-Json
    foreach ($year in '2007', '2008', '2009', '2010', '2011') {
        $relative = "ports/$year/rexruntime.dll"
        $entry = $inventory.files | Where-Object path -eq $relative
        $hash = (Get-FileHash -LiteralPath (Join-Path $localResult $relative)).Hash.ToLowerInvariant()
        if ($entry.sha256 -ne $hash) { throw "Inventario incorreto: $relative" }
        $port = Join-Path $localResult "ports\$year"
        $saveRoot = if ($year -eq '2011') { 'Saves' } else { 'userdata' }
        $sources = @("$saveRoot/save.dat", "$saveRoot/empty.dat")
        if ($year -eq '2009') { $sources += 'userdata-mods/Test/save.dat' }
        if ($year -eq '2011') { $sources += 'UserData/profile.dat', 'Saves/.info/header.dat' }
        foreach ($relative in $sources + @("$saveRoot/cache/no.dat", "$saveRoot/00000002/no.dat", "$saveRoot/000b0000/no.dat")) {
            $file = Join-Path $port $relative
            $null = New-Item -ItemType Directory -Path (Split-Path -Parent $file) -Force
            $text = if ($relative.EndsWith('/empty.dat')) { '' } else { Split-Path -Leaf $file }
            [IO.File]::WriteAllText($file, $text)
        }
        Invoke-Collection @('--backup-saves', $year)
        Assert-Archive (Join-Path $localResult "backups\$year") $sources

        $latest = Join-Path $localResult "logs\$year\finished"
        $null = New-Item -ItemType Directory -Path $latest -Force
        foreach ($name in 'game.log', 'args.txt', 'result.txt') {
            [IO.File]::WriteAllText((Join-Path $latest $name), $name)
        }
        $running = Join-Path $localResult "logs\$year\running"
        $null = New-Item -ItemType Directory -Path $running
        [IO.File]::WriteAllText((Join-Path $running 'game.log'), 'unfinished')
        Invoke-Collection @('--export-session', $year)
        Assert-Archive (Join-Path $localResult "reports\$year") @('args.txt', 'game.log', 'result.txt')

        $titleIds = @{ '2009' = 0x26; '2010' = 0x44; '2011' = 0x5d }
        if ($titleIds.ContainsKey($year)) {
            $source = Join-Path $scratch 'fixture stfs'
            $bytes = New-Object byte[] 868
            [Text.Encoding]::ASCII.GetBytes('LIVE').CopyTo($bytes, 0)
            $bytes[0x347] = 2
            ([byte[]]@(0x54, 0x51, 8, 0xff)).CopyTo($bytes, 0x360)
            [IO.File]::WriteAllBytes($source, $bytes)
            Invoke-Collection @('--import-dlc', $year, ('"{0}"' -f $source)) 8
            $bytes[0x363] = $titleIds[$year]
            [IO.File]::WriteAllBytes($source, $bytes)
            Invoke-Collection @('--import-dlc', $year, ('"{0}"' -f $source))
            $copied = Join-Path $port 'dlc\fixture stfs'
            if ((Get-FileHash -LiteralPath $source).Hash -ne (Get-FileHash -LiteralPath $copied).Hash) {
                throw "Copia de DLC incorreta para $year."
            }
            $bytes[0x10] = 1
            [IO.File]::WriteAllBytes($source, $bytes)
            Invoke-Collection @('--import-dlc', $year, ('"{0}"' -f $source)) 8
            if ([IO.File]::ReadAllBytes($copied)[0x10] -ne 0) { throw 'DLC existente sobrescrito.' }
        }
    }

    $archivePath = & $package -LauncherOnly -LauncherExe $launcher -Name ($testId + '-public')
    $archive = [IO.Compression.ZipFile]::OpenRead($archivePath)
    try {
        if (-not $archive.GetEntry('Collection.exe')) { throw 'Launcher ausente do ZIP publico.' }
        if (-not $archive.GetEntry('licenses/miniz-LICENSE.txt')) { throw 'Licenca miniz ausente.' }
        if (-not $archive.GetEntry('licenses/miniz-Unlicense.txt')) { throw 'Aviso Unlicense do miniz ausente.' }
        if (-not $archive.GetEntry('LICENSE') -or -not $archive.GetEntry('licenses/COGBox-MIT.txt')) { throw 'Aviso MIT do projeto/COGBox ausente.' }
        $minizLicense = [IO.StreamReader]::new($archive.GetEntry('licenses/miniz-LICENSE.txt').Open())
        try { if (-not $minizLicense.ReadToEnd().Contains('Copyright 2016 Martin Raiber')) { throw 'Aviso de copyright do miniz incompleto.' } }
        finally { $minizLicense.Dispose() }
        foreach ($required in 'README.pt-BR.md', 'README.en.md', 'CREDITS.md', 'licenses/miniz-Unlicense.txt') {
            if (-not $archive.GetEntry($required)) { throw "Documento obrigatorio ausente: $required" }
        }
        $creditsReader = [IO.StreamReader]::new($archive.GetEntry('CREDITS.md').Open())
        try {
            $credits = $creditsReader.ReadToEnd()
            if (-not $credits.Contains('43b3a4bb5fca92f0d7dae67d42a06bf5f821e12c') -or
                -not $credits.Contains('Martin Raiber') -or -not $credits.Contains('Unlicense')) {
                throw 'Creditos/avisos dos componentes estaticos incompletos.'
            }
        } finally { $creditsReader.Dispose() }
        if ($archive.Entries | Where-Object { $_.FullName -match 'ports[/\\].+|\.(iso|xex|dll)$' }) {
            throw 'Port, dependencia ou midia no ZIP publico.'
        }
        $reader = [IO.StreamReader]::new($archive.GetEntry('manifest.json').Open())
        try {
            $inventory = $reader.ReadToEnd() | ConvertFrom-Json
        } finally {
            $reader.Dispose()
        }
        foreach ($file in $inventory.files) {
            $zipEntry = $archive.GetEntry($file.path)
            if ($zipEntry.Length -ne $file.size) { throw "Tamanho no ZIP publicado: $($file.path)" }
            $stream = $zipEntry.Open()
            try {
                $hash = (Get-FileHash -InputStream $stream).Hash.ToLowerInvariant()
            } finally {
                $stream.Dispose()
            }
            if ($hash -ne $file.sha256) { throw "Hash no ZIP publicado: $($file.path)" }
        }
    } finally {
        $archive.Dispose()
    }

    $inputs.Name = $testId + '-unsafe'
    $maliciousZip = Join-Path $scratch 'unsafe.zip'
    $archive = [IO.Compression.ZipFile]::Open($maliciousZip, [IO.Compression.ZipArchiveMode]::Create)
    try { $archive.CreateEntry('../escape.txt') | Out-Null } finally { $archive.Dispose() }
    $inputs.Port2008 = $maliciousZip
    try {
        $null = & $package @inputs
        throw 'ZIP com caminho invalido foi aceito.'
    } catch {
        if ($_.Exception.Message -notlike 'Caminho invalido no pacote:*') { throw }
    }

    $inputs.Name = $testId + '-media'
    $inputs.Port2008 = $ports['2008']
    New-Item -ItemType File -Path (Join-Path $inputs.Port2008 'game.iso') | Out-Null
    try {
        $null = & $package @inputs
        throw 'Uma imagem de disco entrou no pacote.'
    } catch {
        if ($_.Exception.Message -notlike 'Midia ou dados pessoais encontrados na entrada:*') { throw }
    }

    Write-Output 'Pacote local, inventario SHA-256, ZIP sem ports e rejeicoes de ZIP inseguro/midia: OK.'
    Write-Output 'Backup e diagnostico ZIP por titulo e importacao STFS para 2009, 2010 e 2011: OK.'
} finally {
    foreach ($path in $scratch, $privateOutput, $publicOutput) {
        if (-not (Test-Path -LiteralPath $path)) { continue }
        $resolved = (Resolve-Path -LiteralPath $path).Path
        if ($resolved -eq $path -and (Split-Path -Parent $resolved) -eq $output) {
            Remove-Item -LiteralPath $resolved -Recurse -Force
        }
    }
}
