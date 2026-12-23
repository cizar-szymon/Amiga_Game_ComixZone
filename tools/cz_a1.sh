#!/bin/bash
# Pomiar na Amidze 1: cz_a1.sh <nazwa logu> <STAGE> [opcje gry]; program ComixZoneNew w szufladzie testowej, blokada amiga1 wczesniej.
cd "$(dirname "$0")/.." || exit 1
A="python tools/amiga_remote.py"; D=WorkSD:Games/ComixZone-test; n=$1; e=$2; shift 2; mkdir -p build/a1
$A titles | grep -q "Comix Zone" && { echo "gra juz dziala - nie uruchamiam"; exit 1; }
$A start "$D/ComixZoneNew $D/rom/comixzone.md bootstart 20000000 2000000000 NODEAD TRACE=none CLUT SOUND=$D/sounds SNDOUT=PAULA STAGE=$e AUTOPAD=$D/test/e$((e-1)).scr AUTOQUIT=${T:-3300} $*" >/dev/null
sleep $((${T:-3300} / 60 + 4)); for i in 1 2 3 4 5 6; do $A titles | grep -q "Comix Zone" || break; sleep 1; done
$A get RAM:ComixZone.log build/a1/$n.log >/dev/null; $A get RAM:czseq.bin build/a1/$n.bin >/dev/null 2>&1; $A run "Delete RAM:czseq.bin RAM:ComixZone#? QUIET" >/dev/null
echo "== $n"; grep -a '^\[tour\|^\[woda\|^\[cz?\|na klatkę: render\|render:\|droga linia\|AUTO, pom\|wolne CPU co\|^\[split\|pułapki oddane\|graj=\|HBlank nieznane' build/a1/$n.log | cut -c1-210
