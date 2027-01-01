#!/bin/bash
# SoulCaliburIII_Recomp's recipe for BozoEngine's docker-windows-build (<BozoEngine>/tools/docker-windows-build): the
# Windows game built on Linux in the engine's Windows build image. Run by the engine's inside.sh, never by hand; it
# gives BOZO_ENGINE_DIR, BOZO_SOURCE, BOZO_WORK, BOZO_OUT, BOZO_DISC, BOZO_JOBS, BOZO_HOST_TOOLS, BOZO_FFMPEG_ROOT,
# BOZO_FETCH_ARGS, BOZO_CMAKE_ARGS and MINGW_ROOT. The same configuration as scripts/sc3_build.py's (the player's
# build), by the port's cross route (cmake/mingw-cross.cmake):
#   $BOZO_WORK/disc    the disc's files the build reads (the boot ELF, ROOT.OLK, the three sound modules)
#   $BOZO_WORK/game    the game's build (CMake, Ninja): the generated code, the objects, the packs
#   $BOZO_OUT          the game folder: sc3.exe, sc3_symbols.txt, packs/, built_from.ini, built_dev.ini, sc3_build.json
set -euo pipefail

# ---- the disc's files the build reads (as sc3_build.py's extract): the boot ELF named by SYSTEM.CNF, ROOT.OLK and
# the three sound modules
DISC="$BOZO_WORK/disc"
mkdir -p "$DISC/IRX"
ELF=$(python3 - "$BOZO_DISC" "$DISC" "$BOZO_ENGINE_DIR" <<'PY'
import os, re, sys
iso, out, engine = sys.argv[1:4]
sys.path.insert(0, os.path.join(engine, 'tools', 'native_pack'))
import ps2_disc
disc = ps2_disc.Disc(iso)
try:
    entries = {e.path.replace('\\', '/').split(';')[0].upper(): e for e in disc.entries() if not e.is_dir}
    cnf = entries.get('SYSTEM.CNF')
    if cnf is None:
        raise SystemExit('the disc has no SYSTEM.CNF')
    text = b''.join(disc.image.read_extent(cnf.lba, cnf.size)).decode('ascii', 'replace')
    m = re.search(r'BOOT2\s*=\s*cdrom0:\\?([^;\s]+)', text)
    if not m:
        raise SystemExit('SYSTEM.CNF names no boot file')
    elf = m.group(1).upper()
    want = [elf, 'ROOT.OLK', 'IRX/CRI_ADXI.IRX', 'IRX/NUSOUND.IRX', 'IRX/SDRDRV.IRX']
    for rel in want:
        e = entries.get(rel)
        if e is None:
            raise SystemExit(f'not on the disc: {rel}')
        dest = os.path.join(out, rel)
        if os.path.isfile(dest) and os.path.getsize(dest) == e.size:
            continue
        with open(dest + '.part', 'wb') as f:
            for chunk in disc.image.read_extent(e.lba, e.size):
                f.write(chunk)
        os.replace(dest + '.part', dest)
        print(f'  {rel}: {e.size} bytes', file=sys.stderr)
finally:
    disc.close()
print(elf)
PY
)
echo "the disc: $(basename "$BOZO_DISC"), its boot file $ELF"

# ---- the game: sc3_build.py's configuration (the window, the native sound, the input assist, no console window)
# shellcheck disable=SC2086
cmake -S "$BOZO_SOURCE" -B "$BOZO_WORK/game" -G Ninja -DCMAKE_BUILD_TYPE=Release \
    --toolchain "$BOZO_SOURCE/cmake/mingw-cross.cmake" \
    -DBOZO_ENGINE_DIR="$BOZO_ENGINE_DIR" -DSC3_HOST_TOOLS="$BOZO_HOST_TOOLS" \
    -DSC3_WINDOW=ON -DSC3_NATIVE_SOUND=ON -DSC3_INPUT_ASSIST=ON \
    -DSC3_ELF="$DISC/$ELF" -DSC3_DISC_DIR="$DISC" -DSC3_IRX_DIR="$DISC/IRX" -DSC3_ISO= \
    -DBOZO_BUILD_TOOLS=OFF -DBUILD_TESTING=OFF -DSC3_GUI_SUBSYSTEM=ON \
    -DPython3_EXECUTABLE="$(command -v python3)" -DBOZO_FFMPEG_ROOT="$BOZO_FFMPEG_ROOT" \
    $BOZO_FETCH_ARGS $BOZO_CMAKE_ARGS > "$BOZO_WORK/game-configure.log" 2>&1 ||
    { tail -40 "$BOZO_WORK/game-configure.log"; exit 1; }
echo "the game and its packs ($BOZO_JOBS jobs)"
cmake --build "$BOZO_WORK/game" --target sc3 sc3_packs -j"$BOZO_JOBS" > "$BOZO_WORK/game-build.log" 2>&1 ||
    { grep -m20 -E "error|Error" "$BOZO_WORK/game-build.log"; tail -20 "$BOZO_WORK/game-build.log"; exit 1; }

# ---- the game folder: sc3.exe (debug information left out), the packs, the build's stamps
mkdir -p "$BOZO_OUT/packs"
"$MINGW_ROOT/bin/x86_64-w64-mingw32-strip" --strip-debug -o "$BOZO_OUT/sc3.exe.part" "$BOZO_WORK/game/sc3.exe"
mv "$BOZO_OUT/sc3.exe.part" "$BOZO_OUT/sc3.exe"
for p in sc3_textures.pack sc3_textures.keys sc3_meshes.pack sc3_meshes.leaves sc3_2d.pack sc3_2d.leaves sc3_2d_textures.pack; do
    if ! cmp -s "$BOZO_WORK/game/packs/$p" "$BOZO_OUT/packs/$p"; then cp -p "$BOZO_WORK/game/packs/$p" "$BOZO_OUT/packs/$p"; fi
done
# the symbol map the build used, beside the program (the game reads it there: bozo/sc3_main.h useSymbolMap), as
# sc3_build.py's stage puts it
map=$(sed -n 's/^SC3_SYMBOL_MAP:FILEPATH=//p' "$BOZO_WORK/game/CMakeCache.txt")
if [ -n "$map" ] && ! cmp -s "$map" "$BOZO_OUT/sc3_symbols.txt"; then cp -p "$map" "$BOZO_OUT/sc3_symbols.txt"; fi
for f in built_from.ini built_dev.ini; do
    printf '# The SoulCaliburIII_Recomp code this game folder was built from (docker-windows-build).\nversion = dev\ncommit = %s\nengine_commit = %s\n' \
        "${BOZO_SOURCE_COMMIT:-unknown}" "${BOZO_ENGINE_COMMIT:-unknown}" > "$BOZO_OUT/$f"
done
printf '{\n "built": "%s",\n "engine": "BozoEngine",\n "build_type": "Release",\n "debug_info": "no",\n "toolchain": "docker %s",\n "exe": "sc3.exe",\n "files": [\n  "sc3.exe"\n ]\n}' \
    "$(date '+%Y-%m-%d %H:%M:%S')" "$("$MINGW_ROOT/bin/x86_64-w64-mingw32-g++" --version | head -1)" > "$BOZO_OUT/sc3_build.json"
echo "built: $BOZO_OUT ($(du -h "$BOZO_OUT/sc3.exe" | cut -f1))"
