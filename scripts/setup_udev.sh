#!/usr/bin/env bash
# One-time Linux udev setup for Grape32 Unleashed debug probes (SEGGER J-Link OB & ST-Link)
set -euo pipefail

RULE_FILE="/etc/udev/rules.d/99-grape32-probes.rules"

echo "Installing udev rules to ${RULE_FILE} (requires sudo)..."
sudo tee "${RULE_FILE}" >/dev/null <<'EOF'
# SEGGER J-Link / J-Link OB (Grape32 Unleashed onboard debugger)
SUBSYSTEM=="usb", ATTR{idVendor}=="1366", MODE="0666", GROUP="plugdev"

# STMicroelectronics ST-Link V2 / V2-1 / V3
SUBSYSTEM=="usb", ATTR{idVendor}=="0483", ATTR{idProduct}=="3748", MODE="0666", GROUP="plugdev"
SUBSYSTEM=="usb", ATTR{idVendor}=="0483", ATTR{idProduct}=="374b", MODE="0666", GROUP="plugdev"
SUBSYSTEM=="usb", ATTR{idVendor}=="0483", ATTR{idProduct}=="374e", MODE="0666", GROUP="plugdev"
SUBSYSTEM=="usb", ATTR{idVendor}=="0483", ATTR{idProduct}=="374f", MODE="0666", GROUP="plugdev"
EOF

sudo udevadm control --reload-rules
sudo udevadm trigger --subsystem-match=usb

echo "Done! If the board is already plugged in and flashing still fails, unplug and replug the USB cable once."

