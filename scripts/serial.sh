#!/usr/bin/env bash
# Open UART1 VCP console (PB6/PB7 via onboard debugger USB J4)
set -euo pipefail

PORT="${1:-/dev/ttyACM0}"
BAUD="${2:-115200}"

if command -v picocom >/dev/null 2>&1; then
    exec picocom -b "$BAUD" --omap crcrlf --echo "$PORT"
elif command -v minicom >/dev/null 2>&1; then
    exec minicom -D "$PORT" -b "$BAUD"
else
    echo "Error: Install picocom or minicom (sudo apt install picocom)." >&2
    exit 1
fi
