[CmdletBinding()]
param(
    [string]$CollectionRoot,
    [ValidateRange(2008, 2011)][int[]]$Titles = @(2008, 2009, 2010, 2011),
    [ValidatePattern('^[A-Za-z0-9][A-Za-z0-9_-]*$')][string]$CaptureFolderName = 'test-captures',
    [ValidateRange(5, 180)][int]$ObserveSeconds = 20,
    [switch]$ExerciseKeyboard
)

$ErrorActionPreference = 'Stop'
if (-not $CollectionRoot) {
    $CollectionRoot = Join-Path (Split-Path -Parent $PSScriptRoot) 'out\Collection-local'
}
$CollectionRoot = (Resolve-Path -LiteralPath $CollectionRoot).Path
$config = Join-Path $CollectionRoot 'Collection.ini'
if (Test-Path -LiteralPath $config -PathType Leaf) {
    foreach ($entry in (Select-String -LiteralPath $config -Pattern '^\s*(?:PortFolder|Media)\s*=\s*(\S.*?)\s*$')) {
        $location = $entry.Matches[0].Groups[1].Value
        if ($entry.Line -match '^\s*Media\s*=' -and $location -match '^D:\\Ports\\WWE\\WWE SmackDown vs Raw (2009|2010)\\') {
            $original = & "$PSScriptRoot/Resolve-CollectionIso.ps1" -Title ([int]$Matches[1])
            if ($location -ieq $original.FullName) { continue }
        }
        if (-not [IO.Path]::IsPathRooted($location) -or
            -not [IO.Path]::GetFullPath($location).StartsWith($CollectionRoot.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase)) {
            throw 'O teste exige que as associacoes de port e midia apontem para a copia de trabalho.'
        }
    }
}
$launcher = Join-Path $CollectionRoot 'Collection.exe'
$captures = Join-Path $CollectionRoot $CaptureFolderName
New-Item -ItemType Directory -Path $captures -Force | Out-Null
Add-Type -AssemblyName System.Drawing
Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class CollectionTestWindow {
    [StructLayout(LayoutKind.Sequential)]
    public struct Rect { public int Left, Top, Right, Bottom; }
    [DllImport("user32.dll")]
    public static extern bool GetWindowRect(IntPtr window, out Rect rect);
    [DllImport("user32.dll")]
    public static extern bool PrintWindow(IntPtr window, IntPtr dc, uint flags);
    [DllImport("user32.dll")]
    public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")]
    public static extern bool SetForegroundWindow(IntPtr window);
    [DllImport("user32.dll")]
    public static extern void keybd_event(byte key, byte scan, uint flags, UIntPtr extra);
}
'@

function Save-Window([IntPtr]$Handle, [string]$Path) {
    $rect = New-Object CollectionTestWindow+Rect
    if (-not [CollectionTestWindow]::GetWindowRect($Handle, [ref]$rect)) { return }
    $width = $rect.Right - $rect.Left
    $height = $rect.Bottom - $rect.Top
    if ($width -lt 1 -or $height -lt 1) { return }
    $bitmap = [Drawing.Bitmap]::new($width, $height)
    $graphics = [Drawing.Graphics]::FromImage($bitmap)
    try {
        $dc = $graphics.GetHdc()
        try { $written = [CollectionTestWindow]::PrintWindow($Handle, $dc, 2) }
        finally { $graphics.ReleaseHdc($dc) }
        if ($written) { $bitmap.Save($Path, [Drawing.Imaging.ImageFormat]::Png) }
    } finally {
        $graphics.Dispose()
        $bitmap.Dispose()
    }
}

function Send-TestKey([IntPtr]$Handle, [byte]$Key) {
    if ([CollectionTestWindow]::GetForegroundWindow() -ne $Handle) {
        [void][CollectionTestWindow]::SetForegroundWindow($Handle)
    }
    if ([CollectionTestWindow]::GetForegroundWindow() -ne $Handle) { return $false }
    $flags = 0
    if ($Key -ge 37 -and $Key -le 40) { $flags = 1 }
    [CollectionTestWindow]::keybd_event($Key, 0, $flags, [UIntPtr]::Zero)
    Start-Sleep -Milliseconds 150
    [CollectionTestWindow]::keybd_event($Key, 0, ($flags -bor 2), [UIntPtr]::Zero)
    return $true
}

foreach ($year in $Titles) {
    $port = Join-Path $CollectionRoot "ports\$year"
    $check = Start-Process -FilePath $launcher -WorkingDirectory $CollectionRoot -ArgumentList '--check', $year -Wait -PassThru
    if ($check.ExitCode -ne 0) {
        [pscustomobject]@{ Title = $year; MediaCheck = $check.ExitCode; Result = 'media rejected' }
        continue
    }
    $names = @("svr$year")
    if ($year -lt 2011) { $names += "svr${year}_vulkan" }
    $findGame = {
        Get-Process -Name $names -ErrorAction SilentlyContinue |
            Where-Object { $_.Path -and (Split-Path -Parent $_.Path) -ieq $port }
    }
    if (& $findGame) { throw "SvR $year ja esta aberto na copia de trabalho." }
    $supervisor = Start-Process -FilePath $launcher -WorkingDirectory $CollectionRoot -ArgumentList '--launch', $year -PassThru
    $until = [DateTime]::UtcNow.AddSeconds($ObserveSeconds)
    $window = $false
    while ([DateTime]::UtcNow -lt $until -and -not $supervisor.HasExited) {
        foreach ($game in (& $findGame)) {
            if ($game.MainWindowHandle -ne 0) { $window = $true }
        }
        Start-Sleep -Milliseconds 250
    }
    $closeSent = $false
    $keySent = $false
    foreach ($game in (& $findGame)) {
        $handle = $game.MainWindowHandle
        if ($handle -ne 0) {
            Save-Window $handle (Join-Path $captures "$year.png")
            if ($ExerciseKeyboard) {
                $keySent = Send-TestKey $handle 13
                if ($keySent) {
                    Start-Sleep -Seconds 5
                    Save-Window $handle (Join-Path $captures "$year-after-start.png")
                    if (Send-TestKey $handle 112) {
                        Start-Sleep -Seconds 1
                        Save-Window $handle (Join-Path $captures "$year-settings.png")
                    }
                }
            }
        }
        if ($game.CloseMainWindow()) { $closeSent = $true }
    }
    $returned = $supervisor.WaitForExit(15000)
    $exitCode = $null
    if ($returned) { $exitCode = $supervisor.ExitCode }
    [pscustomobject]@{
        Title = $year
        MediaCheck = 0
        WindowObserved = $window
        StartKeySent = $keySent
        CloseSent = $closeSent
        SupervisorReturned = $returned
        ExitCode = $exitCode
    }
    if (-not $returned) { throw "SvR $year permaneceu aberto. Encerre a copia de trabalho antes de continuar." }
}
