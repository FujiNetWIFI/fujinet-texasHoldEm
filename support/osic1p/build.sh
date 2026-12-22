#!/usr/bin/env bash
# build.sh [rig] -- the C1P disk: both layouts of the program and the boot track.
#
#   support/osic1p/build.sh          the real thing: build/osic1p/texas.65d
#   support/osic1p/build.sh rig      build/osic1p/texas-rig.65d, for the private server of
#                                    support/osic1p/rig.sh and its dev tables
#
# The layouts are separate programs of one source (OSI_LAYOUT), so each is built
# from scratch (build/osic1p/texas24.bin, texas48.bin); boot.s picks one at boot
# from the layout CONFIG saved on the card. FUJINET_LIB is the fujinet-lib with
# the osic1p target. Needs cc65 (cl65, ca65, ld65).
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../.." && pwd)
FUJINET_LIB=${FUJINET_LIB:-$HOME/Workspace/fnlib-osic1p}
TH_PORT=${TH_PORT:-8100}
cd "$REPO"
ENDPOINT= RIG=() DISK=texas
if [ "${1:-}" = rig ]; then
    ENDPOINT=http://127.0.0.1:$TH_PORT/ RIG=(ENDPOINT=$ENDPOINT DEV_TABLES=1) DISK=texas-rig
fi
mkdir -p build/osic1p
for layout in 24 48; do
    rm -rf build/texas/osic1p r2r/osic1p
    make FUJINET_LIB="$FUJINET_LIB" PLATFORMS=osic1p OSI_LAYOUT=$layout "${RIG[@]}" \
        osic1p > build/osic1p/make-$layout.log 2>&1 || { tail -20 build/osic1p/make-$layout.log; exit 1; }
    cp r2r/osic1p/texas.bin build/osic1p/texas$layout.bin
    grep -E "^BSS " build/osic1p-$layout.map | awk -v l=$layout '{print "layout " l ": ends at $" $3}'
done

ca65 -I support/osic1p -o build/osic1p/boot.o support/osic1p/boot.s
ld65 -C support/osic1p/boot.cfg -S 0x0E00 -o build/osic1p/boot.bin build/osic1p/boot.o
python3 -I support/osic1p/mkdisk.py build/osic1p/boot.bin build/osic1p/texas24.bin \
    build/osic1p/texas48.bin build/osic1p/$DISK.65d
