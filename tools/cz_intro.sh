#!/bin/bash
# Intro na Amidze 1 klatka po klatce (rozwijanie tytulu, tykniecia 838-960): cz_intro.sh <log>; blokada amiga1 wczesniej. Porownanie: tools/cz_intro.py
cd "$(dirname "$0")/.." || exit 1
A="python tools/amiga_remote.py"; D=WorkSD:Games/ComixZone-test; n=$1; shift
$A titles | grep -qi "comix" && { echo "gra lub okno otwarte - nie uruchamiam"; exit 1; }
$A start "$D/ComixZoneNew $D/rom/comixzone.md bootstart 20000000 2000000000 NODEAD TRACE=none CLUT SOUND=$D/sounds SNDOUT=PAULA SHOTSEQ=1 SHOTFROM=838 AUTOQUIT=960 $*" >/dev/null
sleep 20; for i in 1 2 3 4 5 6 7 8; do $A titles | grep -q "Comix Zone" || break; sleep 2; done
$A get RAM:czseq.bin build/a1/$n.bin >/dev/null; $A get RAM:ComixZone.log build/a1/$n.log >/dev/null; $A run "Delete RAM:czseq.bin RAM:ComixZone#? QUIET" >/dev/null
grep -a '^\[vsram\|HBlank n\|oddane' build/a1/$n.log | cut -c1-170
