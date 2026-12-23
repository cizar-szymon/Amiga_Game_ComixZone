"""Symulacja HBlanku (md/cz_raster.inc) = model linii: wszystkie epizody równolegle (skrypty z cz_levels.py). Użycie: cz_hint_test.py [klatki] [PC migawki]"""
import os, sys, subprocess, re
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); PC = os.path.join(ROOT, 'port', 'pc')
N = int(sys.argv[1]) if len(sys.argv) > 1 else 3400; H = sys.argv[2] if len(sys.argv) > 2 else '237C'
def run(j):
    ep, pg = j
    e = dict(os.environ, US_NTSC='1', US_HINTCHECK='1', US_HINTPC=H, US_HINTLAG='0', US_HINTTOL='1', US_SCRIPT_FILE=f'build/lev/e{ep}p{pg}a.scr',
             US_POKE=' '.join(f'{f}:FFBFD0:{ep}:1 {f}:FFBFCF:{pg}:1' for f in (1190, 1260, 1400, 1500)))
    t = subprocess.run([os.path.join(PC, 'build', 'cz_pc.exe'), os.path.join(ROOT, 'private', 'rom', 'comixzone.md'), str(N)], cwd=PC, env=e,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=90).stdout.decode('utf-8', 'replace')
    return j, t
with ThreadPoolExecutor(12) as x:
    for (ep, pg), t in x.map(run, [(e, p) for p in (0, 6) for e in range(6)]):
        r = re.findall(r'\[hk\].*', t); print(f'ep {ep} str {pg}:', *(r[-1:] + (r[:-1] if '-v' in sys.argv or ep == 0 and pg == 0 else r[-4:-1])), sep='\n   ')
