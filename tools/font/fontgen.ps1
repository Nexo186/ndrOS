param(
    [string]$FontPath = 'C:\msys64\ucrt64\share\fonts\adobe-source-code-pro\SourceCodePro-Regular.otf',
    [int]$FontSize = 12,
    [int]$CellWidth = 8,
    [int]$CellHeight = 16,
    [string]$OutFile = '',
    [string]$PreviewChars = ''
)

Add-Type -AssemblyName System.Drawing

$pfc = New-Object System.Drawing.Text.PrivateFontCollection
$pfc.AddFontFile($FontPath)
$family = $pfc.Families[0]
$font = New-Object System.Drawing.Font($family, $FontSize, [System.Drawing.FontStyle]::Regular, [System.Drawing.GraphicsUnit]::Pixel)
$bmp = New-Object System.Drawing.Bitmap $CellWidth, $CellHeight
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::SingleBitPerPixelGridFit
$g.Clear([System.Drawing.Color]::Black)

$format = New-Object System.Drawing.StringFormat
$format.Alignment = [System.Drawing.StringAlignment]::Center
$format.LineAlignment = [System.Drawing.StringAlignment]::Center

$glyphs = @()
for ($code = 32; $code -le 126; $code++) {
    $ch = [string][char]$code
    $g.Clear([System.Drawing.Color]::Black)
    $g.DrawString($ch, $font, [System.Drawing.Brushes]::White, (New-Object System.Drawing.RectangleF 0, 0, $CellWidth, $CellHeight), $format)

    $rows = New-Object 'byte[]' $CellHeight
    for ($y = 0; $y -lt $CellHeight; $y++) {
        $bits = 0
        for ($x = 0; $x -lt $CellWidth; $x++) {
            $p = $bmp.GetPixel($x, $y)
            if ($p.R -gt 96) { $bits = $bits -bor (1 -shl (7 - $x)) }
        }
        $rows[$y] = [byte]$bits
    }
    $glyphs += ,$rows

    if ($PreviewChars.Contains([char]$code)) {
        "--- '$ch' ---"
        foreach ($r in $rows) {
            $line = ''
            for ($b = 7; $b -ge 0; $b--) { $line += if (($r -shr $b) -band 1) { '#' } else { '.' } }
            $line
        }
    }
}

if ($OutFile -ne '') {
    $lines = @()
    $lines += '/* 8x16 console font for ASCII 32-126.'
    $lines += ' * Generated from Adobe Source Code Pro Regular (SIL Open Font License 1.1).'
    $lines += ' * See tools/fontgen.ps1 and the OFL notice in the repository.'
    $lines += ' */'
    $lines += ''
    $lines += '#include <stdint.h>'
    $lines += ''
    $lines += 'const uint8_t font8x16[95][16] = {'
    $index = 0
    foreach ($rows in $glyphs) {
        $hex = ($rows | ForEach-Object { '0x{0:X2}' -f $_ }) -join ', '
        $lines += ('    {{ {0} }}, /* {1} */' -f $hex, ([char](32 + $index)))
        $index++
    }
    $lines += '};'
    $lines += ''
    Set-Content -Path $OutFile -Value ($lines -join "`n") -Encoding ascii
    "wrote $OutFile"
}
