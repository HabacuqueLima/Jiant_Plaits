#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
# Felucca in the browser: the firmware's sources as the host tests build them (web/emu/felucca_web.c), compiled
# to WebAssembly with Emscripten, plus the page. After X0X's web/emu/build.sh (charlesvestal/fm1-x0x, GPL-3.0).
#   web/emu/build.sh   ->  build/emu/{index.html, devices.html, worklet.js, felucca.wasm, felucca_hp.wasm, fonts/}
# felucca_hp.wasm: the big CPUs' build (web/emu/felucca_hp.c: ports/core with FELUCCA_HOST_POWER, the sample engines,
# the slots, the recorder) for devices.html's MPC Sample panel; its memory grows with the samples loaded (2 GiB at most).
# Run after one ./build.sh (build/gen: the tables, the fonts, the CC0 samples).
# -ffp-contract=off: no fused multiply-adds, as the host build. EMU_OPT replaces -O2, EMU_CFLAGS adds flags
# (EMU_CFLAGS=-msimd128: let the compiler vectorise; every browser with AudioWorklet has wasm SIMD).
# The page shows the version (FELUCCA_VERSION) marked "(preview)" before its release; EMU_PREVIEW=0 drops the mark.
set -e
cd "$(dirname "$0")/../.."
[ -f build/gen/felucca_tables.h ] || { echo "emu: run ./build.sh once first (build/gen)"; exit 1; }
command -v emcc >/dev/null 2>&1 || { echo "emu: no emcc (Emscripten)"; exit 1; }
VERSION=$(sed -n 's/^#define FELUCCA_VERSION "\([^"]*\)".*/\1/p' firmware/src/felucca.c)
mkdir -p build/emu/fonts
# (PLAITS) the PLAITS engine's C++ (firmware/plaits, Plaits' 24 models) as objects, linked into felucca.wasm; EMU_PLAITS=0 leaves it out
EMU_PLAITS="${EMU_PLAITS:-1}"
PLAITS_OBJS=""
PLAITS_FLAGS=""
plaits_objs() {
    mkdir -p build/emu/plaits
    rm -f build/emu/plaits/*.o
    for src in $(find firmware/plaits/upstream -name '*.cc' -type f | sort) firmware/plaits/plaits_c_api.cc; do
        obj="build/emu/plaits/$(printf '%s' "${src#firmware/plaits/}" | tr '/' '_').o"
        em++ ${EMU_OPT:--O2} -std=c++14 -DTEST -DFM1_PLAITS_COLD_INIT_SIZE=0 -ffp-contract=off -fno-exceptions -fno-rtti \
            -fno-threadsafe-statics -w ${EMU_CFLAGS:-} -Dstmlib=plaits_stmlib -Ifirmware/plaits -Ifirmware/plaits/upstream \
            -c "$src" -o "$obj" &
    done
    wait
    PLAITS_OBJS=$(ls build/emu/plaits/*.o)
    PLAITS_FLAGS="-DFELUCCA_PLAITS=1 -DFM1_PLAITS_COLD_INIT_SIZE=0 -Ifirmware"
}
hp() {
    # shellcheck disable=SC2086
    emcc ${EMU_OPT:--O2} -ffp-contract=off -std=gnu99 -w ${EMU_CFLAGS:-} \
        "-DFELUCCA_VERSION=\"$VERSION\"" -Ibuild/gen -Ifirmware/src \
        --no-entry -sSTANDALONE_WASM -sSTACK_SIZE=1048576 -sINITIAL_MEMORY=67108864 -sALLOW_MEMORY_GROWTH=1 \
        -sMAXIMUM_MEMORY=2147483648 -sFILESYSTEM=0 \
        -o build/emu/felucca_hp.wasm web/emu/felucca_hp.c
}
# EMU_ONLY=hp: felucca_hp.wasm alone (the site's workflow: devices.html and its wasm from this tree beside a pinned
# felucca.wasm, .github/workflows/emulator.yml)
if [ "${EMU_ONLY:-}" = hp ]; then
    hp
    echo "emu: build/emu/felucca_hp.wasm ($(wc -c < build/emu/felucca_hp.wasm | tr -d ' ') B, $VERSION)"
    exit 0
fi
[ "$EMU_PLAITS" = 1 ] && plaits_objs
# shellcheck disable=SC2086
if [ -n "$PLAITS_OBJS" ]; then       # felucca_web.c as C (emcc -c), then em++ links it with the C++ objects (libc++)
    emcc ${EMU_OPT:--O2} -ffp-contract=off -std=gnu99 -w ${EMU_CFLAGS:-} \
        "-DFELUCCA_VERSION=\"$VERSION\"" -Ibuild/gen -Ifirmware/src $PLAITS_FLAGS -DFELUCCA_WEB_EDITOR=1 \
        -c web/emu/felucca_web.c -o build/emu/felucca_web.o
    em++ ${EMU_OPT:--O2} -w ${EMU_CFLAGS:-} \
        --no-entry -sSTANDALONE_WASM -sSTACK_SIZE=1048576 -sINITIAL_MEMORY=33554432 -sFILESYSTEM=0 \
        build/emu/felucca_web.o $PLAITS_OBJS -o build/emu/felucca.wasm
    rm -f build/emu/felucca_web.o
else
    emcc ${EMU_OPT:--O2} -ffp-contract=off -std=gnu99 -w ${EMU_CFLAGS:-} \
        "-DFELUCCA_VERSION=\"$VERSION\"" -Ibuild/gen -Ifirmware/src \
        --no-entry -sSTANDALONE_WASM -sSTACK_SIZE=1048576 -sINITIAL_MEMORY=33554432 -sFILESYSTEM=0 -DFELUCCA_WEB_EDITOR=1 \
        -o build/emu/felucca.wasm web/emu/felucca_web.c
fi
hp
[ "${EMU_PREVIEW:-1}" = 0 ] && PREVIEW='' || PREVIEW=' (preview)'
sed -e "s/@VERSION@/$VERSION/g" -e "s/@PREVIEW@/$PREVIEW/g" web/emu/index.html > build/emu/index.html
cp web/emu/devices.html web/emu/worklet.js web/emu/stems.js web/emu/transfer.js web/emu/transfer-ui.js web/emu/pm.js web/emu/pm-fm.js web/emu/pm-ui.js web/fm1backup.js build/emu/
cp web/emu/fonts/DotGothic16-subset.woff web/emu/fonts/OFL.txt build/emu/fonts/
echo "emu: build/emu ($(wc -c < build/emu/felucca.wasm | tr -d ' ') B wasm, $(wc -c < build/emu/felucca_hp.wasm | tr -d ' ') B felucca_hp.wasm, $VERSION)"
