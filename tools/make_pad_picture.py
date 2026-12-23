"""CD32 pad picture (ComixZone, from AlienVsPredator_Jaguar) for the launcher's "CD32 pad..." button (MultiView on the Workbench).

Writes build/pad/ComixZone_pad_<pl|en>.png and .iff (600x450, 256 colours, ILBM ByteRun1) from docs/pad/pad.html,
made with headless Chrome like the Crusader help pictures (ScummVM tools/make_help_images.py).
The page is laid out at 800x600 and drawn at SCALE (0.75, user 16.12.2026: smaller picture, the MultiView
window fits a 640x480 Workbench); Chrome draws it at that scale, so the text stays sharp.
    python tools/make_pad_picture.py
"""
import os, struct, subprocess, sys
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "build", "pad")
os.makedirs(OUT, exist_ok=True)
SCALE = 0.75
W, H = int(800 * SCALE), int(600 * SCALE)
CHROME = next(b for b in [r"C:\Program Files\Google\Chrome\Application\chrome.exe",
                          r"C:\Program Files (x86)\Google\Chrome\Application\chrome.exe",
                          r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"] if os.path.exists(b))

TXT = {
"pl": dict(LANG='pl', T_TITLE='PAD CD32', T_SUB='Domyślny układ – każdy przycisk można zmienić w oknie ustawień', T_L='przedmiot 2', T_R='przedmiot 3', T_DPAD='Krzyżak – ruch, kucanie', T_DPAD2='', T_PLAY='Start', T_PLAY2='w grze: pauza', T_PLAY3='w menu: wybór, dalej', T_YELLOW='Żółty – przedmiot 1', T_YELLOW2='', T_BLUE='Niebieski – skok', T_BLUE2='', T_RED='Czerwony – cios', T_GREEN='Zielony – blok', T_GREEN2='', T_GBOX='W GRZE', T_G0='Start (w grze: pauza)', K_ITEMS='żółty L R', T_G1='użycie przedmiotu z okienek 1 – 3', K_C='zielony', T_G2='inna funkcja: opcje gry (CUSTOM)', T_G3='pytanie, drugie Esc kończy grę', T_G4='zgłoszenie błędu', T_KBBOX='KLAWIATURA USB', K_ARROWS='strzałki', T_K0='ruch, kucanie', T_K1='cios · skok', T_K2='blok', T_K3='przedmiot 1 · 2 · 3', T_K4='Start (w grze: pauza), także Return', T_FOOT='Pad w porcie joysticka. Gra widzi pad 6-przyciskowy Mega Drive: A, B, C = cios, skok, blok; X, Y, Z = przedmioty.'),
"en": dict(LANG='en', T_TITLE='CD32 PAD', T_SUB='Default layout – every button can be changed in the settings window', T_L='item 2', T_R='item 3', T_DPAD='D-pad – move, duck', T_DPAD2='', T_PLAY='Start', T_PLAY2='in the game: pause', T_PLAY3='in menus: choose, go on', T_YELLOW='Yellow – item 1', T_YELLOW2='', T_BLUE='Blue – jump', T_BLUE2='', T_RED='Red – attack', T_GREEN='Green – block', T_GREEN2='', T_GBOX='IN THE GAME', T_G0='Start (in the game: pause)', K_ITEMS='yellow L R', T_G1='use the item from box 1 – 3', K_C='green', T_G2="another use: the game's options (CUSTOM)", T_G3='question, a second Esc quits', T_G4='bug report', T_KBBOX='USB KEYBOARD', K_ARROWS='arrows', T_K0='move, duck', T_K1='attack · jump', T_K2='block', T_K3='item 1 · 2 · 3', T_K4='Start (in the game: pause), Return too', T_FOOT='Pad in the joystick port. The game sees a 6-button Mega Drive pad: A, B, C = attack, jump, block; X, Y, Z = items.'),
}


def byterun1(row):
    out = bytearray(); i = 0; n = len(row)
    while i < n:
        j = i
        while j + 1 < n and row[j + 1] == row[i] and j - i < 127: j += 1
        if j > i:
            out += bytes([(257 - (j - i + 1)) & 0xFF, row[i]]); i = j + 1; continue
        j = i
        while j < n and j - i < 128 and not (j + 1 < n and row[j + 1] == row[j]): j += 1
        if j == i: j = i + 1
        out += bytes([j - i - 1]) + bytes(row[i:j]); i = j
    return bytes(out)


def write_ilbm(img, path):
    w, h = img.size
    pal = img.getpalette()[:768]
    pal += [0] * (768 - len(pal))
    px = img.tobytes()
    rb = ((w + 15) // 16) * 2
    body = bytearray()
    for y in range(h):
        row = px[y * w:(y + 1) * w]
        for p in range(8):
            bits = bytearray(rb)
            for x in range(w):
                if row[x] >> p & 1: bits[x >> 3] |= 0x80 >> (x & 7)
            body += byterun1(bits)
    def chunk(t, d):
        return t + struct.pack(">I", len(d)) + d + (b"\0" if len(d) & 1 else b"")
    bmhd = struct.pack(">HHhhBBBBHBBhh", w, h, 0, 0, 8, 0, 1, 0, 0, 1, 1, w, h)
    form = b"ILBM" + chunk(b"BMHD", bmhd) + chunk(b"CMAP", bytes(pal)) + chunk(b"BODY", bytes(body))
    open(path, "wb").write(b"FORM" + struct.pack(">I", len(form)) + form)


def main():
    tpl = open(os.path.join(ROOT, "docs", "pad", "pad.html"), encoding="utf-8").read()
    for lang, t in TXT.items():
        html = tpl
        for k, v in t.items(): html = html.replace("{{" + k + "}}", v)
        hp = os.path.join(OUT, "pad_%s.html" % lang)
        open(hp, "w", encoding="utf-8").write(html)
        png = os.path.join(OUT, "ComixZone_pad_%s.png" % lang)
        subprocess.run([CHROME, "--headless=new", "--disable-gpu", "--hide-scrollbars", "--force-device-scale-factor=%g" % SCALE,
                        "--window-size=%d,%d" % (800, 600), "--screenshot=" + png, "file:///" + hp.replace("\\", "/")],
                       check=True, capture_output=True)
        im = Image.open(png).convert("RGB").crop((0, 0, W, H))
        q = im.quantize(colors=256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE)
        q.save(os.path.join(OUT, "ComixZone_pad_%s_256.png" % lang))
        write_ilbm(q, os.path.join(OUT, "ComixZone_pad_%s.iff" % lang))
        print(lang, os.path.getsize(os.path.join(OUT, "ComixZone_pad_%s.iff" % lang)), "bytes")


if __name__ == "__main__":
    main()
