#!/usr/bin/env bash
# Flash firmware to Grape32 Unleashed (STM32F103RCT6) via onboard SEGGER J-Link OB
set -euo pipefail

BIN_FILE="${1:-build/debug/grape32_bsp.bin}"
FLASH_ADDR="${2:-0x08000000}"

if ! command -v JLinkExe >/dev/null 2>&1; then
    echo "Error: JLinkExe not found in PATH. Install SEGGER J-Link Software Pack first." >&2
    exit 1
fi

if [[ ! -f "$BIN_FILE" ]]; then
    echo "Error: Binary file not found: $BIN_FILE" >&2
    exit 1
fi

TMP_CMD="$(mktemp)"
trap 'rm -f "$TMP_CMD"' EXIT

cat > "$TMP_CMD" <<EOF
si SWD
speed 4000
device STM32F103RC
r
h
loadbin $(realpath "$BIN_FILE"), ${FLASH_ADDR}
verifybin $(realpath "$BIN_FILE"), ${FLASH_ADDR}
r
g
qc
EOF

JLinkExe -NoGui 1 -ExitOnError 1 -CommandFile "$TMP_CMD"
