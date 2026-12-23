"""Comix Zone na PC: oba zakończenia ($BFD7 = 3 i 4 w walce z Mortusem, 5/10): zrzuty, renderer = wzorzec, symulacja HBlanku. cz_endings.py [klatki=5600]"""
import os, sys, subprocess, re
from concurrent.futures import ThreadPoolExecutor
from PIL import Image, ImageDraw
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); PC = os.path.join(R, 'port', 'pc'); N = int(sys.argv[1]) if len(sys.argv) > 1 else 5600
D = os.path.join(PC, 'build', 'end'); os.makedirs(D, exist_ok=True)
open(os.path.join(D, 's.scr'), 'w').write('600:start+ 606:start- 900:start+ 906:start- 1200:start+ 1206:start- 1500:start+ 1506:start-')
def run(j):
    k, m = j
    e = dict(os.environ, US_NTSC='1', US_SCRIPT_FILE=os.path.join(D, 's.scr'), US_POKE=' '.join(f'{f}:FFBFD0:5:1 {f}:FFBFCF:A:1' for f in (1190, 1260, 1400, 1500)) + f' 2000:FFBFD7:{k}:1')
    if m == 'o': e.update(US_SHOT_EVERY='100', US_REFSHOTS=f'build\\end\\z{k}')
    if m == 'l': e.update(US_CHECK_LINES='1', US_HIBIT='1')
    if m == 'h': e.update(US_HINTCHECK='1', US_HINTPC='237C', US_HINTLAG='0', US_HINTTOL='1')
    t = subprocess.run([os.path.join(PC, 'build', 'cz_pc.exe'), os.path.join(R, 'private', 'rom', 'comixzone.md'), str(N)], cwd=PC, env=e, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=100).stdout.decode('utf-8', 'replace')
    r = {'l': r'\[checklines\] klatek.*', 'h': r'\[hk\] klatek.*', 'o': r'\[slowpath\] klatek.*'}[m]; f = re.findall(r, t); return f'zakonczenie {k} {m}: ' + (f[-1][:230] if f else t[-200:])
with ThreadPoolExecutor(6) as x:
    for l in x.map(run, [(k, m) for k in (3, 4) for m in 'olh']): print(l)
fr = list(range(2000, N, 100)); C = 18; rows = (len(fr) + C - 1) // C
im = Image.new('RGB', (C * 106, 2 * rows * 86)); d = ImageDraw.Draw(im)
for q, k in enumerate((3, 4)):
    for i, f in enumerate(fr):
        p = os.path.join(D, f'z{k}', f'f{f:05d}.bmp'); xy = (i % C * 106, (q * rows + i // C) * 86)
        if os.path.exists(p): im.paste(Image.open(p).convert('RGB').resize((105, 74)), (xy[0], xy[1] + 11))
        d.text(xy, f'{k}: {f}', fill='yellow')
im.save(os.path.join(D, 'sheet.png'))
