# Kiến trúc Firmware Bare-Metal (Grape32 Unleashed)

## 1. Triết lý thiết kế
1. **Zero-Dependency Bare-Metal:** Không dùng ST HAL, không dùng ST LL, không dùng CMSIS headers. Mọi địa chỉ thanh ghi, bitfield, vector table, startup code và linker script đều tự định nghĩa trực tiếp từ **RM0008**, **PM0056** và **DS5792**.
2. **C11 Freestanding (`-ffreestanding -nostdlib`):** Chỉ link `libgcc` (cho các phép chia/nhân 64-bit nếu cần). Không phụ thuộc `newlib`/`stdio` ẩn giấu dưới nền — tự viết `memcpy`/`memset`, ring buffer, `mini_printf` để kiểm soát 100% RAM/Flash/Stack.
3. **Phân lớp chặt chẽ (Strict Layering):** Tầng dưới tuyệt đối không `#include` tầng trên. Tầng ứng dụng & BSP không chọc trực tiếp vào thanh ghi thô của MCU.
4. **Học theo chiều sâu (Polling → Interrupt → DMA):** Với các giao tiếp quan trọng (UART, ADC, SPI, I2C), luôn viết phiên bản blocking/polling hoạt động ổn định trước, sau đó nâng cấp lên Interrupt và DMA.

---

## 2. Sơ đồ phân lớp (Layered Architecture)

```text
+-----------------------------------------------------------------------+
|  Layer 5: Targets (app/ & bootloader/)                                |
|    - app/: Unified Application + Interactive UART CLI/Shell           |
|    - bootloader/: Custom Bootloader (thiết kế chi tiết ở Phase 7)     |
+-----------------------------------+-----------------------------------+
                                    |
+-----------------------------------v-----------------------------------+
|  Layer 4: BSP & External Device Drivers (bsp/grape32_unleashed/)      |
|    - board_pins.h, board_init()                                       |
|    - led, rgb, button, buzzer, servo                                  |
|    - lcd1602, seg7, dht11, sensors_analog                             |
|    - ds1307, eeprom_24c, spi_flash, mcp4921, sdcard                   |
+-----------------------------------+-----------------------------------+
                                    |
+-----------------------------------v-----------------------------------+
|  Layer 3: MCU Peripheral Drivers (drivers/)   |  common/ (Portable)   |
|    - rcc, afio, gpio, exti, tim, dma          |  - ringbuf, crc32     |
|    - usart, adc, i2c, spi, flash, rtc         |  - mini_printf, log   |
|    - iwdg, pwr, usb                           |  - cli_parser, status |
+----------------------+------------------------+-----------------------+
                       |
+----------------------v------------------------------------------------+
|  Layer 2: SoC Register Map (soc/stm32f103rc/)                         |
|    - memory_map.h, stm32f103rc.h (peripheral structs & bit masks)     |
+----------------------+------------------------------------------------+
                       |
+----------------------v------------------------------------------------+
|  Layer 1: CPU Architecture (arch/cortex-m3/)                          |
|    - core_cm3.h (SCB, NVIC, SysTick, DWT, intrinsic asm wrappers)     |
|    - startup.c (Vector table, Reset_Handler, Fault handlers)          |
|    - linker/stm32f103rc_app.ld (& sau này bootloader.ld)              |
+-----------------------------------------------------------------------+
```

---

## 3. Quy tắc phụ thuộc & Thiết kế API

### 3.1. Quy tắc `#include`
- `arch/` → chỉ include chuẩn freestanding (`<stdint.h>`, `<stddef.h>`, `<stdbool.h>`).
- `soc/` → có thể include `arch/` (cho kiểu `volatile` / IRQ number).
- `common/` → **100% portable C11**, không include `arch/` hay `soc/` để biên dịch và chạy **Host Unit Test** trực tiếp bằng GCC trên Linux!
- `drivers/` → chỉ include `arch/`, `soc/`, `common/`.
- `bsp/` → chỉ include `drivers/`, `common/`.
- `app/` và `bootloader/` → dùng `bsp/`, `drivers/`, `common/`.

