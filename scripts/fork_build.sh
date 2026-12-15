#!/bin/bash
# The fork's build (rae-support), on the VM (MSYS2): the engine's patches applied (each one only once), then the game
# built into C:/sc3/build-rae03. The branch is brought up to date before (not here: a script must not replace itself
# while it runs):
#   cd /c/sc3/recomp-v2 && git fetch origin && git checkout -f rae-support && git reset --hard origin/rae-support && bash scripts/fork_build.sh
set -u
cd "$(dirname "$0")/.." || exit 1
cp -r patches/fight-trace/BozoEngine/. BozoEngine/
git apply --reverse --check patches/bozoengine-quit-button.patch 2>/dev/null || git apply patches/bozoengine-quit-button.patch
git apply --reverse --check patches/bozoengine-upscale-pack.patch 2>/dev/null || git apply --reverse --check patches/bozoengine-video-options.patch 2>/dev/null || git apply patches/bozoengine-video-options.patch
git apply --reverse --check patches/bozoengine-recolour.patch 2>/dev/null || git apply patches/bozoengine-recolour.patch
git apply --reverse --check patches/bozoengine-state-dump.patch 2>/dev/null || { git apply --reverse --check patches/bozoengine-determinism.patch 2>/dev/null || { git apply --reverse --check patches/bozoengine-measures.patch 2>/dev/null || git apply patches/bozoengine-measures.patch; git apply patches/bozoengine-determinism.patch; }; git apply patches/bozoengine-state-dump.patch; }
git apply --reverse --check patches/bozoengine-speed.patch 2>/dev/null || git apply patches/bozoengine-speed.patch
git apply --reverse --check patches/bozoengine-reverb.patch 2>/dev/null || git apply patches/bozoengine-reverb.patch
git apply --reverse --check patches/bozoengine-state-reference.patch 2>/dev/null || git apply patches/bozoengine-state-reference.patch
git apply --reverse --check patches/bozoengine-live-debug.patch 2>/dev/null || git apply patches/bozoengine-live-debug.patch
git apply --reverse --check patches/bozoengine-log-sink.patch 2>/dev/null || git apply patches/bozoengine-log-sink.patch
git apply --reverse --check patches/bozoengine-upscale-pack.patch 2>/dev/null || git apply patches/bozoengine-upscale-pack.patch
git apply --reverse --check patches/bozoengine-scratchpad.patch 2>/dev/null || git apply patches/bozoengine-scratchpad.patch
git apply --reverse --check patches/bozoengine-call-cache.patch 2>/dev/null || git apply patches/bozoengine-call-cache.patch
git apply --reverse --check patches/bozoengine-restrict.patch 2>/dev/null || git apply patches/bozoengine-restrict.patch
git show ce1d054:patches/bozoengine-low-latency.patch > /tmp/ll.patch && { git apply --reverse --check /tmp/ll.patch 2>/dev/null && git apply --reverse /tmp/ll.patch; true; }
git apply --reverse --check patches/bozoengine-press-latency.patch 2>/dev/null || git apply patches/bozoengine-press-latency.patch
git show e161004:patches/bozoengine-vsync-option.patch > /tmp/vs1.patch && { git apply --reverse --check /tmp/vs1.patch 2>/dev/null && git apply --reverse /tmp/vs1.patch; true; }
git apply --reverse --check patches/bozoengine-vsync-option.patch 2>/dev/null || git apply patches/bozoengine-vsync-option.patch
git apply --reverse --check patches/bozoengine-music-trace.patch 2>/dev/null || git apply patches/bozoengine-music-trace.patch
git apply --reverse --check patches/bozoengine-heap-end.patch 2>/dev/null || git apply patches/bozoengine-heap-end.patch
git show ec8646f:patches/bozoengine-memory-cards.patch > /tmp/mc1.patch && { git apply --reverse --check /tmp/mc1.patch 2>/dev/null && git apply --reverse /tmp/mc1.patch; true; }
git show bb9d6b0:patches/bozoengine-memory-cards.patch > /tmp/mc2.patch && { git apply --reverse --check /tmp/mc2.patch 2>/dev/null && git apply --reverse /tmp/mc2.patch; true; }
git apply --reverse --check patches/bozoengine-memory-cards.patch 2>/dev/null || git apply patches/bozoengine-memory-cards.patch
git apply --reverse --check patches/bozoengine-ram-dump.patch 2>/dev/null || git apply patches/bozoengine-ram-dump.patch
git apply --reverse --check patches/bozoengine-vblank-log.patch 2>/dev/null || git apply patches/bozoengine-vblank-log.patch
git apply --reverse --check patches/bozoengine-watch-poke.patch 2>/dev/null || git apply patches/bozoengine-watch-poke.patch
git apply --reverse --check patches/bozoengine-native-rand.patch 2>/dev/null || git apply patches/bozoengine-native-rand.patch
git apply --reverse --check patches/bozoengine-native-rand-poke.patch 2>/dev/null || git apply patches/bozoengine-native-rand-poke.patch
git apply --reverse --check patches/bozoengine-watch-frames.patch 2>/dev/null || git apply patches/bozoengine-watch-frames.patch
git apply --reverse --check patches/bozoengine-watch-ranges.patch 2>/dev/null || git apply patches/bozoengine-watch-ranges.patch
git apply --reverse --check patches/bozoengine-frame-alpha.patch 2>/dev/null || git apply patches/bozoengine-frame-alpha.patch
git show 05cddc1:patches/bozoengine-field-per-frame.patch > /tmp/fpf1.patch && { git apply --reverse --check /tmp/fpf1.patch 2>/dev/null && git apply --reverse /tmp/fpf1.patch; true; }
git show 16baf96:patches/bozoengine-field-per-frame.patch > /tmp/fpf2.patch && { git apply --reverse --check /tmp/fpf2.patch 2>/dev/null && git apply --reverse /tmp/fpf2.patch; true; }
git apply --reverse --check patches/bozoengine-field-per-frame.patch 2>/dev/null || git apply patches/bozoengine-field-per-frame.patch
ISO="/c/Users/harry/Desktop/SoulCalibur III Arcade Edition PS2 PAL v0.3.iso"
python scripts/sc3_build.py --kit C:/sc3/kit2 --disc "$ISO" --out C:/sc3/build-rae03
