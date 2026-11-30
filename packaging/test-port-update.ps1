$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$out = (Resolve-Path (Join-Path $root 'out')).Path
$work = Join-Path $out ('port-update-test-' + [guid]::NewGuid().ToString('N'))
$exe = Join-Path $out 'launcher\Release\Collection.exe'
$null = New-Item -ItemType Directory -Path $work
Copy-Item $exe (Join-Path $work 'Collection.exe')
Add-Type -AssemblyName System.IO.Compression.FileSystem
$plan = @{ schema=1; packages=@() }
foreach ($title in 2008..2011) {
    $port = Join-Path $work "ports\$title"
    $source = Join-Path $work "package-$title"
    $null = New-Item -ItemType Directory -Path $port,$source -Force
    $names = @("svr$title.exe",'rexruntime.dll','rexgpu-xenos.dll')
    if ($title -eq 2011) { $names += @('SvR2011 Launcher.exe','SvR2011 Updater.exe','rexffmpeg.dll','rexmspack.dll') }
    else { $names += "svr${title}_vulkan.exe" }
    $package = @{ title=$title; zip="$title.zip"; files=@() }
    foreach ($name in $names) {
        Copy-Item $exe (Join-Path $port $name)
        $target = Join-Path $source $name
        Copy-Item $exe $target
        $stream = [IO.File]::Open($target,'Append')
        try { $stream.WriteByte(42) } finally { $stream.Dispose() }
        $package.files += @{ path=$name; entry=$name; sha256=(Get-FileHash $target).Hash }
    }
    Set-Content -LiteralPath (Join-Path $port 'svr.toml') -Value 'preserve'
    $zip = Join-Path $work $package.zip
    [IO.Compression.ZipFile]::CreateFromDirectory($source,$zip)
    $package.sha256 = (Get-FileHash $zip).Hash
    $plan.packages += $package
}
$pad = Join-Path $work 'ports\2011\svr2011.toml'
Set-Content -LiteralPath $pad -Value 'pad_map_p1 = "a=x,x=a"','pad_map_p2 = ""'
$launcher = Join-Path $work 'Collection.exe'
$result = Start-Process -FilePath $launcher -ArgumentList '--sync-pad-layouts','2011' -Wait -PassThru
if ($result.ExitCode -ne 0) { throw 'Importacao de controles recusou mapa valido.' }
$ini = Get-Content -LiteralPath (Join-Path $work 'Collection.ini') -Raw
if ($ini -notmatch 'pad_map_p1 = a=x,x=a') { throw 'Layout fisico nao persistido.' }
Set-Content -LiteralPath $pad -Value 'pad_map_p1 = "a=x"'
$result = Start-Process -FilePath $launcher -ArgumentList '--sync-pad-layouts','2011' -Wait -PassThru
if ($result.ExitCode -ne 4 -or (Get-Content -LiteralPath (Join-Path $work 'Collection.ini') -Raw) -cne $ini) {
    throw 'Permutacao incompleta alterou o perfil.'
}
$planFile = Join-Path $work 'plan.json'
$update = Join-Path $PSScriptRoot 'Update-Ports.ps1'
$plan | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $planFile
$old = (Get-FileHash $exe).Hash
& $update -Plan $planFile -Installation $work
foreach ($package in $plan.packages) {
    foreach ($file in $package.files) {
        if ((Get-FileHash (Join-Path $work "ports\$($package.title)\$($file.path)")).Hash -ne $file.sha256) {
            throw 'Update incompleto.'
        }
    }
}
$journalFile = Join-Path $work '.port-update\journal.json'
$journal = Get-Content -LiteralPath $journalFile -Raw | ConvertFrom-Json
if ($journal.phase -ne 'committed') { throw 'Commit ausente.' }
& $update -Rollback -Installation $work
# Simulate termination after publication of one file from a prepared batch.
$entry = $journal.entries[0]
Copy-Item -LiteralPath (Join-Path $work ".port-update\$($journal.id)\after\$($entry.title)\$($entry.path)") -Destination (Join-Path $work "ports\$($entry.title)\$($entry.path)") -Force
$journal.phase = 'applying'
$journal | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $journalFile
Set-Content -LiteralPath (Join-Path $work '.port-update\pending') -Value $journal.id
& $update -Recover -Installation $work
& $update -Recover -Installation $work
foreach ($entry in $journal.entries) {
    if ((Get-FileHash (Join-Path $work "ports\$($entry.title)\$($entry.path)")).Hash -ne $old) { throw 'Rollback incompleto.' }
    if ((Get-Content (Join-Path $work "ports\$($entry.title)\svr.toml")) -ne 'preserve') { throw 'Dados alterados.' }
}
$plan.packages[-1].sha256 = '0' * 64
$plan | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $planFile
try {
    & $update -Plan $planFile -Installation $work
    throw 'Hash incorreto aceito.'
} catch {
    if ($_.Exception.Message -notlike 'SHA-256 incorreto:*') { throw }
}
if ((Get-FileHash (Join-Path $work 'ports\2008\svr2008.exe')).Hash -ne $old) { throw 'Preflight alterou o destino.' }
'Atualizacao 4/4, rollback, recuperacao repetivel e recusa de ZIP incorreto: OK.'
$resolved = (Resolve-Path -LiteralPath $work).Path
if ($resolved -eq $work -and (Split-Path -Parent $resolved) -eq $out) {
    Remove-Item -LiteralPath $work -Recurse -Force
}