### 3.2. Quy ước mã lỗi & đặt tên
- Dùng enum thống nhất trong `common/include/status.h`:
  - `STATUS_OK = 0`
  - `STATUS_ERR_PARAM`, `STATUS_ERR_TIMEOUT`, `STATUS_ERR_BUSY`, `STATUS_ERR_NACK`, `STATUS_ERR_CRC`, `STATUS_ERR_IO`, `STATUS_ERR_UNSUPPORTED`
- Mọi thao tác chờ cờ phần cứng (`while (...)`) **bắt buộc có timeout** (dựa trên SysTick hoặc bộ đếm vòng lặp) để tránh treo cứng MCU.
- Đặt tên theo tiền tố module:
  - Driver MCU: `rcc_*`, `gpio_*`, `usart_*`, `spi_*`, `i2c_*`, `adc_*`, `tim_*`, `dma_*`, `flash_*`
  - BSP: `board_*`, `led_*`, `rgb_*`, `btn_*`, `lcd_*`, `seg7_*`, `dht11_*`, `ds1307_*`, `eeprom_*`, `w25q_*`, `mcp4921_*`, `sd_*`
- Kiểu dữ liệu rõ độ rộng (`uint8_t`, `uint16_t`, `uint32_t`, `int32_t`). Mọi thanh ghi phần cứng bắt buộc có `volatile` (`#define __IO volatile`).

### 3.3. Quy ước thanh ghi & Interrupt
- Ghi các thanh ghi có hiệu ứng phụ (như `GPIOx->BSRR` atomic set/reset, `AFIO->MAPR` có `SWJ_CFG` write-only, `I2C->SR1`/`SR2` clear flag sequence) phải được đóng gói trong driver kèm chú thích trỏ rõ mục của **RM0008**.
- Các ISR trong driver giữ thật ngắn gọn (đẩy dữ liệu vào `ringbuf_t` hoặc bật cờ), tránh xử lý nặng hay `printf` trong ngắt.

---

## 4. Chiến lược kiểm thử (Verification Strategy)

1. **Host Unit Tests với CppUTest + CppUMock (`firmware/tests/`):**
   - Biên dịch bằng `gcc`/`g++` native trên Linux (`cmake --preset host-test`), tách biệt hoàn toàn với firmware C11 freestanding trên STM32.
   - Test mọi logic thuần trong `common/` (`mem_utils`, `ringbuf`, `crc32`, `mini_printf`, `cli_parser`) và dùng **CppUMock** để mock tầng `drivers/` khi test logic `bsp/` (chia page EEPROM, BCD DS1307, debounce button, SD card parser) và state machine của `bootloader/`.
   - Mọi header C cần test trên host đều bọc `#ifdef __cplusplus extern "C" { ... } #endif`.
2. **Hardware-in-the-Loop qua UART CLI (`app/`):**
   - Từ Phase 2 trở đi, mỗi driver mới được gắn thêm một lệnh CLI trên USART1 (ví dụ: `led`, `rgb`, `adc`, `dht11`, `lcd`, `seg7`, `i2c scan`, `rtc`, `eeprom`, `flash id`, `dac tone`, `sd info`).
   - Gõ lệnh từ terminal (`picocom -b 115200 /dev/ttyACM0`) để kiểm chứng trực tiếp từng chức năng trên board thật.
3. **Kiểm tra nhị phân & bộ nhớ:**
   - Mọi bản build tự động sinh `.elf`, `.bin`, `.hex`, `.map`, `.lst` (disassembly) và in bảng `arm-none-eabi-size`.
   - Sau mỗi phase, kiểm tra `.map` & `.lst` để xác nhận vector table ở đúng `0x0800_0000`, `.data` có LMA ở Flash / VMA ở RAM, và kích thước RAM/Flash nằm trong giới hạn.
