#!/bin/bash
# Compile puis installe l'application sur l'écran branché en USB (Wi-Fi, clé et réglages gardés).  Avant : sudo setfacl -m u:$USER:rw /dev/ttyUSB0
cd "$(dirname "$(realpath "$0")")"; ~/.local/share/platformio-venv/bin/pio run > construction.log 2>&1 || { grep -E "error" construction.log; exit 1; }
P=/dev/ttyUSB0; for a in "$@"; do [ "$a" = --neuf ] && NEUF=1 || P=$a; done
[ -n "$NEUF" ] && { ~/.local/share/esptool/bin/esptool --port "$P" --baud 921600 erase-flash > effacement.log 2>&1 || { tail -3 effacement.log; exit 1; }; echo "mémoire effacée"; }   # --neuf : repart de zéro (Wi-Fi, clé et réglages perdus)
~/.local/share/esptool/bin/esptool --port "$P" --baud 921600 --after hard-reset write-flash 0x0 .pio/build/ecran/bootloader.bin 0x8000 .pio/build/ecran/partitions.bin 0xe000 ~/.platformio/packages/framework-arduinoespressif32/tools/partitions/boot_app0.bin 0x10000 .pio/build/ecran/firmware.bin 2>&1 | tr '\r' '\n' | grep -E "error|Hard"
