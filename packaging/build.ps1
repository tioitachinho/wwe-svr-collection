[CmdletBinding()]
param(
    [ValidatePattern('^Visual Studio [0-9]+ [0-9]+$')]
    [string]$Generator,
    [ValidateSet('Debug', 'Release', 'RelWithDebInfo')]
    [string]$Configuration = 'Release',
    [ValidateRange(1, 64)]
    [int]$Jobs = 1
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$root = Split-Path -Parent $PSScriptRoot
$source = Join-Path $root 'launcher'
$build = Join-Path $root 'out\launcher'

if (-not $Generator) {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (-not (Test-Path -LiteralPath $vswhere)) {
        throw 'Visual Studio Build Tools com MSVC x64 e Windows SDK sao obrigatorios.'
    }
    $vsVersion = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationVersion
    if (-not $vsVersion) { throw 'MSVC para x64 nao encontrado.' }
    switch (([version]$vsVersion).Major) {
        18 { $Generator = 'Visual Studio 18 2026' }
        17 { $Generator = 'Visual Studio 17 2022' }
        default { throw "Visual Studio sem gerador conhecido: $vsVersion. Informe -Generator." }
    }
}

& cmake -S $source -B $build -G $Generator -A x64
if ($LASTEXITCODE -ne 0) { throw 'Falha na configuracao do launcher.' }

& cmake --build $build --config $Configuration --parallel $Jobs
if ($LASTEXITCODE -ne 0) { throw 'Falha na compilacao do launcher.' }
