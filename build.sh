#!/bin/bash

# Compile all PRNGs in ./generators/ directory
# and put executable in ./bin/ directory

set -e

SRC_DIR="src"
BIN_DIR="bin"
SRC=$SRC_DIR"/prng_benchmark.c"

mkdir -p "$BIN_DIR"

for header in "$SRC_DIR"/generators/*.h; do
    # Nome base dell'header senza estensione
    name=$(basename "$header" .h)

    # Rimuove il prefisso "prng_" se presente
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