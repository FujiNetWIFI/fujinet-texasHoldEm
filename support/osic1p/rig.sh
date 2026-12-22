#!/usr/bin/env bash
# rig.sh STEPS OUTDIR -- a scenario on the C1P disk in FujiNet Go OSI's headless
# runner (osi_headless: the emulated C1P with the FujiNet card and the
# in-process FujiNet) against a private Texas Hold'em server, in a network
# namespace: never the production server, which isn't even reachable from it.
#
# The runner boots CONFIG from the card, which mounts the disk from the SD
# folder; scenarios/boot.inc does that and STEPS go on from the game's title.
# In STEPS, "shot @/NAME.ppm" writes OUTDIR/NAME.png.
#
# Env:
#   DISK    the disk (default build/osic1p/texas-rig.65d: make osic1p-rig), built
#           for http://127.0.0.1:8100/ and the dev tables
#   PREFS   CONFIG's saved screen settings: 0 24x24 (default), 1 48x12, 2 24x24 in
#           color, 3 48x12 in color (the 630 board is always there)
#   TMO     seconds before the runner is stopped (default 900)
#   SERVER  the server's source (default ~/Workspace/servers/fujinet-game-system/
#           texasholdem/server)
#   OSI     the desktop's tree (default ~/Workspace/fujinet-go-osi-desktop, built
#           in build-gnome)
set -euo pipefail
HERE=$(cd "$(dirname "$0")/../.." && pwd)
STEPS=$(realpath -m "$1")
OUT=$(realpath -m "$2")
DISK=$(realpath -m "${DISK:-$HERE/build/osic1p/texas-rig.65d}")
SERVER=${SERVER:-$HOME/Workspace/servers/fujinet-game-system/texasholdem/server}
OSI=${OSI:-$HOME/Workspace/fujinet-go-osi-desktop}
RUNNER=$OSI/build-gnome/core/tests/osi_headless
[ -f "$DISK" ] && [ -f "$STEPS" ] && [ -x "$RUNNER" ] || {
    echo "rig.sh: need $DISK, $STEPS, $RUNNER" >&2; exit 2; }
# The disk has to talk to this rig's server, never the live one
grep -aq "http://127.0.0.1:8100/" "$DISK" || {
    echo "rig.sh: $DISK is not built for http://127.0.0.1:8100/ (make osic1p-rig)" >&2; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"
cp "$DISK" "$OUT/texas.65d"
# The boot steps, then the scenario's, with shots written to OUTDIR
cat "$HERE/support/osic1p/scenarios/boot.inc" "$STEPS" | sed "s|@/|$OUT/|g" > "$OUT/steps"
( cd "$SERVER" && go build -o "$OUT/thserver" . )
export OUT RUNNER TMO="${TMO:-900}" PREFS="${PREFS:-0}"
unshare -rn bash -c '
    ip link set lo up
    ( cd "$OUT" && PORT=8100 exec ./thserver -disable-lobby ) > "$OUT/server.log" 2>&1 &
    trap "kill -9 \$(jobs -p) 2>/dev/null; true" EXIT
    for i in $(seq 80); do ss -ltn | grep -q ":8100 " && break; sleep 0.25; done
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy timeout -s KILL "$TMO" \
        "$RUNNER" --set card_prefs="$PREFS" --set enable_gamepad=0 --import "$OUT/texas.65d" \
        --steps "$OUT/steps" > "$OUT/stdout.txt" 2>&1; echo "exit $?" >> "$OUT/stdout.txt"
'
for f in "$OUT"/*.ppm; do
    [ -e "$f" ] || continue
    magick "$f" "${f%.ppm}.png" && rm -f "$f"
done
grep -E "^(PASS|FAIL)|exit [0-9]" "$OUT/stdout.txt" | tail -n 3
