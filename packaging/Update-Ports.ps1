[CmdletBinding(DefaultParameterSetName='Apply')]
param(
    [Parameter(Mandatory, ParameterSetName='Apply')][string]$Plan,
    [Parameter(Mandatory, ParameterSetName='Recover')][switch]$Recover,
    [Parameter(Mandatory, ParameterSetName='Rollback')][switch]$Rollback,
    [string]$Installation
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
if (-not ('WweCollection.PortFiles' -as [type])) {
    Add-Type -Namespace WweCollection -Name PortFiles -MemberDefinition @'
[System.Runtime.InteropServices.DllImport("kernel32.dll", CharSet=System.Runtime.InteropServices.CharSet.Unicode, SetLastError=true)]
public static extern bool MoveFileEx(string source, string target, uint flags);
'@
}

# Sem -Installation: a pasta do proprio script ($PSScriptRoot como padrao do param chega vazio com CmdletBinding no PS 5.1).
if (-not $Installation) { $Installation = Split-Path -Parent $MyInvocation.MyCommand.Definition }
$root = (Get-Item -LiteralPath $Installation).FullName
$ports = Join-Path $root 'ports'
$state = Join-Path $root '.port-update'
$journal = Join-Path $state 'journal.json'
$pending = Join-Path $state 'pending'

function Assert-SafePath([string]$Path) {
    for ($cursor = $Path; $cursor; $cursor = Split-Path -Parent $cursor) {
        $item = Get-Item -LiteralPath $cursor -Force -ErrorAction SilentlyContinue
        if ($item -and ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
            throw "Redirecionamento recusado: $cursor"
        }
    }
}

function Publish-File([string]$From, [string]$To) {
    Assert-SafePath $From
    Assert-SafePath $To
    if (-not [WweCollection.PortFiles]::MoveFileEx($From, $To, 9)) {
        throw [ComponentModel.Win32Exception]::new([Runtime.InteropServices.Marshal]::GetLastWin32Error())
    }
}

function Save-Journal($Record) {
    $draft = $journal + '.next'
    Write-DurableText $draft ($Record | ConvertTo-Json -Depth 8)
    Publish-File $draft $journal
}

function Write-DurableText([string]$Path, [string]$Value) {
    Assert-SafePath $Path
    $file = [IO.File]::Open($Path, 'Create', 'Write', 'None')
    try {
        $bytes = [Text.Encoding]::UTF8.GetBytes($Value)
        $file.Write($bytes, 0, $bytes.Length)
        $file.Flush($true)
    } finally { $file.Dispose() }
}

function Get-Target([string]$Title, [string]$Relative) {
    if ($Title -notmatch '^20(07|08|09|10|11)$' -or $Relative -notmatch '^[a-zA-Z0-9_. -]+\.(exe|dll)$') {
        throw "Caminho de binario fora do escopo: $Title/$Relative"
    }
    if ($Relative -notmatch '^(?:svr20(?:07|08|09|10|11)(?:_vulkan)?|SvR2011 (?:Launcher|Updater))\.exe$' -and
        $Relative -notmatch '^(?:rex[a-z0-9_-]+|dxcompiler|dxil|d3d12core|SDL3|nvngx_dlss|msvcp140(?:_atomic_wait)?|vcruntime140(?:_1)?)\.dll$') {
        throw "Binario sem escopo gerenciado: $Relative"
    }
    if ($Relative -match '^svr(20\d\d)' -and $Matches[1] -ne $Title) { throw 'Executavel de outro titulo.' }
    $target = Join-Path (Join-Path $ports $Title) $Relative
    Assert-SafePath $target
    return $target
}

function Assert-Hash([string]$Path, [string]$Expected) {
    if ($Expected -notmatch '^[a-fA-F0-9]{64}$' -or
        (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash -ine $Expected) {
        throw "Integridade invalida: $Path"
    }
}

function Assert-Pe64([string]$Path) {
    $reader = [IO.BinaryReader]::new([IO.File]::OpenRead($Path))
    try {
        if ($reader.BaseStream.Length -lt 70 -or $reader.ReadUInt16() -ne 0x5a4d) { throw "PE invalido: $Path" }
        $reader.BaseStream.Position = 60
        $offset = $reader.ReadUInt32()
        if ($offset -gt $reader.BaseStream.Length - 6) { throw "PE invalido: $Path" }
        $reader.BaseStream.Position = $offset
        if ($reader.ReadUInt32() -ne 0x4550 -or $reader.ReadUInt16() -ne 0x8664) { throw "PE x64 invalido: $Path" }
    } finally { $reader.Dispose() }
}

function Set-ManagedFile($Record, $Entry, [bool]$Undo) {
    $target = Get-Target $Entry.title $Entry.path
    $work = Join-Path $state $Record.id
    $digest = if ($Undo) { $Entry.before } else { $Entry.after }
    $other = if ($Undo) { $Entry.after } else { $Entry.before }
    $current = if (Test-Path -LiteralPath $target -PathType Leaf) { (Get-FileHash -LiteralPath $target).Hash } else { '' }
    if ($current -eq $digest) { return }
    if ($current -ne $other) { throw "Arquivo alterado fora da transacao: $target" }
    if (-not $digest) {
        [IO.File]::Delete($target)
        return
    }
    $kind = if ($Undo) { 'before' } else { 'after' }
    $payload = Join-Path $work "$kind\$($Entry.title)\$($Entry.path)"
    Assert-SafePath $payload
    Assert-Hash $payload $digest
    $temporary = Join-Path $work 'publish.tmp'
    Assert-SafePath $temporary
    $input = [IO.File]::OpenRead($payload)
    try {
        $output = [IO.File]::Open($temporary, 'Create', 'Write', 'None')
        try { $input.CopyTo($output); $output.Flush($true) } finally { $output.Dispose() }
    } finally { $input.Dispose() }
    Publish-File $temporary $target
}

function Restore-Transaction($Record) {
    Write-DurableText $pending $Record.id
    $Record.phase = 'rolling-back'
    Save-Journal $Record
    foreach ($entry in $Record.entries) { Set-ManagedFile $Record $entry $true }
    $Record.phase = 'rolled-back'
    Save-Journal $Record
    [IO.File]::Delete($pending)
}

Assert-SafePath $state
if (-not (Test-Path -LiteralPath (Join-Path $root 'Collection.exe') -PathType Leaf) -or
    -not (Test-Path -LiteralPath $ports -PathType Container)) { throw 'Montagem privada invalida.' }
$lockPath = Join-Path $root 'Collection.update.lock'
Assert-SafePath $lockPath
$lock = [IO.File]::Open($lockPath, 'OpenOrCreate', 'ReadWrite', 'None')
try {
    foreach ($process in Get-Process -ErrorAction SilentlyContinue) {
        if ($process.Path -and $process.Path.StartsWith($ports + '\', [StringComparison]::OrdinalIgnoreCase)) {
            throw 'Feche os ports da montagem antes de atualizar.'
        }
    }
    $null = New-Item -ItemType Directory -Path $state -Force
    Assert-SafePath $journal
    Assert-SafePath $pending
    $last = if (Test-Path -LiteralPath $journal) { Get-Content -LiteralPath $journal -Raw | ConvertFrom-Json }
    if ($last -and ($last.id -notmatch '^[a-f0-9]{32}$' -or
        $last.phase -notin 'applying','committed','rolling-back','rolled-back')) { throw 'Diario invalido.' }
    if ($Recover -or $Rollback) {
        if ($last -and ($last.phase -in 'applying','rolling-back' -or ($Rollback -and $last.phase -eq 'committed'))) {
            Restore-Transaction $last
        } elseif ($last -and $last.phase -in 'committed','rolled-back') {
            [IO.File]::Delete($pending)
        }
        return
    }
    if ($last -and $last.phase -in 'applying','rolling-back') { throw 'Transacao interrompida. Execute -Recover.' }

    $manifestPath = (Get-Item -LiteralPath $Plan).FullName
    $manifest = Get-Content -LiteralPath $manifestPath -Raw | ConvertFrom-Json
    if ($manifest.schema -ne 1) { throw 'Schema do plano desconhecido.' }
    $record = [pscustomobject]@{ id = [guid]::NewGuid().ToString('N'); phase = 'applying'; entries = @() }
    $seen = @{}
    foreach ($package in $manifest.packages) {
        $title = [string]$package.title
        if ($seen.ContainsKey($title) -or $title -notmatch '^20(07|08|09|10|11)$') { throw 'Titulo duplicado ou desconhecido.' }
        $seen[$title] = $true
        $folder = Join-Path $ports $title
        if (-not (Test-Path -LiteralPath (Join-Path $folder "svr$title.exe") -PathType Leaf)) { throw "Port ausente: $title" }
        $zipPath = if ([IO.Path]::IsPathRooted($package.zip)) { [string]$package.zip }
            else { Join-Path (Split-Path -Parent $manifestPath) $package.zip }
        $stream = [IO.File]::Open($zipPath, 'Open', 'Read', 'Read')
        try {
            if ((Get-FileHash -InputStream $stream).Hash -ine $package.sha256) { throw "SHA-256 incorreto: $title" }
            $stream.Position = 0
            $zip = [IO.Compression.ZipArchive]::new($stream, 'Read', $true)
            try {
                $names = @{}
                foreach ($file in $package.files) {
                    $target = Get-Target $title $file.path
                    if ($names.ContainsKey($file.path)) { throw 'Destino duplicado.' }
                    $names[$file.path] = $true
                    $matchesInZip = @($zip.Entries | Where-Object FullName -CEQ $file.entry)
                    if ($matchesInZip.Count -ne 1 -or $matchesInZip[0].Name -ine $file.path -or
                        $matchesInZip[0].Length -gt 512MB) { throw 'Entrada de ZIP invalida.' }
                    $work = Join-Path $state $record.id
                    $after = Join-Path $work "after\$title\$($file.path)"
                    $null = New-Item -ItemType Directory -Path (Split-Path -Parent $after) -Force
                    [IO.Compression.ZipFileExtensions]::ExtractToFile($matchesInZip[0], $after, $false)
                    Assert-Hash $after $file.sha256
                    Assert-Pe64 $after
                    $beforeHash = ''
                    if (Test-Path -LiteralPath $target -PathType Leaf) {
                        $before = Join-Path $work "before\$title\$($file.path)"
                        $null = New-Item -ItemType Directory -Path (Split-Path -Parent $before) -Force
                        [IO.File]::Copy($target, $before)
                        $backup = [IO.File]::Open($before, 'Open', 'ReadWrite', 'None')
                        try { $backup.Flush($true) } finally { $backup.Dispose() }
                        $beforeHash = (Get-FileHash -LiteralPath $before).Hash
                    }
                    $record.entries += [pscustomobject]@{ title = $title; path = $file.path; before = $beforeHash; after = $file.sha256 }
                }
                $required = @("svr$title.exe", 'rexruntime.dll', 'rexgpu-xenos.dll')
                if ($title -ne '2011') { $required += "svr${title}_vulkan.exe" }
                else { $required += @('rexffmpeg.dll','rexmspack.dll','SvR2011 Launcher.exe','SvR2011 Updater.exe') }
                foreach ($name in $required) {
                    if (-not $names.ContainsKey($name)) { throw "Inventario incompleto para $title ($name)." }
                }
            } finally { $zip.Dispose() }
        } finally { $stream.Dispose() }
    }
    if (-not $record.entries.Count) { throw 'Plano vazio.' }
    Save-Journal $record
    Write-DurableText $pending $record.id
    try {
        foreach ($entry in $record.entries) { Set-ManagedFile $record $entry $false }
        $record.phase = 'committed'
        Save-Journal $record
        [IO.File]::Delete($pending)
    } catch {
        Restore-Transaction $record
        throw
    }
} finally {
    $lock.Dispose()
}
