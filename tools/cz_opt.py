"""Comix Zone na PC: szybkie drogi z 0.04 (komórki planu A z pamięci, składanie po 4 piksele, podmiana piór linii) wobec wzorca.
Użycie: cz_opt.py [klatki=2300] [miejsca "2/1,4/9,..."]. Każde miejsce trzy razy: zwykle, US_LLTEST=1 (sztuczne tablice piór), US_LLTEST=2 (pamięć przemalowanych planów)."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); PC = os.path.join(R, 'port', 'pc'); D = os.path.join(PC, 'build', 'pan')
N = int(sys.argv[1]) if len(sys.argv) > 1 else 2300; J = [tuple(map(int, x.split('/'))) for x in (sys.argv[2] if len(sys.argv) > 2 else '2/1,4/9,5/0,3/9,2/4,0/4').split(',')]
def run(j):
    (ep, pg), ll = j
    pk = [f'{f}:FFBFD0:{ep}:1 {f}:FFBFCF:{pg}:1' for f in (1190, 1260, 1400, 1500)] + [f'{f}:FFBF04:4FF:2 {f}:FFBF18:4FF:2' for f in range(1950, N, 30)]
    e = dict(os.environ, US_NTSC='1', US_CHECK_LINES='1', US_HIBIT='1', US_SCRIPT_FILE=os.path.join(D, 's.scr'), US_POKE=' '.join(pk))
    if ll: e['US_LLTEST'] = str(ll)
    t = subprocess.run([os.path.join(PC, 'build', 'cz_pc.exe'), os.path.join(R, 'private', 'rom', 'comixzone.md'), str(N)], cwd=PC, env=e, stdout=subprocess.PIPE, stderr=subprocess.STDOUT).stdout.decode('utf-8', 'replace')
    m = re.search(r'\[checklines\] klatek (\d+).*?pikseli (\d+) .*?ze sprite.ami: (\d+)', t); q = re.search(r'\[ll\].*', t)
    return f"{ep}/{pg} {('zwykle', 'pióra', 'pamięć piór')[ll]}: klatek {m[1]}, różnych pikseli {m[2]} / {m[3]} (sprite'y) | {q[0]}" if m else f'{ep}/{pg} BŁĄD ' + t[-200:]
with ThreadPoolExecutor(14) as x:
    for l in x.map(run, [(j, k) for j in J for k in (0, 1, 2)]): print(l, flush=True)
