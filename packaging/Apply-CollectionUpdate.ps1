[CmdletBinding(DefaultParameterSetName = 'Update')]
param(
    [Parameter(Mandatory)][int]$WaitPid,
    [Parameter(Mandatory, ParameterSetName = 'Update')][string]$Package,
    [Parameter(Mandatory, ParameterSetName = 'Rollback')][switch]$Rollback,
    [switch]$Quiet   # (testes: sem a caixa de mensagem e sem abrir a colecao; o codigo de saida e o do Update-Collection)
)
# WWE SmackDown vs. Raw Collection - a atualizacao da colecao pela interface (aba Sobre). A interface fecha; este script
# espera ela sair, roda o Update-Collection.ps1 (que confere o ZIP pelo SHA256SUMS.csv de dentro dele, guarda copia do
# que troca e preserva saves, perfis, configuracoes, capas e musicas), mostra o resultado e abre a colecao de novo.
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $MyInvocation.MyCommand.Definition
Add-Type -AssemblyName System.Windows.Forms
try { Wait-Process -Id $WaitPid -Timeout 60 -ErrorAction SilentlyContinue } catch { }
$log = Join-Path $root 'update-backups\ultima-atualizacao.log'
$null = New-Item -ItemType Directory -Path (Split-Path $log) -Force
$script = Join-Path $root 'Update-Collection.ps1'
if ($Rollback) {
    $output = & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $script -Rollback 2>&1
} else {
    # (o SHA-256 do proprio arquivo: protege contra um arquivo trocado durante a atualizacao; o conteudo e conferido
    # arquivo por arquivo pelo SHA256SUMS.csv do pacote)
    $sha = (Get-FileHash -LiteralPath $Package -Algorithm SHA256).Hash
    $output = & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $script -Package $Package -Sha256 $sha 2>&1
}
$code = $LASTEXITCODE
[IO.File]::WriteAllText($log, ($output | Out-String))
if ($Quiet) { exit $code }
$what = if ($Rollback) { 'A última atualização da coleção foi desfeita.' } else { 'A coleção foi atualizada.' }
if ($code -eq 0) {
    [Windows.Forms.MessageBox]::Show($what, 'WWE SmackDown vs. Raw Collection', 'OK', 'Information') | Out-Null
} else {
    [Windows.Forms.MessageBox]::Show("Nada foi alterado de forma permanente: a coleção voltou ao estado anterior.`n`nDetalhes em update-backups\ultima-atualizacao.log",
        'WWE SmackDown vs. Raw Collection', 'OK', 'Warning') | Out-Null
}
Start-Process -FilePath (Join-Path $root 'WWECollection.exe') -WorkingDirectory $root
