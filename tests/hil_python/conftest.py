"""
Pytest fixtures for Hardware-in-the-Loop (HIL) testing on Grape32 Unleashed.

Usage:
    pytest --port /dev/ttyACM0 --baud 115200 -m bringup
"""

import time
import pytest
import serial


def pytest_addoption(parser: pytest.Parser) -> None:
    parser.addoption("--port", action="store", default="/dev/ttyACM0", help="Board VCP serial port")
    parser.addoption("--baud", action="store", type=int, default=115200, help="UART baud rate")
    parser.addoption("--prompt", action="store", default="grape32> ", help="Diag shell prompt string")


class BoardShell:
    """Thin pyserial wrapper to drive app/diag_shell/ over USART1 VCP."""

    def __init__(self, ser: serial.Serial, prompt: str) -> None:
        self.ser = ser
        self.prompt = prompt

    def sync(self, timeout: float = 2.0) -> None:
        """Flush stale bytes and send empty newline until prompt appears."""
        self.ser.reset_input_buffer()
        self.ser.write(b"\r\n")
        self._read_until_prompt(timeout=timeout)

    def cmd(self, command: str, timeout: float = 2.0) -> str:
        """Send one shell command and return output text (without echo or prompt)."""
        self.ser.reset_input_buffer()
        self.ser.write((command.strip() + "\r\n").encode("ascii"))
        raw = self._read_until_prompt(timeout=timeout)

        # Strip echoed command line if present
        lines = [line.rstrip("\r") for line in raw.splitlines()]
        if lines and lines[0].strip() == command.strip():
            lines = lines[1:]
        return "\n".join(lines).strip()

    def _read_until_prompt(self, timeout: float) -> str:
        deadline = time.monotonic() + timeout
        buf = bytearray()
        prompt_bytes = self.prompt.encode("ascii")

        while time.monotonic() < deadline:
            chunk = self.ser.read(self.ser.in_waiting or 1)
            if chunk:
                buf.extend(chunk)
                if buf.endswith(prompt_bytes):
                    return buf[: -len(prompt_bytes)].decode("ascii", errors="replace")

        decoded = buf.decode("ascii", errors="replace")
        raise TimeoutError(f"Timed out waiting for prompt {self.prompt!r}. Received:\n{decoded}")


@pytest.fixture(scope="session")
def shell(request: pytest.FixtureRequest):
    port = request.config.getoption("--port")
    baud = request.config.getoption("--baud")
    prompt = request.config.getoption("--prompt")

    ser = serial.Serial(port=port, baudrate=baud, timeout=0.1)
    try:
        board = BoardShell(ser, prompt=prompt)
        board.sync()
        yield board
    finally:
        ser.close()
