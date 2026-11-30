[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Port2008,
    [Parameter(Mandatory)][string]$Port2009,
    [Parameter(Mandatory)][string]$Port2010,
    [Parameter(Mandatory)][string]$Port2011,
    [ValidatePattern('^[A-Za-z0-9][A-Za-z0-9_-]*$')][string]$Name = 'Collection-local'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$out = Join-Path $root 'out'
$launcher = Join-Path $out 'launcher\Release\Collection.exe'
$target = Join-Path $out $Name
$sources = @{ 2008 = $Port2008; 2009 = $Port2009; 2010 = $Port2010; 2011 = $Port2011 }
$externalMedia = @{}
if (-not (Test-Path -LiteralPath $launcher -PathType Leaf)) { throw 'Compile o launcher Release antes de montar a colecao.' }
if (Test-Path -LiteralPath $target) { throw "Destino existente: $target. Informe outro nome." }

foreach ($year in 2008..2011) {
    $source = Get-Item -LiteralPath $sources[$year]
    if (-not $source.PSIsContainer -or ($source.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
        throw "Port $year precisa ser um diretorio comum."
    }
    if ($out.StartsWith($source.FullName.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase) -or
        $out -ieq $source.FullName) { throw 'A origem nao pode conter a saida.' }
    foreach ($file in "svr$year.exe", 'rexruntime.dll', 'rexgpu-xenos.dll') {
        if (-not (Test-Path -LiteralPath (Join-Path $source.FullName $file) -PathType Leaf)) {
            throw "Port $year sem $file."
        }
    }
    $sources[$year] = $source.FullName
    if ($year -in 2009,2010 -and (Get-ChildItem -LiteralPath $source.FullName -File -Filter '*.iso' | Select-Object -First 1)) {
        $externalMedia[$year] = (& "$PSScriptRoot/Resolve-CollectionIso.ps1" -Title $year -Directory $source.FullName).FullName
    }
}

$stage = Join-Path $out ('.installed-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $stage | Out-Null
try {
    foreach ($year in 2008..2011) {
        $source = $sources[$year]
        $destination = Join-Path $stage "ports\$year"
        $exclude = @('/XF', '*.log', "svr$year-game.txt")
        if ($externalMedia.ContainsKey($year)) { $exclude += '*.iso' }
        if ($year -eq 2011) { $exclude += '*.iso', '*.xiso', 'launcher.ini', '/XD', 'Android', 'logs' }
        robocopy $source $destination /E /XJ /SL /R:1 /W:1 /MT:8 /NFL /NDL /NJH /NP @exclude | Out-Host
        if ($LASTEXITCODE -ge 8) { throw "Falha na copia do SvR $year." }
        $link = Get-ChildItem -LiteralPath $destination -Force -Recurse -Attributes ReparsePoint | Select-Object -First 1
        if ($link) { throw "A copia do SvR $year inclui um link. Use arquivos regulares para manter o isolamento." }
    }
    Copy-Item -LiteralPath $launcher, (Join-Path $PSScriptRoot 'CREDITS.md'), (Join-Path $PSScriptRoot 'Update-Collection.ps1') -Destination $stage
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'Update-Ports.ps1') -Destination $stage
    $licenses = Join-Path $stage 'licenses'
    New-Item -ItemType Directory -Path $licenses | Out-Null
    Copy-Item -LiteralPath (Join-Path $root 'launcher\cogbox\LICENSE') -Destination (Join-Path $licenses 'COGBox-Launcher-MIT.txt')
    Copy-Item -LiteralPath (Join-Path $root 'launcher\cogbox\miniz\LICENSE') -Destination (Join-Path $licenses 'miniz-LICENSE.txt')
    Copy-Item -LiteralPath (Join-Path $root 'media\vendor\LICENSE') -Destination (Join-Path $licenses 'COGBox-Media-MIT.txt')
    foreach ($year in 2008..2011) {
        if ($externalMedia.ContainsKey($year)) {
            $set = Start-Process -FilePath (Join-Path $stage 'Collection.exe') -WorkingDirectory $stage -ArgumentList @('--set-media', "$year", ('"{0}"' -f $externalMedia[$year])) -Wait -PassThru
            if ($set.ExitCode -ne 0) { throw "Nao foi possivel cadastrar a ISO externa do SvR $year." }
        }
        $check = Start-Process -FilePath (Join-Path $stage 'Collection.exe') -WorkingDirectory $stage -ArgumentList '--check', $year -Wait -PassThru
        if ($check.ExitCode -ne 0) { throw "Midia do SvR $year rejeitada ou ausente (codigo $($check.ExitCode))." }
    }
    [IO.Directory]::Move($stage, $target)
    Write-Output $target
} catch {
    Write-Warning "Copia parcial mantida em $stage."
    throw
}
