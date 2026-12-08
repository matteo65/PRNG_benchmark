#!/bin/bash

# Compile all PRNGs in ./generators/ directory
# and put executable in ./bin/ directory

set -e

SRC_DIR="src"
BIN_DIR="bin"
SRC=$SRC_DIR"/prng_benchmark.c"

mkdir -p "$BIN_DIR"

for header in "$SRC_DIR"/generators/*.h; do
    # ase name of the header without the extension
    name=$(basename "$header" .h)

    # Removes the "prng_" prefix, if present
    exe_name=${name#prng_}

    echo "Compiling $exe_name..."

    gcc \
        -I./$SRC_DIR \
        -D_GNU_SOURCE \
        -O3 \
        -march=native \
        -fno-tree-vectorize \
        -fno-unroll-loops \
        "$SRC" \
        -include "$header" \
        -o "$BIN_DIR/$exe_name" \
        -lm
done

echo
echo "Done. Executables created in ./$BIN_DIR"
