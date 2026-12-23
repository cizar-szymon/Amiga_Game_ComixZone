"""Klatki z Amigi (SHOTSEQ=N → RAM:czseq.bin) jako arkusz PNG: python tools/cz_seq.py czseq.bin out.png [co_ile] [kolumn]"""
import sys, struct
from PIL import Image, ImageDraw
b = open(sys.argv[1], 'rb').read(); step = int(sys.argv[3]) if len(sys.argv) > 3 else 1; cols = int(sys.argv[4]) if len(sys.argv) > 4 else 6
PAL, X = 193, 117; R = 320 * 224 + 4 + PAL * 4 + 4 + X * 4
n = len(b) // R; pick = range(0, n, step); rows = (len(pick) + cols - 1) // cols
sh = Image.new('RGB', (cols * 320, rows * 236)); dr = ImageDraw.Draw(sh)
for k, i in enumerate(pick):
    r = b[i * R:(i + 1) * R]; tick = struct.unpack('>I', r[:4])[0]
    pal = struct.unpack('>193I', r[4:4 + PAL * 4]); o = 4 + PAL * 4
    xn = struct.unpack('>I', r[o:o + 4])[0]; x = struct.unpack('>117I', r[o + 4:o + 4 + X * 4]); idx = r[o + 4 + X * 4:]
    t = [0] * 256
    if pal[192]:
        for p in range(192): t[p] = pal[p]
        if pal[192] == 2:
            for p in range(64): t[128 + p] = pal[p]
            for q in range(3): t[16 * (q + 1)] = t[128 + 16 * (q + 1)] = pal[17 + q]
        else:
            for q in range(3): t[192 + q] = pal[17 + q]
        t[196] = 0xFFFFFF
    else:
        for p in range(64): t[p] = t[128 + p] = pal[p]
        for q in range(3): t[64 + q] = t[192 + q] = pal[17 + q]
        t[68] = t[196] = 0xFFFFFF
        for q in range(xn): t[69 + q if q < 59 else 197 + q - 59] = x[q]
    im = Image.frombytes('P', (320, 224), idx); im.putpalette([v for c in t for v in ((c >> 16) & 255, (c >> 8) & 255, c & 255)])
    px, py = (k % cols) * 320, (k // cols) * 236
    sh.paste(im.convert('RGB'), (px, py + 12)); dr.text((px + 2, py), f't={tick} x={xn} sh={pal[192]}', fill='yellow')
sh.save(sys.argv[2]); print(n, 'klatek ->', sys.argv[2])
