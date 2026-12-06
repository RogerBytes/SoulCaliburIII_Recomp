#!/usr/bin/env bash
# A round won by Perfect, headless (reference/README.md, "A Perfect"): Soul Arena's Quick Play as Zasalamel, the computer
# doing nothing (SC3_NO_AI=1) with its health held at 1 (SC3_ONE_HIT_KO=2), the 1P side walking in and slashing. The
# first round ends at the first hit, about frame 4995, PERFECT on screen from about 5040.
#   reference/cheats/perfect.sh BUILD_DIR OUT [frames] [VAR=value ...]
#   reference/cheats/perfect.sh build/bozo /tmp/perfect-ntsc
#   reference/cheats/perfect.sh build/bozo-pal /tmp/perfect-pal-fr 5400 SC3_LANGUAGE=fr
# Writes OUT/log.txt (the cheats' health lines, a report every 10 frames), OUT/perfect.wav, and with ffmpeg
# OUT/perfect_clip.wav, from one second before the knockout to five after (the wav's time is the EE clock's).
set -euo pipefail
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
build=$(realpath "$1"); out=$2; frames=${3:-5400}
shift $(($# < 3 ? $# : 3))
rm -rf "$out"
mkdir -p "$out/user"
env "$@" PS2X_USER_DIR="$out/user" PS2X_LOG_FILE=0 SC3_NO_MOVIES=1 SC3_NO_AI=1 SC3_ONE_HIT_KO=2 SC3_CHEATS_LOG=1 \
    "$build/sc3-headless" --frames "$frames" --report 10 --pad-script "$here/perfect_route.txt" --card-dir "$out/card" \
    --wav "$out/perfect.wav" > "$out/log.txt" 2>&1
grep '^\[sc3:cheats\]' "$out/log.txt"
ko=$(awk '$1 == "[sc3:cheats]" {h = $NF + 0; if (up && h <= 0) {print $3 + 0; exit} if (h >= 1) up = 1}' "$out/log.txt")
if [ -z "$ko" ]; then
    echo "no knockout of the 2P side by frame $frames" >&2
    exit 1
fi
cycle=$(awk -v f=$((ko / 10 * 10)) '$1 == "frame" && $2 == f ":" {print $5; exit}' "$out/log.txt")
at=$(awk -v c="$cycle" 'BEGIN {printf "%.2f", c / 294912000}')
echo "knockout at frame $ko, $at s into perfect.wav"
if command -v ffmpeg > /dev/null; then
    ffmpeg -v error -y -ss "$(awk -v t="$at" 'BEGIN {print t - 1}')" -t 6 -i "$out/perfect.wav" "$out/perfect_clip.wav"
    echo "$out/perfect_clip.wav"
fi
