"""
Phase 1 HIL tests — Core bring-up & Diagnostic Shell sanity checks.
Run after implementing USART1 + diag_shell (help, sysinfo, md, mw).
"""

import re
import pytest


@pytest.mark.bringup
def test_help_lists_core_commands(shell):
    out = shell.cmd("help")
    for expected in ("sysinfo", "md", "mw"):
        assert expected in out, f"Missing command {expected!r} in help output:\n{out}"


@pytest.mark.bringup
def test_sysinfo_reports_stm32f103rc_72mhz(shell):
    out = shell.cmd("sysinfo")
    assert "256" in out, f"Expected 256 KB Flash reported in sysinfo:\n{out}"
    assert "72" in out, f"Expected 72 MHz SYSCLK reported in sysinfo:\n{out}"


@pytest.mark.bringup
def test_md_vector_table_initial_msp(shell):
    """Word 0 at 0x08000000 must be initial MSP (0x2000C000 for 48 KB SRAM)."""
    out = shell.cmd("md 0x08000000 2")
    assert re.search(r"2000[cC]000", out), f"Unexpected initial MSP in vector table:\n{out}"
