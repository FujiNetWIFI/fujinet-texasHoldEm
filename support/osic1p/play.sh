#!/usr/bin/env bash
# play.sh [24|48] [color] -- play Texas Hold'em on the Challenger 1P in a FujiNet Go
# OSI window, against a private server (never the live one).
#
#   support/osic1p/play.sh            the 24x24 program
#   support/osic1p/play.sh 48 color   the 48x12 program with the 630's color
#
# Builds the rig disk if it isn't there, starts the private server on
# 127.0.0.1:8100 and the GNOME app on a throwaway profile whose SD folder holds the
# disk, with CONFIG's screen setting saved. In CONFIG: RETURN on the SD host, D to
# texas.65d, RETURN, RETURN (read only), then ESC twice to boot it. The 7-bot table
# (eight seats) is the first in the list. Close the window to end.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../.." && pwd)
OSI=${OSI:-$HOME/Workspace/fujinet-go-osi-desktop}
APP=$OSI/build-gnome/frontends/gnome/fujinet-go-osi-gnome
SERVER=${SERVER:-$HOME/Workspace/servers/fujinet-game-system/texasholdem/server}
PREFS=0
for arg in "$@"; do
    case $arg in
    24) ;;
    48) PREFS=$((PREFS | 1)) ;;
    color) PREFS=$((PREFS | 2)) ;;
    *) echo "play.sh: unknown argument $arg" >&2; exit 2 ;;
    esac
done
DISK=$REPO/build/osic1p/texas-rig.65d
[ -f "$DISK" ] || "$HERE/build.sh" rig
[ -x "$APP" ] || { echo "play.sh: no $APP (build the desktop)" >&2; exit 2; }
if ss -ltn | grep -q ":8100 "; then
    echo "play.sh: something already listens on 8100" >&2; exit 2
fi
PROFILE=$(mktemp -d "${TMPDIR:-/tmp}/th-osi-play-XXXXXX")
trap 'kill $(jobs -p) 2>/dev/null; rm -rf "$PROFILE"' EXIT
( cd "$SERVER" && go build -o "$PROFILE/thserver" . )
mkdir -p "$PROFILE/config/fujinet-go-osi" "$PROFILE/data/fujinet-go-osi/fujinet/SD"
printf 'card_prefs=%d\n' "$PREFS" > "$PROFILE/config/fujinet-go-osi/settings.ini"
cp "$DISK" "$PROFILE/data/fujinet-go-osi/fujinet/SD/texas.65d"
( cd "$PROFILE" && PORT=8100 exec ./thserver -disable-lobby ) > "$PROFILE/server.log" 2>&1 &
for _ in $(seq 80); do ss -ltn | grep -q ":8100 " && break; sleep 0.25; done
XDG_CONFIG_HOME=$PROFILE/config XDG_DATA_HOME=$PROFILE/data "$APP"
