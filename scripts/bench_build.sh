#!/bin/bash
# The comparison bench's build of the port (the bench branch: the official version, our open pull requests and the
# bench's options), on the VM (MSYS2): the engine's bench branch (the official engine, our open engine pull requests
# and the bench's engine options) checked out in C:/sc3/bench-engine, then the game built against it into
# C:/sc3/build-bench. The player's own build (rae-support, C:/sc3/build-rae03) is left alone.
set -eu
cd "$(dirname "$0")/.."
ENGINE=/c/sc3/bench-engine
test -d "$ENGINE/.git" || git clone -q https://github.com/RogerBytes/BozoEngine "$ENGINE"
git -C "$ENGINE" fetch -q origin bench
git -C "$ENGINE" checkout -qf FETCH_HEAD
ISO="/c/Users/harry/Desktop/SoulCalibur III Arcade Edition PS2 PAL v0.3.iso"
python scripts/sc3_build.py --kit C:/sc3/kit2 --disc "$ISO" --out C:/sc3/build-bench --engine C:/sc3/bench-engine --bench
