#!/usr/bin/env python3
"""
Static binary sanity check for Grape32 Unleashed bare-metal ELF/BIN outputs.

Verifies:
  1. .isr_vector starts at 0x08000000
  2. Initial MSP (word 0 of .bin) == 0x2000C000 (top of 48 KB SRAM)
  3. Reset vector (word 1 of .bin) is inside Flash and has Thumb bit (bit 0 == 1)
  4. No accidental libc symbols (malloc, free, printf, _sbrk, __libc_init_array)
"""

import argparse
import struct
import subprocess
import sys
from pathlib import Path

EXPECTED_FLASH_ORIGIN = 0x08000000
EXPECTED_FLASH_END = 0x08040000
EXPECTED_MSP = 0x2000C000
FORBIDDEN_SYMBOLS = {"malloc", "free", "calloc", "realloc", "printf", "_sbrk", "__libc_init_array"}


def run_cmd(cmd: list[str]) -> str:
    res = subprocess.run(cmd, check=True, capture_output=True, text=True)
    return res.stdout


def main() -> int:
    parser = argparse.ArgumentParser(description="Verify bare-metal STM32F103RC ELF & BIN")
    parser.add_argument("--elf", type=Path, default=Path("build/debug/grape32_bsp.elf"))
    parser.add_argument("--bin", type=Path, default=Path("build/debug/grape32_bsp.bin"))
    args = parser.parse_args()

    errors: list[str] = []

    if not args.elf.is_file():
        print(f"ERROR: ELF not found: {args.elf}", file=sys.stderr)
        return 1
    if not args.bin.is_file():
        print(f"ERROR: BIN not found: {args.bin}", file=sys.stderr)
        return 1

    # 1. Check .isr_vector VMA via objdump -h
    sec_out = run_cmd(["arm-none-eabi-objdump", "-h", str(args.elf)])
    isr_found = False
    for line in sec_out.splitlines():
        parts = line.split()
        if len(parts) >= 4 and parts[1] == ".isr_vector":
            isr_found = True
            vma = int(parts[3], 16)
            if vma != EXPECTED_FLASH_ORIGIN:
                errors.append(f".isr_vector VMA is 0x{vma:08X}, expected 0x{EXPECTED_FLASH_ORIGIN:08X}")
            break
    if not isr_found:
        errors.append("Section .isr_vector not found in ELF (check KEEP(*(.isr_vector)) in linker script)")

    # 2. Check vector table words 0 & 1 in raw binary
    raw = args.bin.read_bytes()
    if len(raw) < 8:
        errors.append(f"Binary too small ({len(raw)} bytes)")
    else:
        msp, reset_vec = struct.unpack_from("<II", raw, 0)
        if msp != EXPECTED_MSP:
            errors.append(f"Initial MSP is 0x{msp:08X}, expected 0x{EXPECTED_MSP:08X}")
        if not (EXPECTED_FLASH_ORIGIN <= reset_vec < EXPECTED_FLASH_END):
            errors.append(f"Reset vector 0x{reset_vec:08X} outside Flash range")
        if (reset_vec & 1) == 0:
            errors.append(f"Reset vector 0x{reset_vec:08X} missing Thumb bit (bit 0 must be 1)")

    # 3. Check forbidden libc symbols
    nm_out = run_cmd(["arm-none-eabi-nm", "-g", str(args.elf)])
    found_forbidden = []
    for line in nm_out.splitlines():
        parts = line.split()
        if parts and parts[-1] in FORBIDDEN_SYMBOLS:
            found_forbidden.append(parts[-1])
    if found_forbidden:
        errors.append(f"Forbidden libc symbols linked: {', '.join(sorted(set(found_forbidden)))}")

    if errors:
        print("ELF CHECK FAILED:", file=sys.stderr)
        for err in errors:
            print(f"  - {err}", file=sys.stderr)
        return 1

    print(f"ELF CHECK PASSED: {args.elf} ({len(raw)} bytes, MSP=0x{EXPECTED_MSP:08X}, Reset=0x{reset_vec:08X})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
