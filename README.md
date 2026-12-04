# Grape32 Unleashed — 100% Bare-Metal Firmware Practice Workspace

Dự án luyện tập tự xây dựng toàn bộ firmware **100% bare-metal từ con số 0** (Zero-CMSIS, Zero-HAL, Zero-LL) cho devkit **Grape32 Unleashed (STM32F103RCT6)**: từ linker script, startup code bằng C thuần, register map (RM0008 / PM0056), toàn bộ driver ngoại vi & thiết bị trên board, ứng dụng UART CLI/Shell, cho đến custom Bootloader và USB Device.

## Cấu trúc Workspace

```text
Grape32_Baremetal/
├── hardware/       # Tài liệu gốc của Grapetech (Schematics, User Guide, Sample_code tham chiếu)
├── docs/           # Thiết kế kiến trúc, Pinout đối chiếu schematic, Roadmap & Spec từng phase
└── firmware/       # Git repo chính cho code bare-metal bạn tự viết
```

## Tài liệu cốt lõi

1. [docs/HARDWARE_PINOUT.md](docs/HARDWARE_PINOUT.md) — Bảng chân đầy đủ, jumper/solder bridge, cấu hình AFIO remap và các **lỗi sai lệch trong schematic** cần tránh.
2. [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) — Kiến trúc phân lớp, quy tắc phụ thuộc, quy ước C11 freestanding và chiến lược kiểm thử.
3. [docs/ROADMAP.md](docs/ROADMAP.md) — Lộ trình 9 chặng (Phase 0 → Phase 8) kèm tiêu chí nghiệm thu trên phần cứng thật.
4. [docs/phases/PHASE_00_BRINGUP.md](docs/phases/PHASE_00_BRINGUP.md) — Đặc tả chi tiết cho bài khởi động đầu tiên (Linker + Startup C + Blink LED).

## Cài đặt Toolchain trên Linux

Hiện máy đã có sẵn `cmake`, `ninja`, `make`. Cần cài thêm trình biên dịch ARM GCC, GDB và công cụ nạp J-Link (hoặc OpenOCD dự phòng):

### Ubuntu / Debian
```bash
sudo apt update
sudo apt install -y gcc-arm-none-eabi binutils-arm-none-eabi gdb-multiarch openocd picocom g++ cpputest
```
*(Gói `g++ cpputest` dùng cho Host Unit Tests bằng CppUTest + CppUMock; nếu không cài qua `apt`, CMake sẽ tự kéo CppUTest qua `FetchContent`.)*

### SEGGER J-Link Software (cho mạch nạp J-Link OB trên board)
- Tải gói `.deb` / `.tgz` từ trang chủ SEGGER (*J-Link Software and Documentation Pack for Linux*) để có `JLinkExe` và `JLinkGDBServerCLExe`.
- Kiểm tra cài đặt:
  ```bash
  arm-none-eabi-gcc --version
  JLinkExe -? | head -n 5
  ```

## Quy trình Build, Flash & Test

Mọi lệnh chạy trong thư mục `firmware/`:

```bash
cd firmware

# 1. Build firmware cho STM32F103RCT6 (CMake + Ninja)
cmake --preset stm32-debug
cmake --build --preset stm32-debug

# 2. Nạp firmware qua SEGGER J-Link OB
./scripts/flash_jlink.sh build/stm32-debug/app.bin 0x08000000

# (Dự phòng nếu mạch nạp đang chạy ST-Link V2)
./scripts/flash_openocd.sh build/stm32-debug/app.elf

# 3. Debug GDB với J-Link GDB Server
./scripts/debug_jlink.sh build/stm32-debug/app.elf

# 4. Chạy Host Unit Tests (test logic thuần trên PC, không cần board)
cmake --preset host-test
cmake --build --preset host-test
ctest --preset host-test --output-on-failure
```

## Tài liệu tham chiếu chính thức từ ST & ARM (nên tải về máy)
- **RM0008:** *STM32F101xx, STM32F102xx, STM32F103xx, STM32F105xx and STM32F107xx advanced Arm-based 32-bit MCUs Reference Manual*
- **DS5792:** *STM32F103xC, STM32F103xD, STM32F103xE Datasheet*
- **PM0056:** *STM32F10xxx/20xxx/21xxx/L1xxxx Cortex-M3 programming manual* (SCB, NVIC, SysTick, Core registers)
