"""Comix Zone: wszystkie epizody i strony na PC równolegle (zapis $FFBFD0 = epizod 0-5, $FFBFCF = strona przed startem gry).
Użycie: python tools/cz_levels.py [klatki=3400] [strony=0,6] – wynik: port/pc/build/lev/*, zestawienie na ekran."""
import os, sys, subprocess, re
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PC = os.path.join(ROOT, 'port', 'pc'); ROM = os.path.join(ROOT, 'private', 'rom', 'comixzone.md')
N = int(sys.argv[1]) if len(sys.argv) > 1 else 3400
PAGES = [int(x) for x in sys.argv[2].split(',')] if len(sys.argv) > 2 else [0, 6]
os.makedirs(os.path.join(PC, 'build', 'lev'), exist_ok=True)
def script():
    s = '600:start+ 606:start- 900:start+ 906:start- 1200:start+ 1206:start- 1500:start+ 1506:start- 1950:right+'
    t = 2000
    while t < N - 60:
        s += f' {t}:b+ {t+8}:b- {t+20}:b+ {t+28}:b- {t+40}:c+ {t+58}:c-'
        if (t // 60) % 7 == 5: s += f' {t+50}:right- {t+50}:down+ {t+58}:down- {t+59}:right+'
        t += 60
    return s
def run(ep, pg, mode):
    n = f'e{ep}p{pg}{mode}'
    e = dict(os.environ, US_NTSC='1', US_POKE=' '.join(f'{f}:FFBFD0:{ep}:1 {f}:FFBFCF:{pg}:1' for f in (1190, 1260, 1400, 1500)))
    sf = os.path.join(PC, 'build', 'lev', n + '.scr'); open(sf, 'w').write(script()); e['US_SCRIPT_FILE'] = sf
    if mode == 'a': e.update(US_CZRAST='1', US_VDPSTATS='1', US_PCCOV=f'build/lev/{n}.cov', US_SHOT_EVERY='200', US_REFSHOTS=f'build\\lev\\{n}')
    if mode == 'b': e.update(US_STKWORD='1', US_CHECK_LINES='1', US_HIBIT='1')
    if mode == 'c': e.update(US_HIADDR='1', US_CPU020='1', US_SNDLOG='2')
    with open(os.path.join(PC, 'build', 'lev', n + '.log'), 'w') as f:
        try: rc = subprocess.run([os.path.join(PC, 'build', 'cz_pc.exe'), ROM, str(N)], cwd=PC, env=e, stdout=f, stderr=subprocess.STDOUT, timeout=100).returncode
        except subprocess.TimeoutExpired: rc = 'LIMIT'
    return n, rc
jobs = [(ep, pg, m) for pg in PAGES for ep in range(6) for m in 'abc']
with ThreadPoolExecutor(12) as ex: res = list(ex.map(lambda j: run(*j), jobs))
for n, rc in res:
    t = open(os.path.join(PC, 'build', 'lev', n + '.log'), encoding='utf-8', errors='replace').read()
    pat = {'a': r'\[czrast\].*|\[slowpath\] klatek.*|\[gap\].*|\[ramexec\] PC.*|VS co 2 kol.*|\[hv\].*|\[pccov\].*',
           'b': r'\[stkword\].*|\[checklines\] klatek.*|\[lines\] szybko.*', 'c': r'\[hiaddr\].*'}[n[-1]]
    print(f'== {n} rc={rc}'); [print('  ', x[:230]) for x in re.findall(pat, t)[:22]]
from PIL import Image, ImageDraw
fr = [f for f in range(1800, N, 200)][:9]
im = Image.new('RGB', (len(fr) * 200, 6 * len(PAGES) * 152)); d = ImageDraw.Draw(im)
for r, (ep, pg) in enumerate((e, p) for p in PAGES for e in range(6)):
    for c, f in enumerate(fr):
        p = os.path.join(PC, 'build', 'lev', f'e{ep}p{pg}a', f'f{f:05d}.bmp')
        if os.path.exists(p): im.paste(Image.open(p).resize((199, 139)), (c * 200, r * 152 + 12))
        d.text((c * 200, r * 152), f'ep {ep} str {pg} f{f}', fill='yellow')
im.save(os.path.join(PC, 'build', 'lev', 'sheet.png'))
