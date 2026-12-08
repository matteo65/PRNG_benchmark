#!/bin/bash

# Run all PRNGs of ./bin/ directory and print
# output on stdout. Repeat execution until the
# quality is EXCELLENT or GOOD before print result
# Repeat at least 10 times

set -e

shopt -s nullglob

BIN_DIR="bin"
MAX_RETRIES=10

for benchmark in "$BIN_DIR"/*; do

    [ -x "$benchmark" ] || continue

    for ((attempt=1; attempt<=MAX_RETRIES; attempt++)); do

        output=$("$benchmark" start quiet)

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

done
