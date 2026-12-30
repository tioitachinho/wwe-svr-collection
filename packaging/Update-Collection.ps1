[CmdletBinding(DefaultParameterSetName = 'Update')]
param(
    [Parameter(Mandatory, ParameterSetName = 'Update')][string]$Package,
    [Parameter(Mandatory, ParameterSetName = 'Update')]
    [ValidatePattern('^[a-fA-F0-9]{64}$')][string]$Sha256,
    [Parameter(Mandatory, ParameterSetName = 'Rollback')][switch]$Rollback,
    [Parameter(ParameterSetName = 'Update')][switch]$Port2011,
    [string]$Installation
)

# Atualizador offline da WWE SmackDown vs. Raw Collection.
# - Confere o SHA-256 do ZIP e cada arquivo listado em SHA256SUMS.csv (ou manifest.json, pacotes antigos).
# - Extrai para uma pasta temporaria na propria instalacao, guarda copia dos arquivos substituidos
#   em update-backups\<data> e troca cada arquivo com MoveFileEx.
# - Nunca toca em arquivos fora do manifesto: configuracoes, perfis, saves, logs e covers ficam intactos.
# - Atualiza tambem os programas dos ports em ports\<ano> listados no manifesto. A ISO, a extracao do 2011, saves,
#   DLC, mods, musicas e o TOML/cache de cada port nunca sao substituidos (o TOML e o cache so sao criados se faltarem).
# - -Rollback restaura o backup mais recente ainda nao restaurado.

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
if (-not ('WweCollection.UpdateFiles' -as [type])) {
    Add-Type -Namespace WweCollection -Name UpdateFiles -MemberDefinition @'
[System.Runtime.InteropServices.DllImport("kernel32.dll", CharSet = System.Runtime.InteropServices.CharSet.Unicode, SetLastError = true)]
public static extern bool MoveFileEx(string source, string target, uint flags);
'@
}

