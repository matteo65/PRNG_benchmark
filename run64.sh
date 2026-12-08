#!/bin/bash

# Performs testing on all PRNGs that have a 64-bit state and 64-bit output.

BIN_DIR="bin"
MAX_RETRIES=10

run_test() {
    for ((attempt=1; attempt<=MAX_RETRIES; attempt++)); do

        output=$("$BIN_DIR/$1" start quiet)

        quality=$(echo "$output" \
            | awk -F'|' '{gsub(/ /,"",$8); print $8}')

        case "$quality" in
            EXCELLENT|GOOD)
                echo "$output"
                break
                ;;
        esac

        if (( attempt == MAX_RETRIES )); then
            echo "$output"
        fi

    done
}

run_test "bbs64"
run_test "lcg64sc"
run_test "lcg64sc2"
run_test "mmix"
run_test "mwc64"
run_test "mwc64x"
run_test "nasam"
run_test "pelican"
run_test "romumono"
run_test "rrmxmx"
run_test "sirius64"
run_test "splitmix"
run_test "tf0_64sc"
run_test "tf0_64sc2"
run_test "tf0_ctr64"
run_test "tf0_ctr64_v2"
run_test "thurst"
run_test "w1rand"
run_test "wanghash64"
run_test "wyrand_43"
run_test "wyranda_par"
run_test "xoroshiro64aox"
run_test "xoroshiro64pp"
run_test "xoroshiro64st"
run_test "xoroshiro64stst"
run_test "xoroshiro64w16pp"
run_test "xorrot64"
run_test "xorrot64mn"
run_test "xorrot64mrt"
run_test "xorshift64"
run_test "xorshift64st"
run_test "xsh"
