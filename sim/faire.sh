#!/bin/bash
# Compile le simulateur et produit les images dans sim/images.   sim/faire.sh [x y …] = touche ces points puis photographie
cd "$(dirname "$(realpath "$0")")/.."; L=.pio/libdeps/ecran/lvgl; B=sim/construction; mkdir -p $B sim/images
F="-O1 -g -w -DLV_CONF_PATH=$PWD/src/lv_conf.h -I$L -I$L/src -Isrc"
{ find $L/src -name '*.c'; ls src/polices/*.c; } | while read f; do o=$B/c$(echo $f | tr / _).o; [ $o -nt $f ] && [ $o -nt src/lv_conf.h ] || echo "$f $o"; done | xargs -r -P 8 -L 1 sh -c 'gcc '"$F"' -c $0 -o $1' || exit 1
g++ -std=gnu++17 $F ${SAN:-} -Wall -Wno-unused -Wno-unused-parameter -c src/ui.cpp -o $B/ui.o & g++ -std=gnu++17 $F ${SAN:-} -c sim/sim.cpp -o $B/sim.o & wait
g++ ${SAN:-} $B/*.o -lm -o $B/sim && rm -f sim/images/*.ppm && $B/sim "$@"
polices/venv/bin/python - <<'P'
import glob,zlib,struct,os
for f in glob.glob("sim/images/*.ppm"):
    b=open(f,"rb").read(); b=b[b.index(b"255\n")+4:]; r=b"".join(b"\0"+b[y*2400:(y+1)*2400] for y in range(480)); c=lambda t,d: struct.pack(">I",len(d))+t+d+struct.pack(">I",zlib.crc32(t+d)); open(f[:-3]+"png","wb").write(b"\x89PNG\r\n\x1a\n"+c(b"IHDR",struct.pack(">IIBBBBB",800,480,8,2,0,0,0))+c(b"IDAT",zlib.compress(r))+c(b"IEND",b"")); os.remove(f)
P
