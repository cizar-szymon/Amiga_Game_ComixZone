"""Sumy FNV-1a bajtów w miejscach łatek (game/cz_sums.h) – w repo nie ma bajtów ROM-u."""
from pathlib import Path
import sys
rom = Path(sys.argv[1] if len(sys.argv) > 1 else "private/rom/comixzone.md").read_bytes()
P = [("A7ZERO", 0x1E3C1A, 2), ("A7TOP", 0x1E3C4A, 6), ("STACK1", 0x2186, 10), ("STACK2", 0x21DC, 10), ("VBSTACK", 0x232A, 6),
     ("VBSTACK2", 0x2336, 6), ("MAINLOOP", 0x1E3D2A, 14), ("WAITVB", 0x25FE, 6), ("RAMCODE", 0x1CBD58, 8)]
out = ["/* z tools/cz_patch_sums.py */"]
for n, a, l in P:
    h = 0x811C9DC5
    for b in rom[a:a + l]: h = ((h ^ b) * 0x01000193) & 0xFFFFFFFF
    out.append(f"#define CZ_S_{n:<9} {l}, 0x{h:08X}UL")
Path("game/cz_sums.h").write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
print("\n".join(out))
