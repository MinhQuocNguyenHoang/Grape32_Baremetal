# Kiến trúc Mini-BSP Bare-Metal — Grape32 Unleashed

## 1. Triết lý thiết kế
1. **100% Bare-Metal & Hand-Written Registers:** Không dùng ST HAL, không dùng ST LL, không dùng CMSIS headers hay bất kỳ framework nào. Toàn bộ struct thanh ghi, bitmask, vector table, startup code và linker script đều tự viết trực tiếp từ **RM0008**, **PM0056** và **DS5792**.
2. **C11 Freestanding (`-ffreestanding -nostdlib`):** Chỉ link `libgcc` (cho helper chia/nhân 64-bit nếu có). Không `malloc`, không `newlib`/`stdio` ẩn — tự kiểm soát 100% Flash, SRAM và Stack.
3. **Phẳng, gọn, thực chiến kiểu Mini-BSP:** Đặt file `.h` và `.c` cạnh nhau trong từng thư mục (`drivers/hal/`, `drivers/bsp/`, `core/`) thay vì tách tầng lồng sâu.
4. **Kiểm chứng trên phần cứng thật (Hardware-First Verification):**
   - Kiểm tra nhị phân (`.map`, `.lst`, `scripts/check_elf.py`).
   - Debug trực tiếp qua **J-Link GDB**, **HardFault register dump** và **UART Diagnostic Shell** (`md`/`mw`, `sysinfo`, `fault`).
   - Tự động hóa regression test trên board thật bằng **`tests/hil_python/` (`pytest + pyserial`)**.
   - Đối chiếu timing thực tế bằng **Logic Analyzer / Oscilloscope** (lưu ảnh chụp sóng tại `docs/captures/`).

---

## 2. Sơ đồ phân lớp Mini-BSP

```text
+-----------------------------------------------------------------------+
|  app/                                                                 |
|    - main.c, diag_shell/ (UART CLI: sysinfo, md, mw, fault, i2c, spi) |
+-----------------------------------+-----------------------------------+
                                    |
+-----------------------------------v-----------------------------------+
|  drivers/bsp/                                                         |
|    - board_pins.h, board.c                                            |
|    - led, rgb, button, buzzer, servo, dht11, sensors_analog           |
|    - ds1307, eeprom_24c, w25q32, mcp4921, sdcard, lcd1602, seg7       |
+-----------------------------------+-----------------------------------+
                                    |
+-----------------------------------v-----------------------------------+
|  drivers/hal/                        |  core/                         |
|    - rcc, afio, gpio, exti, tim      |    - status.h, mem.h/.c        |
|    - usart, dma, adc, i2c, spi       |    - fault.h/.c, assert.h      |
|    - rtc, iwdg, pwr, flash, usb      |    - time.h/.c, ringbuf, log   |
+-------------------+------------------+-------------------+------------+
                    |                                      |
+-------------------v--------------------------------------v------------+
|  drivers/reg/  (100% Hand-Written Register Structs, Header-Only)      |
|    - core_cm3.h, memory_map.h, stm32f103rc.h                          |
+-------------------+---------------------------------------------------+
                    |
+-------------------v---------------------------------------------------+
|  boot/                                                                |
|    - stm32f103rc.ld (Linker Script), startup.c (Vector Table & Reset) |
+-----------------------------------------------------------------------+
```

---

## 3. Quy tắc phụ thuộc & Coding Convention

### 3.1. Chiều `#include`
- `boot/` → chỉ include `<stdint.h>` (và `drivers/reg/` nếu cần).
- `drivers/reg/` → chỉ include chuẩn freestanding (`<stdint.h>`, `<stddef.h>`). Dùng `_Static_assert(offsetof(...))` để xác minh offset thanh ghi ngay lúc biên dịch.
- `core/` → chỉ include `drivers/reg/` (cho `SCB`/`SysTick`/`DWT`/`USART1` polling dump) và `<stdint.h>`, `<stddef.h>`, `<stdbool.h>`.
- `drivers/hal/` → chỉ include `drivers/reg/` và `core/`.
- `drivers/bsp/` → chỉ include `drivers/hal/` và `core/` (không chọc thẳng thanh ghi MCU trừ trường hợp đặc biệt có chú thích rõ).
- `app/` → gọi `drivers/bsp/`, `drivers/hal/`, `core/`.

### 3.2. Quy ước Low-Level bắt buộc
- **Mã lỗi thống nhất** trong `core/status.h` (`bsp_status_t`: `BSP_OK = 0`, `BSP_ERR_PARAM`, `BSP_ERR_TIMEOUT`, `BSP_ERR_BUSY`, `BSP_ERR_NACK`, `BSP_ERR_CRC`, `BSP_ERR_IO`, `BSP_ERR_UNSUPPORTED`).
- **Mọi vòng chờ phần cứng (`while (...)`) bắt buộc có timeout** (dựa trên `SysTick`/`DWT` hoặc counter) để không bao giờ treo cứng MCU khi rút cảm biến hay treo bus I2C/SPI.
- **Fault-safe logging:** `core/fault.c` và `BSP_ASSERT()` in log qua **USART1 polling trực tiếp** (không phụ thuộc interrupt hay DMA) để luôn xuất được stack frame kể cả khi hệ thống đã crash trong ISR.
- **Ghi thanh ghi có hiệu ứng phụ:** `GPIOx->BSRR` (atomic), `AFIO->MAPR` (shadow copy vì `SWJ_CFG` là write-only), chuỗi đọc `I2C->SR1`/`SR2` clear `ADDR`... luôn ghi chú rõ số mục trong **RM0008**.
- **Học theo chiều sâu:** Với `USART`, `ADC`, `SPI`, `I2C`, luôn hoàn thiện bản **Polling** ổn định trước, rồi nâng lên **Interrupt** và **DMA**.
