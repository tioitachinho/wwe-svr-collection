# Gera src/gen/wwe_logo.h (0.1.2): o simbolo da WWE no canto da biblioteca.
# Origem: Wikimedia Commons, "File:WWE official logo.svg" (logo da WWE de 2014 em diante), marcado ali como
# {{PD-textlogo}} (dominio publico por ser so formas geometricas simples) e {{Trademarked}}: e marca registrada da WWE.
# O SVG traz um PNG 2175x2048 embutido (fundo preto). Este script tira esse PNG, reduz 16x (media de cada bloco) e troca o
# preto por transparencia (alfa = canal mais forte, cor desmultiplicada), e grava um PNG pequeno como array C.
# Uso: python -I tools/make_wwe_logo.py <wwe-official-logo.svg> src/gen/wwe_logo.h
import base64, re, struct, sys, zlib

def png_decode(data):
    assert data[:8] == b'\x89PNG\r\n\x1a\n'
    pos, idat, w = 8, b'', 0
    while pos < len(data):
        n, kind = struct.unpack('>I4s', data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + n]
        pos += 12 + n
        if kind == b'IHDR':
            w, h, depth, ctype, _, _, inter = struct.unpack('>IIBBBBB', body)
            assert depth == 8 and inter == 0 and ctype in (2, 6), (depth, ctype, inter)
            bpp = 3 if ctype == 2 else 4
        elif kind == b'IDAT':
            idat += body
    raw = zlib.decompress(idat)
    stride = w * bpp
    rows, prev, i = [], bytearray(stride), 0
    for _ in range(h):
        f = raw[i]; line = bytearray(raw[i + 1:i + 1 + stride]); i += 1 + stride
        if f == 1:
            for x in range(bpp, stride): line[x] = (line[x] + line[x - bpp]) & 255
        elif f == 2:
            for x in range(stride): line[x] = (line[x] + prev[x]) & 255
        elif f == 3:
            for x in range(stride): line[x] = (line[x] + ((line[x - bpp] if x >= bpp else 0) + prev[x]) // 2) & 255
        elif f == 4:
            for x in range(stride):
                a = line[x - bpp] if x >= bpp else 0; b = prev[x]; c = prev[x - bpp] if x >= bpp else 0
                p = a + b - c; pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[x] = (line[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(line); prev = line
    return w, h, bpp, rows

def png_encode(w, h, rgba):
    raw = b''.join(b'\x00' + bytes(rgba[y * w * 4:(y + 1) * w * 4]) for y in range(h))
    def chunk(k, b): return struct.pack('>I', len(b)) + k + b + struct.pack('>I', zlib.crc32(k + b) & 0xffffffff)
    return (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) +
            chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))

svg = open(sys.argv[1], encoding='utf-8').read()
png = base64.b64decode(re.search(r'data:image/png;base64,([A-Za-z0-9+/=\s]+)', svg).group(1))
w, h, bpp, rows = png_decode(png)
K = 16
ow, oh = w // K, h // K
out = bytearray(ow * oh * 4)
for oy in range(oh):
    acc = [0] * (ow * 3)
    for yy in range(oy * K, oy * K + K):
        r = rows[yy]
        for ox in range(ow):
            base = ox * K * bpp
            s0 = s1 = s2 = 0
            for xx in range(K):
                p = base + xx * bpp
                s0 += r[p]; s1 += r[p + 1]; s2 += r[p + 2]
            acc[ox * 3] += s0; acc[ox * 3 + 1] += s1; acc[ox * 3 + 2] += s2
    for ox in range(ow):
        c = [v / (K * K) for v in acc[ox * 3:ox * 3 + 3]]
        a = max(c)
        # (a moldura de 1 px do PNG original fica de fora)
        if ox == 0 or oy == 0 or ox == ow - 1 or oy == oh - 1: a = 0
        o = (oy * ow + ox) * 4
        if a > 0:
            out[o:o + 3] = bytes(min(255, round(v * 255 / a)) for v in c)
        out[o + 3] = round(a)
data = png_encode(ow, oh, out)
lines = ['// gerado por tools/make_wwe_logo.py - simbolo da WWE (Wikimedia Commons "File:WWE official logo.svg",',
         '// {{PD-textlogo}}; marca registrada da WWE, usada so para identificar os jogos; LEGAL.md)',
         '#pragma once', f'static const int wwe_logo_w = {ow}, wwe_logo_h = {oh};',
         f'static const unsigned char wwe_logo_png[{len(data)}] = {{']
for i in range(0, len(data), 24):
    lines.append(','.join(str(b) for b in data[i:i + 24]) + ',')
lines.append('};')
open(sys.argv[2], 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
print(ow, oh, len(data))
