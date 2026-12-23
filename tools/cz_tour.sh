#!/bin/bash
# Wszystkie kadry gry na Amidze 1 w jednym uruchomieniu: cz_tour.sh <log> [tykniec na kadr=420] [od kadru=0]; blokada amiga1 wczesniej.
cd "$(dirname "$0")/.." || exit 1
A="python tools/amiga_remote.py"; D=WorkSD:Games/ComixZone-test; n=$1; T=${2:-420}; F=${3:-0}; mkdir -p build/a1
$A titles | grep -q "Comix Zone" && { echo "gra juz dziala - nie uruchamiam"; exit 1; }
$A run "Avail FLUSH" | grep -i 'chip\|fast'
$A start "$D/ComixZoneNew $D/rom/comixzone.md bootstart 20000000 2000000000 NODEAD TRACE=none CLUT SOUND=$D/sounds SNDOUT=PAULA STAGE=1 AUTOPAD=$D/test/e0.scr TOUR=$T TOURFROM=$F SHOTSEQ=200 AUTOQUIT=${Q:-110000} HEARTBEAT=600 $4" >/dev/null
sleep 40; t0=$(date +%s)
while $A titles | grep -q "Comix Zone"; do [ $(( $(date +%s) - t0 )) -gt 1900 ] && { echo "limit 32 min"; break; }; sleep 15; done
$A get RAM:ComixZone.log build/a1/$n.log >/dev/null; $A get RAM:czseq.bin build/a1/$n.bin >/dev/null 2>&1; $A run "Delete RAM:czseq.bin RAM:ComixZone#? QUIET" >/dev/null
$A run "Avail FLUSH" | grep -i 'chip\|fast'; echo "gra trwala ok. $(( $(date +%s) - t0 + 40 )) s"
grep -a '^\[tour\|oddane\|rcheck\|vsram\|paletami\|miganie\|graj=\|AUTO, pom\|HBlank n\|wyjście:' build/a1/$n.log | cut -c1-190
