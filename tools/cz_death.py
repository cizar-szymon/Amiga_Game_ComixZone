"""Comix Zone: śmierć bohatera i przerywnik po niej na PC – symulacja HBlanku z Amigi porównana z prawdziwym przebiegiem.
Użycie: python tools/cz_death.py [klatki=4600]. Epizod 6 (woda), skrypt z Amigi przesunięty o 0-21 klatek, równolegle; zrzuty co 200 klatek."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); PC = os.path.join(R, 'port', 'pc'); N = int(sys.argv[1]) if len(sys.argv) > 1 else 4600
B = '600:start+ 606:start- 900:start+ 906:start- 1200:start+ 1206:start- 1500:start+ 1506:start- '
SRC = open(os.path.join(R, 'port', 'amiga', 'native', 'build', 'e5p0a.scr')).read().split()
def sc(k):
    """skrypt e5p0a (ten z Amigi) z ruchem przesuniętym o k * 3 klatki"""
    o = []
    for w in SRC:
        t, c = w.split(':'); t = int(t); o.append(f'{t + (k * 3 if t >= 1950 else 0)}:{c}')
    for t in range(3400 + k, N - 60, 60):          # dalej: ciosy i skoki w prawo / w lewo, aż do śmierci
        d = 'right' if (t // 300) % 2 else 'left'
        o += [f'{t}:{d}+', f'{t+6}:b+', f'{t+14}:b-', f'{t+26}:b+', f'{t+34}:b-', f'{t+40}:c+', f'{t+52}:c-', f'{t+56}:{d}-']
    return ' '.join(o)
def run(k):
    d = os.path.join(PC, 'build', 'death'); os.makedirs(d, exist_ok=True); sf = os.path.join(d, f'd{k}.scr'); open(sf, 'w').write(sc(k))
    e = dict(os.environ, US_NTSC='1', US_HINTCHECK='1', US_HINTPC='237C', US_HINTLAG='0', US_HINTTOL='1', US_SCRIPT_FILE=sf, US_SHOT_EVERY='250', US_REFSHOTS=f'build\\death\\d{k}',
             US_POKE=' '.join(f'{f}:FFBFD0:5:1 {f}:FFBFCF:0:1' for f in (1190, 1260, 1400, 1500)) + ' 2050:FFBF04:20:2 2050:FFBF18:20:2')   # życie $FFBF04 / $FFBF18 ($4FF = pełne) prawie na zero
    o = subprocess.run([os.path.join(PC, 'build', 'cz_pc.exe'), os.path.join(R, 'private', 'rom', 'comixzone.md'), str(N)], cwd=PC, env=e, capture_output=True, timeout=200).stdout.decode('utf-8', 'replace')
    open(os.path.join(d, f'd{k}.log'), 'w', encoding='utf-8').write(o)
    r = re.findall(r'\[hk\] klatek.*', o); return f'== d{k} ' + (r[-1][:300] if r else o[-300:]) + ''.join('\n   ' + x[:200] for x in re.findall(r'\[cz\?\].*', o)[:3])
with ThreadPoolExecutor(8) as ex:
    for l in ex.map(run, range(4)): print(l, flush=True)
from PIL import Image
fr = list(range(2250, N, 250)); im = Image.new('RGB', (len(fr) * 160, 4 * 112))
for k in range(4):
    for c, f in enumerate(fr):
        p = os.path.join(PC, 'build', 'death', f'd{k}', f'f{f:05d}.bmp')
        if os.path.exists(p): im.paste(Image.open(p).resize((159, 111)), (c * 160, k * 112))
im.save(os.path.join(PC, 'build', 'death', 'sheet.png'))
