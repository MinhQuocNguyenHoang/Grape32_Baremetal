#!/usr/bin/env bash
# Start SEGGER J-Link GDB Server and attach GDB to STM32F103RCT6
set -euo pipefail

ELF_FILE="${1:-build/debug/grape32_bsp.elf}"
GDB_PORT="${GDB_PORT:-2331}"

GDB_BIN=""
if command -v arm-none-eabi-gdb >/dev/null 2>&1; then
    GDB_BIN="arm-none-eabi-gdb"
elif command -v gdb-multiarch >/dev/null 2>&1; then
    GDB_BIN="gdb-multiarch"
else
    echo "Error: Neither arm-none-eabi-gdb nor gdb-multiarch found in PATH." >&2
    exit 1
fi

if ! command -v JLinkGDBServerCLExe >/dev/null 2>&1; then
    echo "Error: JLinkGDBServerCLExe not found in PATH." >&2
    exit 1
fi

if [[ ! -f "$ELF_FILE" ]]; then
    echo "Error: ELF file not found: $ELF_FILE" >&2
    exit 1
fi

JLinkGDBServerCLExe -select USB -device STM32F103RC -if SWD -speed 4000 \
    -port "$GDB_PORT" -nogui -nohalt >/tmp/jlink_gdbserver.log 2>&1 &
SERVER_PID=$!
trap 'kill "$SERVER_PID" 2>/dev/null || true' EXIT

sleep 1

"$GDB_BIN" "$ELF_FILE" \
    -ex "target extended-remote localhost:${GDB_PORT}" \
    -ex "monitor reset halt" \
    -ex "load" \
    -ex "monitor reset halt" \
    -ex "b main"