# Sem -Installation: a pasta do proprio script. ($PSScriptRoot como padrao do param chegava vazio ao rodar o script
# instalado com powershell.exe -File, e a atualizacao parava antes de comecar.)
if (-not $Installation) { $Installation = Split-Path -Parent $MyInvocation.MyCommand.Definition }
if (-not $Installation) { $Installation = (Get-Location).Path }
$root = (Get-Item -LiteralPath $Installation).FullName.TrimEnd('\')
$exe = Join-Path $root 'Collection.exe'
if (-not (Test-Path -LiteralPath $exe -PathType Leaf)) { throw 'Collection.exe ausente.' }
$backupRoot = Join-Path $root 'update-backups'
$maxManifestBytes = 1MB
$maxFileBytes = 256MB

function Move-CollectionFile([string]$Source, [string]$Target) {
    # MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH, com os dois nomes no mesmo volume.
    if (-not [WweCollection.UpdateFiles]::MoveFileEx($Source, $Target, 9)) {
        throw [ComponentModel.Win32Exception]::new([Runtime.InteropServices.Marshal]::GetLastWin32Error())
    }
}

function Get-Sha256([string]$Path) {
    return (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash.ToLowerInvariant()
}

function Assert-SafeRelativePath([string]$Path) {
    if (-not $Path -or $Path.Length -gt 200 -or $Path.Contains('\') -or $Path.StartsWith('/') -or $Path.EndsWith('/')) {
        throw "Caminho inseguro no pacote: $Path"
    }
    foreach ($part in $Path -split '/') {
        if (-not $part -or $part -eq '.' -or $part -eq '..' -or
            $part -match '[<>:"|?*\x00-\x1f]|[ .]$' -or
            $part -match '^(CON|PRN|AUX|NUL|COM[0-9]|LPT[0-9])(\.|$)') {
            throw "Caminho inseguro no pacote: $Path"
        }
    }
    $parts = @($Path -split '/')
    $first = $parts[0].ToLowerInvariant()
    $extension = [IO.Path]::GetExtension($Path).ToLowerInvariant()
    # Midia do jogo nunca vem num pacote da colecao.
    if ($extension -in '.iso', '.xiso', '.xex', '.xexp', '.img', '.xvd', '.stfs', '.con', '.live', '.pirs', '.pac',
            '.arc', '.bik', '.gpd', '.sav') {
        throw "Midia ou save no pacote: $Path"
    }
    if ($first -eq 'ports') {
        # ports/<ano>/<programa do port>: so os cinco titulos e nunca as pastas de dados de cada port.
        if ($parts.Count -lt 3 -or $parts[1] -notin '2007', '2008', '2009', '2010', '2011') { throw "Caminho de port invalido: $Path" }
        $inner = $parts[2].ToLowerInvariant()
        $marker = $parts.Count -eq 4 -and $parts[3] -like 'PUT YOUR * HERE.txt' -and $inner -in 'dlc', 'mods', 'music'
        if (-not $marker -and ($inner -in 'userdata', 'userdata-mods', 'save_backups', 'saves', 'savebackups', 'dlc', 'mods',
                'music', 'custom movies', 'logs', 'cache', 'assets', 'bundled mods', 'android', '$systemupdate', 'pac',
                'sound', 'movies', 'nxeart', 'reports' -or $inner.StartsWith('.update-'))) {
            throw "Caminho reservado a dados do port no pacote: $Path"
        }
        if ($extension -in '.ini', '.log', '.lock') { throw "Configuracao do port no pacote: $Path" }
        return
    }
    # Dados do usuario e do updater nunca sao substituidos por um pacote.
    if ($first -in 'covers', 'profiles', 'saves', 'save_backups', 'logs', 'reports', 'cache',
            'userdata', 'update-backups', 'media', 'backgrounds' -or
        $extension -in '.ini', '.cfg', '.log', '.lock' -or $first.StartsWith('.update-')) {
        throw "Caminho reservado a dados do usuario no pacote: $Path"
    }
}

# Arquivos que o port reescreve durante o uso (configuracao e cache de pipelines): instalados so quando faltam.
function Test-SeedPath([string]$Path) {
    return $Path -match '^ports/(2007|2008|2009|2010|2011)/(svr\d{4}\.toml|pipelines\.bin)$'
}

# Ports que o jogador atualizou pelo botao "Atualizar port" (WWECollection.ini [Ports] <ano> = <versao>): os programas
# deles ficam; o pacote da colecao traz a versao anterior e nao deve voltar o port para tras.
function Get-UpdatedPorts {
    $years = @{}
    $ini = Join-Path $root 'WWECollection.ini'
    if (-not (Test-Path -LiteralPath $ini -PathType Leaf)) { return $years }
    $section = ''
    foreach ($line in [IO.File]::ReadAllLines($ini)) {
        $t = $line.Trim()
        if ($t -match '^\[(.+)\]$') { $section = $Matches[1]; continue }
        if ($section -eq 'Ports' -and $t -match '^(2007|2008|2009|2010|2011)\s*=\s*\S') { $years[$Matches[1]] = $true }
    }
    return $years
}

function Assert-NotRunning {
    foreach ($name in 'WWECollection', 'Collection') {
        foreach ($process in @(Get-Process -Name $name -ErrorAction SilentlyContinue)) {
            $path = $null
            try { $path = $process.Path } catch { }
            if (-not $path -or $path.StartsWith($root + '\', [StringComparison]::OrdinalIgnoreCase)) {
                throw "$name.exe esta em execucao (PID $($process.Id)). Feche a colecao antes de atualizar."
            }
        }
    }
}

function Assert-NoRedirection([string]$Path) {
    $item = Get-Item -LiteralPath $Path -Force
    if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) {
        throw "Link ou junction nao permitido na instalacao: $Path"
    }
}

function Read-ZipText($Entry) {
    if ($Entry.Length -gt $maxManifestBytes) { throw "Manifesto grande demais: $($Entry.FullName)" }
    $reader = [IO.StreamReader]::new($Entry.Open())
    try { return $reader.ReadToEnd() } finally { $reader.Dispose() }
}

function Get-PackageInventory($Zip) {
    $names = @{}
    foreach ($entry in $Zip.Entries) {
        $key = $entry.FullName.ToLowerInvariant()
        if ($names.ContainsKey($key)) { throw "Entradas duplicadas no pacote: $($entry.FullName)" }
        $names[$key] = $entry
    }

    $sums = @($Zip.Entries | Where-Object FullName -ceq 'SHA256SUMS.csv')
    $json = @($Zip.Entries | Where-Object FullName -ceq 'manifest.json')
    $rows = @()
    $manifestName = $null
    if ($sums.Count -eq 1) {
        $manifestName = 'SHA256SUMS.csv'
        $text = Read-ZipText $sums[0]
        $header = ($text -split "`r?`n")[0].TrimStart([char]0xFEFF)
        if ($header -cne 'Path,SizeBytes,SHA256') { throw 'Cabecalho de SHA256SUMS.csv invalido.' }
        $rows = @(($text -split "`r?`n" | Where-Object { $_ }) | ConvertFrom-Csv | ForEach-Object {
            [pscustomobject]@{ Path = [string]$_.Path; Size = [string]$_.SizeBytes; Sha256 = [string]$_.SHA256 }
        })
    } elseif ($json.Count -eq 1) {
        # Compatibilidade com pacotes -LauncherOnly anteriores.
        $manifestName = 'manifest.json'
        $inventory = (Read-ZipText $json[0]) | ConvertFrom-Json
        $rows = @($inventory.files | ForEach-Object {
            [pscustomobject]@{ Path = [string]$_.path; Size = [string]$_.size; Sha256 = [string]$_.sha256 }
        })
    } else {
        throw 'Pacote da colecao invalido: SHA256SUMS.csv ausente.'
    }

    if ($rows.Count -eq 0) { throw 'Manifesto vazio.' }
    $seen = @{}
    $result = foreach ($row in $rows) {
        Assert-SafeRelativePath $row.Path
        $key = $row.Path.ToLowerInvariant()
        if ($seen.ContainsKey($key)) { throw "Caminho duplicado no manifesto: $($row.Path)" }
        $seen[$key] = $true
        if ($row.Sha256 -notmatch '^[a-fA-F0-9]{64}$') { throw "SHA-256 invalido no manifesto: $($row.Path)" }
        [long]$size = 0
        if (-not [long]::TryParse($row.Size, [ref]$size) -or $size -lt 0 -or $size -gt $maxFileBytes) {
            throw "Tamanho invalido no manifesto: $($row.Path)"
        }
        $found = @($Zip.Entries | Where-Object FullName -ceq $row.Path)
        if ($found.Count -ne 1) { throw "Arquivo do manifesto ausente no pacote: $($row.Path)" }
        if ($found[0].Length -ne $size) { throw "Tamanho divergente no pacote: $($row.Path)" }
        [pscustomobject]@{ Path = $row.Path; Size = $size; Sha256 = $row.Sha256.ToLowerInvariant(); Entry = $found[0] }
    }
    $result = @($result)

    foreach ($entry in $Zip.Entries) {
        $name = $entry.FullName
        if ($name.EndsWith('/')) {
            if ($entry.Length -ne 0) { throw "Entrada de pasta invalida: $name" }
            continue
        }
        if ($name -ceq $manifestName) { continue }
        if (-not $seen.ContainsKey($name.ToLowerInvariant())) { throw "Arquivo fora do manifesto no pacote: $name" }
    }
    if (-not ($result | Where-Object Path -ceq 'Collection.exe')) { throw 'Collection.exe ausente no manifesto.' }
    if ($manifestName -eq 'SHA256SUMS.csv' -and -not ($result | Where-Object Path -ceq 'WWECollection.exe')) {
        throw 'WWECollection.exe ausente no manifesto.'
    }
    return $result
}

function Restore-Backup([string]$Folder) {
    $record = Join-Path $Folder 'backup.csv'
    $rows = @(Import-Csv -LiteralPath $record)
    $undo = Join-Path $Folder 'before-rollback'
    if (Test-Path -LiteralPath $undo) { throw "Backup ja restaurado: $Folder" }
    foreach ($row in $rows) {
        Assert-SafeRelativePath $row.Path
        if ($row.Existed -eq 'True') {
            $saved = Join-Path $Folder ('files\' + $row.Path.Replace('/', '\'))
            if ((Get-Sha256 $saved) -ne $row.OldSha256) { throw "Backup corrompido: $($row.Path)" }
        }
    }
    # Guarda o estado atual antes de restaurar.
    foreach ($row in $rows) {
        $target = Join-Path $root $row.Path.Replace('/', '\')
        if (Test-Path -LiteralPath $target -PathType Leaf) {
            $copy = Join-Path $undo $row.Path.Replace('/', '\')
            [IO.Directory]::CreateDirectory((Split-Path -Parent $copy)) | Out-Null
            [IO.File]::Copy($target, $copy)
        }
    }
    foreach ($row in $rows) {
        $target = Join-Path $root $row.Path.Replace('/', '\')
        if ($row.Existed -eq 'True') {
            $saved = Join-Path $Folder ('files\' + $row.Path.Replace('/', '\'))
            $pending = Join-Path (Split-Path -Parent $target) ('.rollback-' + [guid]::NewGuid().ToString('N'))
            [IO.Directory]::CreateDirectory((Split-Path -Parent $target)) | Out-Null
            [IO.File]::Copy($saved, $pending)
            Move-CollectionFile $pending $target
        } elseif (Test-Path -LiteralPath $target -PathType Leaf) {
            # Arquivo criado pela atualizacao: remove apenas se ainda e o que o pacote instalou.
            if ((Get-Sha256 $target) -eq $row.NewSha256) {
                Remove-Item -LiteralPath $target
            } else {
                Write-Warning "Mantido (alterado apos a atualizacao): $($row.Path)"
            }
        }
    }
    foreach ($row in $rows) {
        if ($row.Existed -eq 'True' -and (Get-Sha256 (Join-Path $root $row.Path.Replace('/', '\'))) -ne $row.OldSha256) {
            throw "Rollback incompleto: $($row.Path)"
        }
    }
}

Assert-NoRedirection $root
$lock = [IO.File]::Open((Join-Path $root 'Collection.update.lock'), 'OpenOrCreate', 'ReadWrite', 'None')
$temporary = $null
try {
    if ($Rollback) {
        Assert-NotRunning
        if (-not (Test-Path -LiteralPath $backupRoot -PathType Container)) { throw 'Nenhum backup de atualizacao encontrado.' }
        Assert-NoRedirection $backupRoot
        $candidate = Get-ChildItem -LiteralPath $backupRoot -Directory | Sort-Object Name -Descending |
            Where-Object {
                (Test-Path -LiteralPath (Join-Path $_.FullName 'backup.csv') -PathType Leaf) -and
                -not (Test-Path -LiteralPath (Join-Path $_.FullName 'before-rollback'))
            } | Select-Object -First 1
        if (-not $candidate) { throw 'Nenhum backup pendente para restaurar.' }
        Restore-Backup $candidate.FullName
        Write-Output "Rollback aplicado a partir de $($candidate.FullName)"
        return
    }

    $incoming = (Get-Item -LiteralPath $Package).FullName
    $file = [IO.File]::Open($incoming, 'Open', 'Read', 'Read')
    try {
        if ((Get-FileHash -Algorithm SHA256 -InputStream $file).Hash -ine $Sha256) {
            throw 'SHA-256 do pacote incorreto.'
        }
        if ($Port2011) {
            $port = Join-Path $root 'ports\2011'
            foreach ($folder in $root, (Split-Path -Parent $port), $port) {
                if ((Get-Item -LiteralPath $folder).Attributes -band [IO.FileAttributes]::ReparsePoint) {
                    throw 'A atualizacao requer uma copia privada do port sem redirecionamentos.'
                }
            }
            $updater = Join-Path $port 'SvR2011 Updater.exe'
            $result = Start-Process -FilePath $updater -WorkingDirectory $port -Wait -PassThru -ArgumentList @(
                '--update-zip', ('"{0}"' -f $incoming), ('"{0}"' -f $port)
            )
            if ($result.ExitCode -ne 0) { throw "Updater nativo 2011 retornou $($result.ExitCode)." }
            return
        }

        Assert-NotRunning
        $file.Position = 0
        $zip = [IO.Compression.ZipArchive]::new($file, 'Read', $true)
        try {
            $inventory = @(Get-PackageInventory $zip)
            $temporary = Join-Path $root ('.update-' + [guid]::NewGuid().ToString('N'))
            New-Item -ItemType Directory -Path $temporary | Out-Null
            foreach ($item in $inventory) {
                $destination = Join-Path $temporary $item.Path.Replace('/', '\')
                [IO.Directory]::CreateDirectory((Split-Path -Parent $destination)) | Out-Null
                [IO.Compression.ZipFileExtensions]::ExtractToFile($item.Entry, $destination, $false)
                if ((Get-Item -LiteralPath $destination).Length -ne $item.Size -or (Get-Sha256 $destination) -ne $item.Sha256) {
                    throw "SHA-256 incorreto no pacote: $($item.Path)"
                }
            }
            # O manifesto tambem e instalado, para a instalacao continuar verificavel apos a atualizacao.
            $sumsEntry = @($zip.Entries | Where-Object FullName -ceq 'SHA256SUMS.csv')
            if ($sumsEntry.Count -eq 1) {
                $sumsPath = Join-Path $temporary 'SHA256SUMS.csv'
                [IO.Compression.ZipFileExtensions]::ExtractToFile($sumsEntry[0], $sumsPath, $false)
                $inventory += [pscustomobject]@{ Path = 'SHA256SUMS.csv'; Size = $sumsEntry[0].Length; Sha256 = (Get-Sha256 $sumsPath); Entry = $sumsEntry[0] }
            }
        } finally { $zip.Dispose() }
    } finally { $file.Dispose() }

    # Backup de tudo o que sera substituido, antes de qualquer troca.
    if (Test-Path -LiteralPath $backupRoot) { Assert-NoRedirection $backupRoot }
    $backup = Join-Path $backupRoot ((Get-Date).ToString('yyyyMMdd-HHmmss') + '-' + [guid]::NewGuid().ToString('N').Substring(0, 8))
    New-Item -ItemType Directory -Path (Join-Path $backup 'files') -Force | Out-Null
    # Configuracao e cache que o port ja tem ficam como estao.
    $updatedPorts = Get-UpdatedPorts
    $preserved = @($inventory | Where-Object { ((Test-SeedPath $_.Path) -or
        ($_.Path -match '^ports/(\d{4})/[^/]+\.(exe|dll)$' -and $updatedPorts.ContainsKey($Matches[1]))) -and
        (Test-Path -LiteralPath (Join-Path $root $_.Path.Replace('/', '\')) -PathType Leaf) })
    $inventory = @($inventory | Where-Object { $preserved -notcontains $_ })
    $records = foreach ($item in $inventory) {
        $target = Join-Path $root $item.Path.Replace('/', '\')
        $existed = Test-Path -LiteralPath $target -PathType Leaf
        if ((Test-Path -LiteralPath $target) -and -not $existed) { throw "Destino nao e um arquivo: $($item.Path)" }
        $old = ''
        if ($existed) {
            Assert-NoRedirection $target
            $copy = Join-Path $backup ('files\' + $item.Path.Replace('/', '\'))
            [IO.Directory]::CreateDirectory((Split-Path -Parent $copy)) | Out-Null
            [IO.File]::Copy($target, $copy)
            $old = Get-Sha256 $copy
        }
        [pscustomobject]@{ Path = $item.Path; Existed = $existed; OldSha256 = $old; NewSha256 = $item.Sha256 }
    }
    $records = @($records)
    $records | Export-Csv -LiteralPath (Join-Path $backup 'backup.csv') -NoTypeInformation -Encoding UTF8

    # Troca: um MoveFileEx por arquivo. Se algo falhar, restaura o que ja foi trocado.
    try {
        foreach ($item in $inventory) {
            $target = Join-Path $root $item.Path.Replace('/', '\')
            [IO.Directory]::CreateDirectory((Split-Path -Parent $target)) | Out-Null
            Move-CollectionFile (Join-Path $temporary $item.Path.Replace('/', '\')) $target
        }
        foreach ($item in $inventory) {
            if ((Get-Sha256 (Join-Path $root $item.Path.Replace('/', '\'))) -ne $item.Sha256) {
                throw "Verificacao pos-troca falhou: $($item.Path)"
            }
        }
    } catch {
        $failure = $_
        try { Restore-Backup $backup } catch { Write-Warning "Restauracao automatica falhou: $($_.Exception.Message)" }
        throw $failure
    }
    Write-Output "Atualizacao aplicada: $($inventory.Count) arquivos. Preservados: $($preserved.Count). Backup em $backup"
} finally {
    if ($temporary -and (Test-Path -LiteralPath $temporary -PathType Container) -and
        (Split-Path -Parent $temporary) -eq $root) {
        Remove-Item -LiteralPath $temporary -Recurse -Force
    }
    $lock.Dispose()
}
