# Grape32 Unleashed — Bare-Metal Mini-BSP

Dự án tự xây dựng **Mini-BSP 100% bare-metal từ con số 0** cho board **Grape32 Unleashed (STM32F103RCT6)**: tự viết toàn bộ struct thanh ghi (`Zero-CMSIS`, `Zero-HAL`, `Zero-LL`), linker script, startup code, HardFault dump, driver ngoại vi mức thấp, **Diagnostic Shell** qua UART (đọc/ghi thanh ghi `md`/`mw`, kiểm tra ngoại vi) và kiểm thử tự động trên phần cứng thật (**HIL bằng `pytest + pyserial`**).

## Cấu trúc dự án

```text
Grape32_Baremetal/
├── boot/                   # Startup code (C), Vector Table, Linker Script (.ld)
├── drivers/
│   ├── reg/                # 100% tự viết struct thanh ghi & bitmask (core_cm3.h, memory_map.h, stm32f103rc.h)
│   ├── hal/                # Driver ngoại vi mức thấp: rcc, afio, gpio, exti, tim, usart, dma, adc, i2c, spi, flash, rtc
│   └── bsp/                # Ánh xạ chân & driver IC trên board: led, btn, rgb, w25q32, ds1307, at24c, sdcard, lcd, seg7
├── core/                   # status, mem (memcpy/memset), fault (HardFault dump), assert, ringbuf, log, time (SysTick/DWT)
├── app/
│   ├── main.c              # Entry point
│   └── diag_shell/         # UART Diagnostic CLI (sysinfo, md, mw, fault, gpio, i2c, spi, adc...)
├── tests/
│   └── hil_python/         # pytest + pyserial chạy test tự động trực tiếp trên board thật
├── scripts/                # flash_jlink.sh, debug_jlink.sh, flash_openocd.sh, serial.sh, check_elf.py
├── Makefile                # GNU Make build system trên Linux (arm-none-eabi-gcc)
├── docs/                   # HARDWARE_PINOUT.md, MEMORY_MAP.md, ARCHITECTURE.md, ROADMAP.md, captures/
└── hardware/               # Submodule tài liệu gốc Grapetech (Schematics, User Guide, Sample code)
```

## Tài liệu cốt lõi

1. [docs/HARDWARE_PINOUT.md](docs/HARDWARE_PINOUT.md) — Bảng chân đầy đủ, jumper/solder bridge, `AFIO->MAPR` và các **lỗi sai lệch trong schematic**.
2. [docs/MEMORY_MAP.md](docs/MEMORY_MAP.md) — Sơ đồ bộ nhớ Flash 256 KB / SRAM 48 KB, Vector Table và bố trí section của Linker Script.
3. [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) — Kiến trúc Mini-BSP, quy tắc code C11 freestanding và chiến lược kiểm thử HIL + Logic Analyzer.
4. [docs/ROADMAP.md](docs/ROADMAP.md) — Lộ trình 8 chặng (Phase 0 → Phase 7) sát thực tế board bring-up.
5. [docs/phases/PHASE_00_BRINGUP.md](docs/phases/PHASE_00_BRINGUP.md) — Spec chi tiết Phase 0 (Linker + Startup C + Register Structs + Blink LED).

## Cài đặt Toolchain trên Linux

### Ubuntu / Debian
```bash
sudo apt update
sudo apt install -y make gcc-arm-none-eabi binutils-arm-none-eabi gdb-multiarch openocd picocom
```

### SEGGER J-Link Software (cho mạch nạp J-Link OB trên board)
- Tải gói `.deb` / `.tgz` từ SEGGER (*J-Link Software and Documentation Pack for Linux*) để có `JLinkExe` và `JLinkGDBServerCLExe`.

### Python HIL Test Environment (từ Phase 1+)
```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r tests/hil_python/requirements.txt
```

## Quy trình Build, Verify, Flash & HIL Test

```bash
# 1. Build firmware (GNU Make, C11 freestanding, -nostdlib)
make
# (hoặc build tối ưu -O2: make release, xem full command: make V=1)

# 2. Kiểm tra nhanh ELF/BIN (.isr_vector @ 0x08000000, MSP = 0x2000C000, không lọt libc)
make check

# 3. Nạp lên Grape32 Unleashed qua J-Link OB
make flash

# (Dự phòng nếu dùng ST-Link V2)
make flash-openocd

# 4. Debug GDB với J-Link GDB Server
make debug

# 5. Mở UART Diagnostic Shell (USART1 VCP: PB6/PB7, 115200 8N1)
make serial PORT=/dev/ttyACM0 BAUD=115200

# 6. Chạy HIL tests tự động trên board thật (từ Phase 1+)
pytest tests/hil_python --port /dev/ttyACM0 -m bringup
```

## Tài liệu tham chiếu chính thức (ST & ARM)
- **RM0008:** *STM32F101xx/102xx/103xx/105xx/107xx Reference Manual*
- **DS5792:** *STM32F103xC/xD/xE Datasheet*
- **PM0056:** *STM32F10xxx Cortex-M3 Programming Manual* (SCB, NVIC, SysTick, Fault registers)
