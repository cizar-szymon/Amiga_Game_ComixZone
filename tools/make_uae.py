"""Zrób plik .uae dla WinUAE (Comix Zone) na podstawie konfiguracji Earthworm Jim.
Woluminy: COMIX: = port/amiga/native/build (gra), CZROM: = private/rom (ROM), CZSND: = private/sounds/amiga
(nagrania), oba tylko do odczytu; WOW: zostaje z wzoru."""
from pathlib import Path

src = Path(r"C:/amiga-dev/winuae/EarthwormJim_A1200_OS32_net.uae")
dst = Path(r"C:/amiga-dev/winuae/ComixZone_A1200_OS32_net.uae")
root = r"C:\Workprojects\AmigaGAMES\ComixZone"
Path(root, "private", "sounds", "amiga").mkdir(parents=True, exist_ok=True)

out = []
for line in src.read_text(encoding="utf-8", errors="replace").splitlines(keepends=True):
    if line.startswith("config_description="):
        line = "config_description=Comix Zone - A1200 68060 OS3.2 RTG + AmiAgent\n"
    elif line.startswith("filesystem2=rw,EWJ:"):
        line = "filesystem2=rw,COMIX:Comix:" + root + r"\port\amiga\native\build,-128" + "\n"
    elif line.startswith("filesystem2=ro,EWJSND:"):
        line = "filesystem2=ro,CZSND:CZSnd:" + root + r"\private\sounds\amiga,-128" + "\n"
    elif line.startswith("filesystem2=ro,EWJROM:"):
        line = "filesystem2=ro,CZROM:CZRom:" + root + r"\private\rom,-128" + "\n"
    elif line.startswith("uaehf") and any(k in line for k in ("EWJ:", "EWJROM", "EWJSND")):
        continue
    out.append(line)
dst.write_text("".join(out), encoding="utf-8")
print("Napisano", dst)
for l in out:
    if "filesystem2" in l or "uaehf" in l or "config_description" in l:
        print(" ", l.rstrip())
