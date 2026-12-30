[CmdletBinding()]
param(
    [Parameter(Mandatory)][ValidatePattern('^20(07|08|09|10)$')][string]$Title,
    [Parameter(Mandatory)][string]$Zip,
    [Parameter(Mandatory)][ValidatePattern('^[a-fA-F0-9]{64}$')][string]$Sha256,
    [string]$Installation
)
# WWE SmackDown vs. Raw Collection - instala a release oficial de um port 2007-2010 baixada pela interface (botao
# ATUALIZAR PORT). Monta o plano do Update-Ports.ps1 com os programas da raiz do ZIP (os mesmos nomes que ele aceita)
# e o executa: troca transacional, com copia anterior e volta automatica em caso de erro. ISO, saves, TOML, DLC, mods e
# musicas nao estao no plano e ficam como estao. O 2011 usa o atualizador do proprio port (SvR2011 Updater.exe).
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
if (-not $Installation) { $Installation = Split-Path -Parent $MyInvocation.MyCommand.Definition }
$root = (Get-Item -LiteralPath $Installation).FullName
$zipPath = (Get-Item -LiteralPath $Zip).FullName
if ((Get-FileHash -LiteralPath $zipPath -Algorithm SHA256).Hash -ine $Sha256) { throw 'SHA-256 do ZIP nao confere com o da release.' }
# (os mesmos padroes de Get-Target no Update-Ports.ps1)
$exe = '^(?:svr20(?:07|08|09|10|11)(?:_vulkan)?|SvR2011 (?:Launcher|Updater))\.exe$'
$dll = '^(?:rex[a-z0-9_-]+|dxcompiler|dxil|d3d12core|SDL3|nvngx_dlss|msvcp140(?:_atomic_wait)?|vcruntime140(?:_1)?)\.dll$'
$files = @()
$stream = [IO.File]::OpenRead($zipPath)
try {
    $archive = [IO.Compression.ZipArchive]::new($stream, 'Read', $true)
    try {
        foreach ($entry in $archive.Entries) {
            if (-not $entry.Name -or ($entry.FullName -split '/').Count -gt 2) { continue }   # raiz (ou uma pasta de topo)
            if ($entry.Name -notmatch $exe -and $entry.Name -notmatch $dll) { continue }
            if ($entry.Name -match '^svr(20\d\d)' -and $Matches[1] -ne $Title) { continue }
            $sha = [Security.Cryptography.SHA256]::Create()
            $in = $entry.Open()
            try { $hash = ([BitConverter]::ToString($sha.ComputeHash($in))).Replace('-', '') } finally { $in.Dispose(); $sha.Dispose() }
            $files += [pscustomobject]@{ path = $entry.Name; entry = $entry.FullName; sha256 = $hash }
        }
    } finally { $archive.Dispose() }
} finally { $stream.Dispose() }
if (-not ($files | Where-Object path -eq "svr$Title.exe")) { throw "O ZIP nao tem svr$Title.exe." }
$state = Join-Path $root '.port-update'
$null = New-Item -ItemType Directory -Path $state -Force
$plan = Join-Path $state "plano-$Title.json"
$json = [pscustomobject]@{ schema = 1; packages = @([pscustomobject]@{ title = $Title; zip = $zipPath; sha256 = $Sha256; files = $files }) } |
    ConvertTo-Json -Depth 6
[IO.File]::WriteAllText($plan, $json, [Text.UTF8Encoding]::new($false))
& (Join-Path $root 'Update-Ports.ps1') -Plan $plan -Installation $root
