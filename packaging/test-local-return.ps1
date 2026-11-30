[CmdletBinding()]
param(
    [string]$CollectionRoot,
    [ValidateRange(2008, 2011)][int[]]$Titles = @(2009, 2010, 2011)
)

$ErrorActionPreference = 'Stop'
if (-not $CollectionRoot) {
    $CollectionRoot = Join-Path (Split-Path -Parent $PSScriptRoot) 'out\Collection-local'
}
$root = (Resolve-Path -LiteralPath $CollectionRoot).Path
$safeRoot = (Resolve-Path -LiteralPath (Join-Path (Split-Path -Parent $PSScriptRoot) 'out\Collection-local')).Path
if ($root -ine $safeRoot) { throw 'Run this test only in the private working copy.' }
$launcherPath = Join-Path $root 'Collection.exe'
$portRoot = Join-Path $root 'ports'
$iniPath = Join-Path $root 'Collection.ini'
if ((Test-Path -LiteralPath $iniPath) -and
    (Select-String -LiteralPath $iniPath -Pattern '^\s*PortFolder\s*=\s*\S' -Quiet)) {
    throw 'Remove external port associations from the test copy before running this script.'
}
if (Test-Path -LiteralPath $iniPath) {
    $rootPrefix = $root.TrimEnd('\') + '\'
    foreach ($line in (Get-Content -LiteralPath $iniPath)) {
        if ($line -match '^\s*Media\s*=\s*(.+?)\s*$') {
            $media = (Resolve-Path -LiteralPath $Matches[1]).ProviderPath
            if (-not $media.StartsWith($rootPrefix, [StringComparison]::OrdinalIgnoreCase)) {
                throw 'Remove external media associations from the test copy before running this script.'
            }
        }
    }
}

Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class CollectionReturnTest {
    private delegate bool WindowEnumerator(IntPtr window, IntPtr context);
    [DllImport("user32.dll")] private static extern bool EnumWindows(WindowEnumerator callback, IntPtr context);
    [DllImport("user32.dll")] private static extern uint GetWindowThreadProcessId(IntPtr window, out uint processId);
    [DllImport("user32.dll")] public static extern IntPtr GetDlgItem(IntPtr h, int id);
    [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
    [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr h);
    [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
    [DllImport("user32.dll")] public static extern bool IsWindowEnabled(IntPtr h);
    public static IntPtr FindVisibleWindow(uint processId) {
        IntPtr match = IntPtr.Zero;
        EnumWindows((candidate, context) => {
            uint owner;
            GetWindowThreadProcessId(candidate, out owner);
            if (owner != processId || !IsWindowVisible(candidate)) return true;
            match = candidate;
            return false;
        }, IntPtr.Zero);
        return match;
    }
}
'@

function Wait-Until([scriptblock]$Probe, [int]$Seconds) {
    $deadline = [DateTime]::UtcNow.AddSeconds($Seconds)
    do {
        $value = & $Probe
        if ($value) { return $value }
        Start-Sleep -Milliseconds 150
    } while ([DateTime]::UtcNow -lt $deadline)
}

function Select-CollectionButton([IntPtr]$Window, [int]$Id) {
    $button = [CollectionReturnTest]::GetDlgItem($Window, $Id)
    if ($button -eq [IntPtr]::Zero) { throw "Missing launcher button $Id." }
    if (-not [CollectionReturnTest]::PostMessage($Window, 0x111, [IntPtr]$Id, $button)) {
        throw "Could not invoke launcher button $Id."
    }
}

foreach ($title in $Titles) {
    $port = Join-Path $portRoot "$title"
    $logRoot = Join-Path (Join-Path $root 'logs') "$title"
    $gameName = "svr$title"
    $candidates = @($gameName, "${gameName}_vulkan")
    $gameQuery = {
        Get-Process -Name $candidates -ErrorAction SilentlyContinue |
            Where-Object { $_.Path -and (Split-Path -Parent $_.Path) -ieq $port }
    }
    if (& $gameQuery) { throw "SvR $title is already running in the private copy." }
    $started = Get-Date
    $launcher = Start-Process -FilePath $launcherPath -WorkingDirectory $root -PassThru
    try {
        $window = Wait-Until {
            $launcher.Refresh()
            $candidate = $launcher.MainWindowHandle
            if ($candidate -ne [IntPtr]::Zero -and
                [CollectionReturnTest]::GetDlgItem($candidate, 107) -ne [IntPtr]::Zero) {
                $candidate
            }
        } 10
        if (-not $window) { throw 'Launcher window did not open.' }
        Select-CollectionButton $window (150 + $title - 2008)
        $play = [CollectionReturnTest]::GetDlgItem($window, 107)
        if (-not (Wait-Until { [CollectionReturnTest]::IsWindowEnabled($play) } 5)) {
            throw "Play is disabled for SvR $title."
        }
        Select-CollectionButton $window 107
        $game = Wait-Until { & $gameQuery | Where-Object MainWindowHandle | Select-Object -First 1 } 25
        if (-not $game) { throw "SvR $title did not open a local game window." }
        $minimized = [CollectionReturnTest]::IsIconic($window)
        Start-Sleep -Seconds 3
        $closeSent = Wait-Until {
            $game.Refresh()
            if ($game.HasExited) { return }
            $gameWindow = [CollectionReturnTest]::FindVisibleWindow($game.Id)
            if ($gameWindow -ne [IntPtr]::Zero) {
                [CollectionReturnTest]::PostMessage($gameWindow, 0x10, [IntPtr]::Zero, [IntPtr]::Zero)
            }
        } 8
        $returned = Wait-Until {
            [CollectionReturnTest]::IsWindowVisible($window) -and
            -not [CollectionReturnTest]::IsIconic($window) -and
            [CollectionReturnTest]::IsWindowEnabled($play)
        } 20
        $result = Get-ChildItem -LiteralPath $logRoot -Recurse -Filter result.txt -File |
            Where-Object LastWriteTime -ge $started |
            Sort-Object LastWriteTime -Descending |
            Select-Object -First 1
        $exit = if ($result) { Get-Content -Raw -LiteralPath $result.FullName }
        [pscustomobject]@{
            Title = $title
            LauncherMinimized = $minimized
            CloseSent = $closeSent
            LauncherRestored = [bool]$returned
            SessionResult = "$exit".Trim()
        }
        if (-not $returned) { throw "SvR $title left the launcher minimized. Close the local game before retrying." }
    } finally {
        foreach ($active in (& $gameQuery)) {
            $gameWindow = [CollectionReturnTest]::FindVisibleWindow($active.Id)
            if ($gameWindow -ne [IntPtr]::Zero) {
                [void][CollectionReturnTest]::PostMessage($gameWindow, 0x10, [IntPtr]::Zero, [IntPtr]::Zero)
            }
        }
        $launcher.Refresh()
        if (-not $launcher.HasExited) { [void]$launcher.CloseMainWindow() }
    }
}
