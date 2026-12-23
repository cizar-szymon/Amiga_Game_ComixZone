"""Comix Zone: porównanie szybkiego renderera z wzorcem na PC, epizody 1-6 równolegle, ze starą i nową drogą R11.
Użycie: python tools/cz_water.py [klatki=3300] [strona=0] (skrypty wejścia: port/amiga/native/build/eNp0a.scr)"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); PC = os.path.join(R, 'port', 'pc')
N = sys.argv[1] if len(sys.argv) > 1 else '3300'; PG = sys.argv[2] if len(sys.argv) > 2 else '0'
def run(j):
    ep, old = j
    e = dict(os.environ, US_NTSC='1', US_CHECK_LINES='1', US_HIBIT='1', US_SCRIPT_FILE=os.path.join(R, 'port', 'amiga', 'native', 'build', f'e{ep}p0a.scr'),
             US_POKE=' '.join(f'{f}:FFBFD0:{ep}:1 {f}:FFBFCF:{PG}:1' for f in (1190, 1260, 1400, 1500)))
    if old: e['US_NOR11UNI'] = '1'
    o = subprocess.run([os.path.join(PC, 'build', 'cz_pc.exe'), os.path.join(R, 'private', 'rom', 'comixzone.md'), N], cwd=PC, env=e, capture_output=True, timeout=200).stdout.decode('utf-8', 'replace')
    return f"== epizod {ep+1} {'STARA' if old else 'nowa '} " + ' | '.join(x.strip()[:320] for x in re.findall(r'\[checklines\] klatek.*|\[split\].*|\[colsf\].*|\[sd\].*', o))
with ThreadPoolExecutor(8) as ex:
    for l in ex.map(run, [(5, 1)] + [(ep, 0) for ep in range(6)]): print(l, flush=True)
