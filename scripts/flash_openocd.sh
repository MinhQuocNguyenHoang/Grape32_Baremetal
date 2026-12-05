#!/usr/bin/env bash
# Fallback flash script using OpenOCD (if using ST-Link V2)
set -euo pipefail

ELF_FILE="${1:-build/debug/grape32_bsp.elf}"

if ! command -v openocd >/dev/null 2>&1; then
    echo "Error: openocd not found in PATH." >&2
    exit 1
fi

if [[ ! -f "$ELF_FILE" ]]; then
    echo "Error: ELF file not found: $ELF_FILE" >&2
    exit 1
fi

openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
    -c "program $(realpath "$ELF_FILE") verify reset exit"
