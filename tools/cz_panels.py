"""Comix Zone na PC: przegląd wszystkich miejsc gry ($FFBFD0 = strona 0-5, $FFBFCF = kadr 0-N) równolegle.
Użycie: cz_panels.py obraz|linie|hint [klatki=2300] [kadry=0-10]; życie bohatera uzupełniane co 30 klatek.
obraz: arkusz port/pc/build/pan/sheet.png; linie: renderer szybki = wzorcowy; hint: symulacja HBlanku = model linii."""
import os, sys, subprocess, re, time
from concurrent.futures import ThreadPoolExecutor
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); PC = os.path.join(R, 'port', 'pc'); D = os.path.join(PC, 'build', 'pan'); os.makedirs(D, exist_ok=True)
M = sys.argv[1]; N = int(sys.argv[2]) if len(sys.argv) > 2 else 2300; a, b = (int(x) for x in (sys.argv[3] if len(sys.argv) > 3 else '0-10').split('-'))
SH = [f for f in (1900, 2200, N // 100 * 100 - 100)]
def script():
    o = ['600:start+ 606:start- 900:start+ 906:start- 1200:start+ 1206:start- 1500:start+ 1506:start-']; t = 1900
    while t < N - 60:
        d = 'left' if (t // 300) % 4 == 3 else 'right'
        o.append(f'{t}:{d}+ {t+10}:b+ {t+18}:b- {t+26}:b+ {t+34}:b- {t+40}:c+ {t+54}:c- {t+57}:{d}-')
        if (t // 60) % 5 == 4: o.append(f'{t+58}:down+ {t+59}:down-')
        t += 60
    return ' '.join(o)
open(os.path.join(D, 's.scr'), 'w').write(script())
def run(j):
    ep, pg = j; n = f'e{ep}p{pg}'
    pk = [f'{f}:FFBFD0:{ep}:1 {f}:FFBFCF:{pg}:1' for f in (1190, 1260, 1400, 1500)] + [f'{f}:FFBF04:4FF:2 {f}:FFBF18:4FF:2' for f in range(1950, N, 30)]
    e = dict(os.environ, US_NTSC='1', US_SCRIPT_FILE=os.path.join(D, 's.scr'), US_POKE=' '.join(pk))
    if M == 'obraz': e.update(US_SHOT_EVERY='100', US_REFSHOTS=f'build\\pan\\{n}')
    if M == 'linie': e.update(US_CHECK_LINES='1', US_HIBIT='1')
    if M == 'hint': e.update(US_HINTCHECK='1', US_HINTPC='237C', US_HINTLAG='0', US_HINTTOL='1')
    try: p = subprocess.run([os.path.join(PC, 'build', 'cz_pc.exe'), os.path.join(R, 'private', 'rom', 'comixzone.md'), str(N)], cwd=PC, env=e, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=100); t = p.stdout.decode('utf-8', 'replace'); rc = p.returncode
    except subprocess.TimeoutExpired: t, rc = '', 'LIMIT'
    open(os.path.join(D, f'{n}_{M}.log'), 'w', encoding='utf-8').write(t); return j, rc, t
t0 = time.time(); J = [(e, p) for e in range(6) for p in range(a, b + 1)]
with ThreadPoolExecutor(12) as x: res = list(x.map(run, J))
if M == 'obraz':
    from PIL import Image, ImageDraw
    im = Image.new('RGB', ((b - a + 1) * 120, 6 * 3 * 90)); d = ImageDraw.Draw(im)
    for (e, p), rc, t in res:
        for k, f in enumerate(SH):
            q = os.path.join(D, f'e{e}p{p}', f'f{f:05d}.bmp')
            if os.path.exists(q): im.paste(Image.open(q).convert('RGB').resize((119, 83)), ((p - a) * 120, (e * 3 + k) * 90))
        d.text(((p - a) * 120 + 2, e * 270), f'{e}/{p}' + ('' if rc == 0 else f' rc{rc}'), fill='yellow')
    im.save(os.path.join(D, 'sheet.png'))
else:
    bad = 0
    for (e, p), rc, t in res:
        if M == 'linie':
            m = re.search(r'\[checklines\] klatek (\d+).*?pikseli (\d+) .*?ze sprite.ami: (\d+).*?wzorcowe klatki (\d+)/(\d+)', t); ok = m and m[2] == '0' and m[3] == '0' and rc == 0; s = m.groups() if m else t[-150:]
        else:
            m = re.findall(r'\[hk\] klatek.*', t); s = m[-1][:230] if m else t[-150:]; ok = m and 'nieznanych 0 ' in s and rc == 0
        if not ok or '-v' in sys.argv: bad += 1; print(f'{e}/{p} rc={rc}', s)
    print(f'{M}: miejsc {len(res)}, z uwagami {bad}')
print(f'czas {time.time()-t0:.0f} s')
