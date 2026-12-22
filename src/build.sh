#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 2 ]]; then
    echo "Usage: $0 <input.s> <output.bin>" >&2
    exit 1
fi

FLAGS=(
    -Fbin       # output a raw binary, with no header
    -dotdir     # directives must start with a dot (.org, .macro, .byte)
    -wdc02      # enable the W65C02 instruction set
)

vasm6502_oldstyle "${FLAGS[@]}" -o "$2" "$1" 