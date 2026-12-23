"""Porównanie zrzutów stanu VDP (VDPDUMP=): python tools/cz_vdpcmp.py a.vdp b.vdp – rejestry, VSRAM, CRAM, obszary VRAM"""
import sys
a, b = (open(p, 'rb').read() for p in sys.argv[1:3])
print('regs A', a[:24].hex(' ')); print('regs B', b[:24].hex(' '))
print('VSRAM', a[24:32].hex(), b[24:32].hex(), 'CRAM różnych', sum(x != y for x, y in zip(a[104:232], b[104:232])))
va, vb = a[232:232 + 65536], b[232:232 + 65536]; run = None
for t in range(0, 65536 + 32, 32):
    d = t < 65536 and va[t:t + 32] != vb[t:t + 32]
    if d and run is None: run = t
    if not d and run is not None:
        print(f'VRAM ${run:04X}-${t - 1:04X}  A {va[run:run + 12].hex()}  B {vb[run:run + 12].hex()}'); run = None
