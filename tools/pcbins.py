#!/usr/bin/env python3
"""Koszyki próbek PC (16 B) w jednej funkcji portu jako przesunięcia w pliku .o (do objdump -d).

    python tools/pcbins.py LOG FUNKCJA [--build port/amiga/native/build]
"""
import argparse, os, re, sys
from collections import defaultdict
ap = argparse.ArgumentParser(); ap.add_argument('log'); ap.add_argument('fn')
ap.add_argument('--build', default='port/amiga/native/build'); a = ap.parse_args()
base = {}
for l in open(os.path.join(a.build, 'ComixZoneNative.map'), encoding='latin-1'):
    m = re.match(r'^ \.text\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)', l)
    if m: base[os.path.basename(m.group(3))] = int(m.group(1), 16)
syms = []
for l in open(os.path.join(a.build, 'objsyms.txt'), encoding='latin-1'):
    m = re.match(r'^(\S+?\.o):([0-9a-f]{8}) ([Tt]) (\S+)', l)
    if m and os.path.basename(m.group(1)) in base:
        o = os.path.basename(m.group(1)); syms.append((base[o] + int(m.group(2), 16), m.group(4).lstrip('_'), o, int(m.group(2), 16)))
syms.sort()
main = next(s[0] for s in syms if s[1] == 'main' and s[2] == 'main_native.o')
fn = [s for s in syms if s[1] == a.fn][0]
nxt = min((s[0] for s in syms if s[0] > fn[0]), default=fn[0] + 0x10000)
run_main = None; bins = defaultdict(int)
for l in open(a.log, encoding='utf-8', errors='replace'):
    m = re.search(r'\[addr\] &main=(?:0x)?([0-9a-fA-F]+)', l)
    if m: run_main = int(m.group(1), 16)
    m = re.search(r'\[pcsample\] poza grą PC~\$([0-9A-F]+): (\d+)', l)
    if m: bins[int(m.group(1), 16)] += int(m.group(2))
d = run_main - main
tot = 0
for pc in sorted(bins):
    la = pc - d
    if fn[0] <= la < nxt:
        print('%s+0x%05x  (.o 0x%05x)  %d' % (a.fn, la - fn[0], la - fn[0] + fn[3], bins[pc])); tot += bins[pc]
print('razem', tot)
