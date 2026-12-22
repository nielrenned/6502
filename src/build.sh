#!/usr/bin/env bash
set -euo pipefail

usage() {
    echo "Usage: $0 [-I dir]... <input.asm> <output.bin>" >&2
    exit 1
}

FLAGS=(
    -Fbin               # output a raw binary, with no header
    -dotdir             # directives must start with a dot (.org, .macro, .byte)
    -wdc02              # enable the WDC 65C02 instruction set
    -ignore-mult-inc    # include each file only once
)

while getopts "I:" opt; do
    case "$opt" in
        I) FLAGS+=("-I$OPTARG") ;; # extra include search path
        *) usage ;;
    esac
done
shift $((OPTIND - 1)) # drop the parsed options

[[ $# -eq 2 ]] || usage

vasm6502_oldstyle "${FLAGS[@]}" -o "$2" "$1" 