"""Klatki rozwijania tytułu z Amigi (tools/cz_intro.sh → build/a1/<log>.bin) wobec klatek PC (port/pc/build/intro, US_SHOT_EVERY=1, 770-909).
cz_intro.py <log>: wypisuje klatki bez identycznego odpowiednika."""
import sys, subprocess, numpy as np
from PIL import Image
n = sys.argv[1]; subprocess.run([sys.executable, 'tools/cz_seq.py', f'build/a1/{n}.bin', f'build/a1/{n}.png'], stdout=subprocess.DEVNULL)
im = np.asarray(Image.open(f'build/a1/{n}.png').convert('RGB')).astype(np.int16)
pc = {f: np.asarray(Image.open(f'port/pc/build/intro/f{f:05d}.bmp').convert('RGB').resize((320, 224))).astype(np.int16) for f in range(770, 910)}
last = 770; bad = []; cnt = 0; seen = {}
for i in range(im.shape[0] // 236 * 6):
    y, x = i // 6 * 236 + 12, i % 6 * 320; a = im[y:y + 224, x:x + 320]
    k = a.tobytes()
    if k in seen: r = seen[k]
    else:
        r = (-1, 99999)
        for f in sorted(pc, key=lambda f: (f < last, abs(f - last))):
            d = int((np.abs(pc[f] - a).max(2) > 40).sum())
            if d < r[1]: r = (f, d)
            if d == 0: break
        seen[k] = r
    if r[1] == 0: last = r[0]
    cnt += 1
    if r[1]: bad.append((838 + i,) + r)
print(f'{n}: klatek {cnt}, bez odpowiednika {len(bad)}', bad[:12])
