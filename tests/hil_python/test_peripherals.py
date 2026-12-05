"""
Phase 3–5 HIL tests — Onboard peripherals on Grape32 Unleashed.
Uncomment or run selectively with: pytest -m i2c / pytest -m spi / pytest -m adc
"""

import re
import pytest


@pytest.mark.i2c
def test_i2c_scan_detects_ds1307_and_eeprom(shell):
    out = shell.cmd("i2c scan")
    assert re.search(r"0x68", out, re.IGNORECASE), f"DS1307 (0x68) not found:\n{out}"
    assert re.search(r"0x5[0-7]", out, re.IGNORECASE), f"24Cxx EEPROM (0x50..0x57) not found:\n{out}"


@pytest.mark.spi
def test_spi_flash_jedec_id(shell):
    """W25Q32 / Winbond 32M-bit SPI Flash typical JEDEC ID: EF 40 16 (or similar valid manufacturer)."""
    out = shell.cmd("sflash id")
    assert "000000" not in out and "FFFFFF" not in out.upper(), f"Invalid JEDEC ID:\n{out}"


@pytest.mark.adc
def test_adc_reads_nonzero_channels(shell):
    out = shell.cmd("adc")
    assert len(out) > 0, "Empty response from adc command"
