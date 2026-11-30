[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
$root = Split-Path -Parent $PSScriptRoot
$out = (Get-Item -LiteralPath (Join-Path $root 'out')).FullName
if ((Get-Item -LiteralPath $out).Attributes -band [IO.FileAttributes]::ReparsePoint) {
    throw 'out deve ser um diretorio normal.'
}
$name = 'profiles-test-' + [guid]::NewGuid().ToString('N')
$work = Join-Path $out $name
$packageName = $name + '-update'
$public = Join-Path $out ($packageName + '.zip')
$launcher = Join-Path $work 'Collection.exe'
$null = New-Item -ItemType Directory -Path $work

function Invoke-Collection([string[]]$Arguments, [int]$Expected = 0) {
    $process = Start-Process -FilePath $launcher -ArgumentList $Arguments -Wait -PassThru
    if ($process.ExitCode -ne $Expected) { throw "Falha em $Arguments, retorno $($process.ExitCode)." }
}

try {
    Copy-Item -LiteralPath (Join-Path $out 'launcher\Release\Collection.exe') -Destination $launcher
    foreach ($year in 2008..2011) {
        $origin = Join-Path $work "origin\$year"
        $inputRelative = if ($year -eq 2011) { 'Saves\.info\fixture' } elseif ($year -eq 2009) {
            'userdata-mods\Mod1\fixture'
        } else { 'userdata\fixture' }
        $data = Join-Path $origin $inputRelative
        $null = New-Item -ItemType Directory -Path (Split-Path -Parent $data) -Force
        [IO.File]::WriteAllText($data, "save-$year")
        Invoke-Collection @('--import-saves', $year, 'fixture', ('"{0}"' -f $origin))
        $relative = if ($year -eq 2011) { Join-Path 'UserData' $inputRelative } else { $inputRelative }
        $restored = Join-Path $work "profiles\fixture-player\$year\$relative"
        if ([IO.File]::ReadAllText($restored) -cne "save-$year") { throw "Importacao incorreta em $year." }
        Invoke-Collection @('--import-saves', $year, 'fixture', ('"{0}"' -f $origin)) 7
        if ([IO.File]::ReadAllText($data) -cne "save-$year") { throw 'Origem alterada.' }

        Invoke-Collection @('--profile', 'fixture')
        Invoke-Collection @('--backup-saves', $year)
        $archive = Get-ChildItem -LiteralPath (Join-Path $work "backups\$year") -Filter '*.zip'
        Invoke-Collection @('--import-saves', $year, 'restored', ('"{0}"' -f $archive.FullName))
        if ([IO.File]::ReadAllText((Join-Path $work "profiles\restored-player\$year\$relative")) -cne "save-$year") {
            throw "Restauracao incorreta em $year."
        }
    }
    $evil = Join-Path $work 'invalid.zip'
    $writer = [IO.Compression.ZipFile]::Open($evil, 'Create')
    try {
        $null = $writer.CreateEntry('userdata/valid.dat')
        $null = $writer.CreateEntry('userdata/../later-invalid.dat')
    } finally { $writer.Dispose() }
    Invoke-Collection @('--import-saves', '2008', 'invalid', ('"{0}"' -f $evil)) 7
    if (Get-ChildItem -LiteralPath (Join-Path $work 'profiles\invalid-player') -Force) {
        throw 'Arquivo publicado por restauracao incompleta.'
    }

    $logs = Join-Path $work 'logs\2011\session'
    $null = New-Item -ItemType Directory -Path $logs -Force
    [IO.File]::WriteAllText((Join-Path $logs 'result.txt'), "exit_code=0")
    [IO.File]::WriteAllText((Join-Path $logs 'system.txt'), "logical_processors=4")
    [IO.File]::WriteAllText((Join-Path $logs 'crash_fixture.txt'), 'native report')
    [IO.File]::WriteAllText((Join-Path $logs 'crash_fixture.dmp'), 'native minidump fixture')
    Invoke-Collection @('--export-session', '2011')
    $report = Get-ChildItem -LiteralPath (Join-Path $work 'reports\2011') -Filter '*.zip'
    $zip = [IO.Compression.ZipFile]::OpenRead($report.FullName)
    try {
        if (-not $zip.GetEntry('system.txt') -or -not $zip.GetEntry('crash_fixture.txt') -or
            $zip.GetEntry('crash_fixture.dmp')) { throw 'Componentes incorretos no relatorio padrao.' }
    } finally { $zip.Dispose() }
    Invoke-Collection @('--export-crash', '2011')
    $archiveWithDump = Get-ChildItem -LiteralPath (Join-Path $work 'reports\2011') -Filter '*.zip' |
        Where-Object FullName -ne $report.FullName
    $zip = [IO.Compression.ZipFile]::OpenRead($archiveWithDump.FullName)
    try {
        if (-not $zip.GetEntry('crash_fixture.dmp')) { throw 'Minidump ausente na exportacao explicita.' }
    } finally { $zip.Dispose() }

    $previous = (Get-FileHash -LiteralPath $launcher).Hash
    $ini = (Get-FileHash -LiteralPath (Join-Path $work 'Collection.ini')).Hash
    $incoming = Join-Path $work 'incoming.exe'
    Copy-Item -LiteralPath $launcher -Destination $incoming
    $stream = [IO.File]::Open($incoming, 'Append')
    try { $stream.WriteByte(15) } finally { $stream.Dispose() }
    $null = & (Join-Path $PSScriptRoot 'package.ps1') -LauncherOnly -LauncherExe $incoming -Name $packageName
    $update = Join-Path $PSScriptRoot 'Update-Collection.ps1'
    try {
        & $update -Installation $work -Package $public -Sha256 ('0' * 64)
        throw 'Hash incorreto aceito.'
    } catch {
        if ($_.Exception.Message -ne 'SHA-256 do pacote incorreto.') { throw }
    }
    & $update -Installation $work -Package $public -Sha256 (Get-FileHash -LiteralPath $public).Hash
    if ((Get-FileHash -LiteralPath $launcher).Hash -ne (Get-FileHash -LiteralPath $incoming).Hash) {
        throw 'Atualizacao do launcher nao aplicada.'
    }
    & $update -Installation $work -Rollback
    if ((Get-FileHash -LiteralPath $launcher).Hash -ne $previous -or
        (Get-FileHash -LiteralPath (Join-Path $work 'Collection.ini')).Hash -ne $ini) {
        throw 'Binario ou dados da colecao divergentes apos rollback.'
    }
    $port = Join-Path $work 'ports\2011'
    $null = New-Item -ItemType Directory -Path $port -Force
    Copy-Item -LiteralPath (Join-Path $out 'launcher\Release\collection_session_test.exe') -Destination (Join-Path $port 'SvR2011 Updater.exe')
    & $update -Installation $work -Port2011 -Package $public -Sha256 (Get-FileHash -LiteralPath $public).Hash
    if (-not (Test-Path -LiteralPath (Join-Path $port 'native-update-marker.txt'))) {
        throw 'ZIP nao encaminhado ao updater nativo.'
    }
    Write-Output 'Importacao/restauracao 4/4, isolamento, diagnostico, atualizacao offline e rollback: OK.'
} finally {
    if (Test-Path -LiteralPath $public) { Remove-Item -LiteralPath $public }
    $resolved = (Resolve-Path -LiteralPath $work).Path
    if ($resolved -eq $work -and (Split-Path -Parent $resolved) -eq $out) {
        Remove-Item -LiteralPath $resolved -Recurse -Force
    }
}
