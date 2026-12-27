# Gera collection.ico (0.1.2): o simbolo da WWE do canto da biblioteca como icone do WWECollection.exe (arquivo, janela e
# barra de tarefas). Mesma origem do make_wwe_logo.py: Wikimedia Commons, "File:WWE official logo.svg" ({{PD-textlogo}};
# marca registrada da WWE - LEGAL.md). O fundo preto do original fica, com cantos arredondados: o W branco sumiria no
# fundo claro do Explorador de Arquivos.
# Uso: powershell -File tools\make_wwe_icon.ps1 -Svg <wwe-official-logo.svg> -Out collection.ico
param([Parameter(Mandatory)][string]$Svg, [Parameter(Mandatory)][string]$Out)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$b64 = [regex]::Match([IO.File]::ReadAllText($Svg), 'data:image/png;base64,([A-Za-z0-9+/=\s]+)').Groups[1].Value
$src = New-Object Drawing.Bitmap (New-Object IO.MemoryStream (, [Convert]::FromBase64String($b64)))
$sizes = 16, 20, 24, 32, 40, 48, 64, 96, 128, 256
$images = foreach ($n in $sizes) {
    $bmp = New-Object Drawing.Bitmap $n, $n, ([Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $g = [Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = 'AntiAlias'; $g.InterpolationMode = 'HighQualityBicubic'; $g.PixelOffsetMode = 'HighQuality'
    $d = [single]($n * 0.28)
    $path = New-Object Drawing.Drawing2D.GraphicsPath
    $path.AddArc(0, 0, $d, $d, 180, 90); $path.AddArc($n - $d, 0, $d, $d, 270, 90)
    $path.AddArc($n - $d, $n - $d, $d, $d, 0, 90); $path.AddArc(0, $n - $d, $d, $d, 90, 90); $path.CloseFigure()
    $g.FillPath([Drawing.Brushes]::Black, $path)
    # o simbolo (sem a moldura de 1 px do original), centrado, com 92% da largura
    $w = $n * 0.92; $h = $w * 1840 / 2000
    $g.DrawImage($src, (New-Object Drawing.RectangleF (($n - $w) / 2), (($n - $h) / 2), $w, $h),
        (New-Object Drawing.RectangleF 74, 138, 2000, 1840), 'Pixel')
    $g.Dispose()
    $m = New-Object IO.MemoryStream
    if ($n -eq 256) { $bmp.Save($m, [Drawing.Imaging.ImageFormat]::Png) }
    else {   # DIB de 32 bits, de baixo para cima, com a mascara AND vazia
        $bw = New-Object IO.BinaryWriter $m
        $bw.Write([int]40); $bw.Write([int]$n); $bw.Write([int]($n * 2)); $bw.Write([int16]1); $bw.Write([int16]32)
        1..6 | ForEach-Object { $bw.Write([int]0) }
        for ($y = $n - 1; $y -ge 0; $y--) { for ($x = 0; $x -lt $n; $x++) { $bw.Write([int]$bmp.GetPixel($x, $y).ToArgb()) } }
        $bw.Write((New-Object byte[] ([int]([math]::Ceiling($n / 32) * 4 * $n))))
    }
    , $m.ToArray()
}
$file = New-Object IO.MemoryStream; $o = New-Object IO.BinaryWriter $file
$o.Write([int16]0); $o.Write([int16]1); $o.Write([int16]$sizes.Count)
$at = 6 + 16 * $sizes.Count
for ($i = 0; $i -lt $sizes.Count; $i++) {
    $dim = [byte]($sizes[$i] % 256)
    $o.Write($dim); $o.Write($dim); $o.Write([int16]0); $o.Write([int16]1); $o.Write([int16]32)
    $o.Write([int]$images[$i].Length); $o.Write([int]$at); $at += $images[$i].Length
}
foreach ($i in $images) { $o.Write([byte[]]$i) }
[IO.File]::WriteAllBytes($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Out), $file.ToArray())
