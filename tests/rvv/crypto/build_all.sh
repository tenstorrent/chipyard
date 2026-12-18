#!/bin/bash
# Build all crypto ELFs (host riscv gcc 13.2) into ./elf. Usage: build_all.sh [outdir]
set -e
cd "$(dirname "$0")"
OUT=${1:-elf}
mkdir -p "$OUT" /localdev/$(whoami)/TMPDIR
export TMPDIR=/localdev/$(whoami)/TMPDIR
make OUT="$OUT" "${@:2}"
ls -l "$OUT"/*.elf
