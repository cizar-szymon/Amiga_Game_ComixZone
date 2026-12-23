#!/bin/bash
# Test w WinUAE: cz_wuae.sh boot | run <s> <zrzut> [opcje gry...] | log <plik> | quit
# Blokadę winuae (lock.py) bierze i oddaje wołający. PID własnego WinUAE w build/winuae.pid – zatrzymywany tylko on.
cd "$(dirname "$0")/.." || exit 1
A="python tools/amiga_remote.py --config C:/amiga-dev/amiagent-winuae.cfg"
mkdir -p build
case $1 in
boot)
  tasklist | grep -qi winuae && { echo "WinUAE juz dziala"; exit 1; }
  powershell -NoProfile -Command "(Start-Process 'C:\Program Files\WinUAE\winuae64.exe' -ArgumentList '-f','C:\amiga-dev\winuae\ComixZone_A1200_OS32_net.uae','-s','use_gui=no' -PassThru).Id" | tr -d '\r' > build/winuae.pid
  for i in $(seq 1 30); do sleep 1; $A ping 2>/dev/null | grep -q OK && { echo "start po $i"; exit 0; }; done; echo "brak AmiAgenta"; exit 1;;
run)
  s=$2; shot=$3; shift 3
  $A start "COMIX:ComixZoneNative CZROM:comixzone.md bootstart 20000000 2000000000 NODEAD TRACE=none CLUT $*"
  sleep $s; $A titles; [ "$shot" != - ] && $A shot "$shot";;
log) $A get RAM:ComixZone.log "$2";;
quit) [ -s build/winuae.pid ] && taskkill //F //PID "$(cat build/winuae.pid)" && rm -f build/winuae.pid;;
esac
