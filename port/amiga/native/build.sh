#!/bin/bash
# Budowa ComixZoneNative wewnątrz Dockera (amigadev/crosstools:m68k-amigaos-gcc10), pliki równolegle; wołane z build.ps1.
# Kompilowane są tylko pliki starsze niż źródło lub którykolwiek nagłówek / .inc; argument "clean" = wszystko.
cd /w || exit 1
export PATH=/opt/m68k-amigaos/bin:$PATH
B=port/amiga/native/build; N=port/amiga/native; mkdir -p $B
CF="-O2 -std=c99 -Wall -Wno-unused-parameter -noixemul -fno-peephole2 -D__AMIGA__ -D_AMIGA -mcpu=68020 -mtune=68060 -m68020-60 -I/w/$N/includes"
[ "$1" = clean ] && rm -f $B/*.o
HDR=$(ls -t md/*.h md/*.inc game/*.h port/amiga/version.h $N/*.h $N/build.sh | head -1)
SRC="$N/main_native.c $N/mmu_setup.c $N/bus_err.c $N/bus_err_asm.s $N/priv_trap.c $N/bus_fast.c $N/snd_paula.c $N/report.c md/md.c md/vdp_render.c md/vdp_ref.c md/hint_sim.c"
OBJ=""; PIDS=""
for s in $SRC; do
  o=$B/$(basename "${s%.*}").o; OBJ="$OBJ $o"
  [ -f $o ] && [ $o -nt $s ] && [ $o -nt $HDR ] && continue
  D=""; case $s in md/*) D="-DMD_NATIVE";; esac
  ( m68k-amigaos-gcc $CF $D -c -o $o $s || { rm -f $o; exit 1; } ) & PIDS="$PIDS $!"
done
rc=0; for p in $PIDS; do wait $p || rc=1; done
[ $rc = 0 ] || exit 1
m68k-amigaos-gcc -noixemul -o $B/ComixZoneNative $OBJ -lamiga -Wl,-Map,$B/ComixZoneNative.map || exit 1
m68k-amigaos-nm -A $B/*.o > $B/objsyms.txt      # profiler (tools/pcmap.py)
