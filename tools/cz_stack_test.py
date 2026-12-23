"""Próba stosów zadań poza RAM gry (US_CZSTK=1) na PC: każdy epizod, strona 0 i 6, z próbą i bez niej;
zrzuty co 50 klatek muszą być identyczne. Wymaga skryptów z tools/cz_levels.py (build/lev/*.scr). Użycie: python tools/cz_stack_test.py [klatki]"""
import os, sys, subprocess, re, filecmp
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); PC = os.path.join(ROOT, 'port', 'pc')
ROM = os.path.join(ROOT, 'private', 'rom', 'comixzone.md'); N = int(sys.argv[1]) if len(sys.argv) > 1 else 3400
def run(j):
    ep, pg, st = j; n = f'stk{ep}{pg}{st}'
    e = dict(os.environ, US_NTSC='1', US_SHOT_EVERY='50', US_REFSHOTS=f'build\\lev\\{n}', US_SCRIPT_FILE=f'build/lev/e{ep}p{pg}a.scr',
             US_POKE=' '.join(f'{f}:FFBFD0:{ep}:1 {f}:FFBFCF:{pg}:1' for f in (1190, 1260, 1400, 1500)))
    if st: e['US_CZSTK'] = '1'
    p = subprocess.run([os.path.join(PC, 'build', 'cz_pc.exe'), ROM, str(N)], cwd=PC, env=e, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=90)
    return p.returncode, p.stdout.decode('utf-8', 'replace')
J = [(e, p, s) for p in (0, 6) for e in range(6) for s in (0, 1)]
with ThreadPoolExecutor(12) as x: R = dict(zip(J, x.map(run, J)))
for p in (0, 6):
    for e in range(6):
        a, b = (os.path.join(PC, 'build', 'lev', f'stk{e}{p}{s}') for s in (0, 1))
        fs = sorted(os.listdir(a)); bad = [f for f in fs if not os.path.exists(os.path.join(b, f)) or not filecmp.cmp(os.path.join(a, f), os.path.join(b, f), False)]
        rc, t = R[(e, p, 1)]
        print(f'ep {e} str {p}: rc {R[(e,p,0)][0]}/{rc}, zrzutów {len(fs)}, różnych {len(bad)} {bad[:3]}', *re.findall(r'\[czstk\].*|\[gap\].*', t), sep='\n   ')
