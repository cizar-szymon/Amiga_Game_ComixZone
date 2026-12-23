#!/bin/bash
# Pomiar jednego kadru na Amidze 1: [T=300 tykniec] [Q=2350 koniec] cz_kadr.sh <log> <kadr = strona*11+kadr> [opcje gry]; sam bierze i oddaje blokade, ok. 80 s.
cd "$(dirname "$0")/.." || exit 1
A="python tools/amiga_remote.py"; L="python C:/amiga-dev/locks/lock.py"
$A titles | grep -qi "comix" && { echo "gra lub okno otwarte - nie uruchamiam"; exit 1; }
$L take amiga1 comixzone "pomiar kadru $2" || exit 1
trap '$L release amiga1 comixzone' EXIT
$A put port/amiga/native/build/ComixZoneNative WorkSD:Games/ComixZone-test/ComixZoneNew >/dev/null
Q=${Q:-2350} bash tools/cz_tour.sh $1 ${T:-300} $2 "$3" | grep -v 'od tyk'
grep -a '^\[tourt\|^\[tourx' build/a1/$1.log | cut -c1-420
grep -a '^\[tr\]' build/a1/$1.log | sed 's/\[tr\] //' | awk '{n[$2]++; r[$2]+=$4; s[$2]+=$3} END{for(k in n) printf "slad: powod %s, klatek %d, od tykniecia %.1f, render %.1f (0,1 ms)\n", k,n[k],s[k]/n[k],r[k]/n[k]}'
