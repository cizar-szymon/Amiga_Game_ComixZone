#!/bin/bash
# Epizody na WinUAE (dziala juz: cz_wuae.sh boot): cz_wuae_levels.sh "1 2 3" [tykniec] -> build/wl/eN.{log,bin,png}; ok. minuty na epizod
cd "$(dirname "$0")/.." || exit 1
A="python tools/amiga_remote.py --config C:/amiga-dev/amiagent-winuae.cfg"; T=${2:-3300}; mkdir -p build/wl
for e in $1; do
  $A start "COMIX:ComixZoneNative CZROM:comixzone.md bootstart 20000000 2000000000 NODEAD TRACE=none CLUT SHOTSEQ=110 STAGE=$e AUTOPAD=COMIX:e$((e-1))p0a.scr AUTOQUIT=$T $EXTRA" >/dev/null
  sleep $((T / 60 + 3))
  for i in 1 2 3 4 5 6 7 8 9 10; do $A titles | grep -q "Comix Zone" || break; sleep 1; done
  sleep 1; $A get RAM:ComixZone.log build/wl/e$e.log >/dev/null; $A get RAM:czseq.bin build/wl/e$e.bin >/dev/null
  $A run "Delete RAM:czseq.bin QUIET" >/dev/null
  python tools/cz_seq.py build/wl/e$e.bin build/wl/e$e.png >/dev/null
  echo "== $e: $(grep -a 'wyjście:' build/wl/e$e.log | cut -c1-90)"
  grep -a 'na klatkę: render\|obroty pętli\|paletami linii\|pułapki oddane\|wolne CPU co\|AUTO, pom\|szybko/wzorcowo\|\[vb\] tyknięć\|z czekania\|z pętli czekania:' build/wl/e$e.log | cut -c1-190
done
