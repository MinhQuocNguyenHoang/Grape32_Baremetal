#!/usr/bin/env bash
# Flash .bin firmware to Grape32 Unleashed (STM32F103RCT6) via STM32CubeProgrammer (STM32_Programmer.sh)
# Usage:
#   ./scripts/flash_cubeprog.sh [bin_file] [flash_addr] [port]
# Examples:
#   ./scripts/flash_cubeprog.sh                                    # SWD (ST-Link), 0x08000000
#   ./scripts/flash_cubeprog.sh build/debug/grape32_bsp.bin 0x08000000 JLINK
#   ./scripts/flash_cubeprog.sh build/debug/grape32_bsp.bin 0x08000000 /dev/ttyACM0
set -euo pipefail

BIN_FILE="${1:-build/debug/grape32_bsp.bin}"
FLASH_ADDR="${2:-0x08000000}"
PORT="${3:-JLINK}"

find_cubeprog() {
    if [[ -n "${CUBEPROG_SH:-}" && -x "${CUBEPROG_SH}" ]]; then
        echo "${CUBEPROG_SH}"
        return 0
    fi
    if command -v STM32_Programmer.sh >/dev/null 2>&1; then
        command -v STM32_Programmer.sh
        return 0
    fi
    local candidates=(
        "$HOME/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/STM32_Programmer.sh"
        "/usr/local/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/STM32_Programmer.sh"
        "/opt/STMicroelectronics/STM32Cube/STM32CubeProgrammer/bin/STM32_Programmer.sh"
    )
    for path in "${candidates[@]}"; do
        if [[ -x "$path" ]]; then
            echo "$path"
            return 0
        fi
    done
    return 1
}

if ! CUBEPROG_BIN="$(find_cubeprog)"; then
    echo "Error: STM32_Programmer.sh not found. Install STM32CubeProgrammer or set CUBEPROG_SH." >&2
    exit 1
fi

if [[ ! -f "$BIN_FILE" ]]; then
    echo "Error: Binary file not found: $BIN_FILE (run 'make' first)." >&2
    exit 1
fi

if [[ "$PORT" == "JLINK" ]] && ! grep -qs 'idVendor.*1366' /etc/udev/rules.d/*.rules 2>/dev/null; then
    echo "Warning: No udev rule found for SEGGER J-Link (idVendor=1366)." >&2
    echo "         Run 'make setup-udev' once if connection fails." >&2
fi

# Note: STM32CubeProgrammer v2.23.0 crashes (SIGSEGV) on -rst with port=JLINK;
# -hardRst cleanly resets the MCU via NRST and exits with code 0.
if [[ "$PORT" == "JLINK" ]]; then
    RESET_FLAG="-hardRst"
else
    RESET_FLAG="-rst"
fi

exec "$CUBEPROG_BIN" -c "port=${PORT}" -w "$BIN_FILE" "$FLASH_ADDR" -v "$RESET_FLAG"

