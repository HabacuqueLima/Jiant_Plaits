#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Plaits (firmware/plaits, the C++ sources of the PLAITS engine) as objects for the host tests:
#   tools/build_plaits_host.sh   ->  build/host/plaits/*.o
# Link them into a test built with -DFELUCCA_PLAITS=1 (see tests/plaits_test.c). CXX overrides the compiler.
# -DFM1_PLAITS_COLD_INIT_SIZE=0: no minsize attribute (gcc has none). -ffp-contract=off: no fused multiply-adds.
set -e
cd "$(dirname "$0")/.."
CXX="${CXX:-$(command -v clang++ || echo c++)}"
OUT=build/host/plaits
mkdir -p "$OUT"
rm -f "$OUT"/*.o
JOBS=""
for src in $(find firmware/plaits/upstream -name '*.cc' -type f | sort) firmware/plaits/plaits_c_api.cc; do
    obj="$OUT/$(printf '%s' "${src#firmware/plaits/}" | tr '/' '_').o"
    "$CXX" -std=c++14 -O2 -DTEST -DFM1_PLAITS_COLD_INIT_SIZE=0 -ffp-contract=off -fno-exceptions -fno-rtti \
        -fno-threadsafe-statics -Dstmlib=plaits_stmlib -Ifirmware/plaits -Ifirmware/plaits/upstream \
        -c "$src" -o "$obj" &
    JOBS="$JOBS $!"
done
for j in $JOBS; do wait "$j"; done
echo "plaits: $(ls "$OUT"/*.o | wc -l) objects in $OUT"
