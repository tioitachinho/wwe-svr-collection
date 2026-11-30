[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Port2008,
    [Parameter(Mandatory)][string]$Port2009,
    [Parameter(Mandatory)][string]$Port2010,
    [Parameter(Mandatory)][string]$Port2011
)

$ErrorActionPreference = 'Stop'
$installations = @{
    2008 = $Port2008
    2009 = $Port2009
    2010 = $Port2010
    2011 = $Port2011
}

function Get-PeMachine([string]$Path) {
    $reader = [IO.BinaryReader]::new([IO.File]::OpenRead($Path))
    try {
        if ($reader.BaseStream.Length -lt 64 -or $reader.ReadUInt16() -ne 0x5a4d) { return 'invalid' }
        $reader.BaseStream.Position = 60
        $header = $reader.ReadUInt32()
        if ($header -gt $reader.BaseStream.Length - 6) { return 'invalid' }
        $reader.BaseStream.Position = $header
        if ($reader.ReadUInt32() -ne 0x4550) { return 'invalid' }
        return ('{0:X4}' -f $reader.ReadUInt16())
    } finally {
        $reader.Dispose()
    }
}

foreach ($year in 2008, 2009, 2010, 2011) {
    $folder = Get-Item -LiteralPath $installations[$year]
    if (-not $folder.PSIsContainer) { throw "Diretorio de SvR $year esperado." }
    $names = @("svr$year.exe", 'rexruntime.dll', 'rexgpu-xenos.dll')
    if ($year -eq 2011) {
        $names += 'SvR2011 Launcher.exe', 'rexffmpeg.dll', 'rexmspack.dll'
    } else {
        $names += "svr${year}_vulkan.exe", 'dxcompiler.dll', 'dxil.dll'
    }

    foreach ($name in $names) {
        $path = Join-Path $folder.FullName $name
        $exists = Test-Path -LiteralPath $path -PathType Leaf
        $machine = $null
        $version = $null
        $hash = $null
        if ($exists) {
            $machine = Get-PeMachine $path
            $version = (Get-Item -LiteralPath $path).VersionInfo.FileVersion
            $hash = (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash
        }
        [pscustomobject]@{
            Title = $year
            File = $name
            Present = $exists
            Machine = $machine
            Version = $version
            SHA256 = $hash
        }
    }
}
