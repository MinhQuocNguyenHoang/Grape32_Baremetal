# Lộ trình xây dựng Mini-BSP Bare-Metal — Grape32 Unleashed

Lộ trình tập trung thẳng vào kỹ năng **low-level firmware / board bring-up / mini-BSP**: đưa **Clock + Fault Dump + UART Diagnostic Shell (`md`/`mw`/`sysinfo`)** lên sớm ngay từ Phase 1 để dùng chính nó làm công cụ debug và chạy **HIL Python (`pytest + pyserial`)** xuyên suốt các phase sau.

---

## Phase 0: Bring-up từ con số 0 (`boot/` + `drivers/reg/` + Blink)
- **Trọng tâm:** Hiểu trọn vẹn chuỗi phần cứng từ lúc cấp nguồn → nạp MSP & Reset Vector → `Reset_Handler` (copy `.data`, zero `.bss`) → `main()` → ghi trực tiếp thanh ghi bật LED.
- **Tài liệu:** [docs/phases/PHASE_00_BRINGUP.md](phases/PHASE_00_BRINGUP.md), [docs/MEMORY_MAP.md](MEMORY_MAP.md), RM0008 Ch.3/7/9, PM0056 Ch.2.
- **Tự viết:**
  - `boot/stm32f103rc.ld`
  - `boot/startup.c`
  - `drivers/reg/core_cm3.h`, `drivers/reg/memory_map.h`, `drivers/reg/stm32f103rc.h` (bắt đầu với `RCC`, `GPIOB`)
  - `app/main.c` (chớp tắt 4 LED `PB12..PB15` ở 8 MHz HSI mặc định + biến kiểm chứng `.data`/`.bss`)
- **Nghiệm thu:** Build sạch với `-Werror`; `./scripts/check_elf.py` PASS; nạp J-Link OB thấy 4 LED nháy tuần tự; kiểm tra `g_test_data` & `g_test_bss` đúng trong GDB.

---

## Phase 1: Clock 72 MHz, Core/Fault Dump, USART1 & Diagnostic Shell
- **Trọng tâm:** Dựng xong toàn bộ nền tảng chuẩn đoán phần cứng: cây clock 72 MHz (Flash 2WS!), `SysTick` 1 ms + `DWT_CYCCNT` đo timing chính xác từng chu kỳ, `AFIO` shadow `MAPR` (`SWJ_CFG=010`), **HardFault/BusFault/UsageFault stack frame dump**, và **UART Diagnostic Shell** kiểu U-Boot.
- **Tài liệu:** RM0008 Ch.3.3.3, Ch.7, Ch.9, Ch.27, Ch.30; PM0056 Ch.2.3.7 & Ch.4.
- **Tự viết:**
  - Hoàn thiện `drivers/reg/core_cm3.h` (`SCB`, `NVIC`, `SysTick`, `DWT`) & bổ sung `FLASH`, `AFIO`, `GPIOA..D`, `USART1` trong `stm32f103rc.h`
  - `drivers/hal/`: `rcc`, `afio`, `gpio`, `usart` (`USART1` remap `PB6/PB7`, 115200 8N1 — polling TX cho fault/assert + RX IRQ vào ring buffer)
  - `core/`: `time` (`delay_ms`, `delay_us` bằng `DWT`), `ringbuf`, `log` (`mini_printf`), `fault` (naked asm chọn MSP/PSP + dump `R0..R3,R12,LR,PC,xPSR,CFSR,HFSR,MMFAR,BFAR`), `assert`
  - `drivers/bsp/`: `board_pins.h`, `board.c`, `led.c`
  - `app/diag_shell/`: `help`, `sysinfo` (CPUID, Flash size, 96-bit UID, clock tree, reset cause `RCC->CSR`), `md`, `mw`, `fault <div0|badaddr|undef>`, `led`
- **Nghiệm thu:**
  - Chạy `pytest tests/hil_python -m bringup` PASS 100% trên board thật!
  - Gõ `fault div0` / `fault badaddr` in ra đúng địa chỉ `PC` gây lỗi + cờ `CFSR` khớp với `grape32_bsp.lst`.
  - Đo `delay_ms(1)` bằng `DWT->CYCCNT` đạt ~72,000 cycles.

---

## Phase 2: EXTI, Timers, PWM & DMA1
- **Trọng tâm:** Làm chủ ngắt ngoài (`EXTI` + debounce), General/Advanced Timers (`TIM1->BDTR.MOE`!), PWM điều chế và **DMA1** chuyển dữ liệu không cần CPU.
- **Tài liệu:** RM0008 Ch.10 (EXTI), Ch.13 (DMA), Ch.14 (TIM1), Ch.15 (TIM2–5).
- **Tự viết:**
  - `drivers/hal/`: `exti`, `tim` (base timer + PWM), `dma` (nâng cấp `USART1 TX` sang DMA)
  - `drivers/bsp/`: `button` (`PA0`, `PB1`, `PB2`), `rgb` (`PA15/PB3/PB10` Active LOW qua `TIM2` full remap), `buzzer` (`PA10` `TIM1_CH3`), `servo` (`PA8` `TIM1_CH1` 50 Hz)
  - Lệnh diag: `gpio`, `rgb`, `pwm`
- **Nghiệm thu:** Nút nhấn EXTI phản hồi mượt không dội; chụp sóng PWM `TIM1`/`TIM2` bằng Logic Analyzer/Oscilloscope khớp tần số & duty cycle (lưu ảnh vào `docs/captures/`).

---

## Phase 3: ADC1 Multi-Channel DMA & Cảm biến (`LM35`, `VR2`, `CDS1`, `DHT11`)
- **Trọng tâm:** Calibration ADC1, Scan + Circular DMA trên nhiều kênh + `Vrefint`/Internal Temp, và bit-banging 1-wire chuẩn từng micro-giây bằng `DWT`.
- **Tài liệu:** RM0008 Ch.11 (ADC), Ch.13 (DMA).
- **Tự viết:**
  - `drivers/hal/adc.h/.c` (`IN1/PA1`, `IN2/PA2`, `IN3/PA3` — lưu ý errata schematic ghi nhầm IN8!, `Vrefint`)
  - `drivers/bsp/`: `sensors_analog`, `dht11` (`PB0`, timeout chống treo, verify checksum 8-bit)
  - Lệnh diag: `adc`, `dht11` + mở rộng `tests/hil_python/test_peripherals.py` (`-m adc`)
- **Nghiệm thu:** `pytest -m adc` PASS; đọc `LM35`/`VR2`/`CDS1` qua DMA ổn định; đọc `DHT11` checksum khớp 100%, chụp timing 1-wire lưu vào `docs/captures/`.

---

## Phase 4: Bus I2C1 (`DS1307`, `24Cxx EEPROM`), RTC nội, IWDG & PWR
- **Trọng tâm:** Chinh phục ngoại vi khó nhất nhì của STM32F1 (`I2C1` state machine: EV5/EV6/EV7/EV8, bit `POS` khi đọc 2 byte, timeout & **bus recovery 9 xung SCL** khi SDA bị kẹt LOW), LSE 32.768 kHz + Backup Domain và Independent Watchdog.
- **Tài liệu:** RM0008 Ch.5 (PWR), Ch.6 (BKP), Ch.18 (RTC), Ch.19 (IWDG), Ch.26 (I2C).
- **Tự viết:**
  - `drivers/hal/`: `i2c` (`PB8/PB9` remap, 100 kHz, đọc 1/2/N byte + bus recovery), `rtc`, `iwdg`, `pwr` (Sleep/Stop)
  - `drivers/bsp/`: `ds1307` (BCD), `eeprom_24c` (page boundary split + ACK polling)
  - Lệnh diag: `i2c scan/rd/wr`, `rtc`, `ds1307`, `eeprom`, `iwdg`
- **Nghiệm thu:** `pytest -m i2c` PASS; ghi/đọc EEPROM vượt ranh giới page không mất dữ liệu; rút nguồn chính (giữ pin coin-cell) RTC/DS1307 vẫn chạy; chụp giao dịch I2C lưu vào `docs/captures/`.

---

## Phase 5: Bus SPI1 (`W25Q32`, `MCP4921`, `MicroSD`) & Bus Display (`PC0..PC11`)
- **Trọng tâm:** Quản lý nhiều thiết bị chia sẻ 1 bus SPI (`PA5/PA6/PA7`) với CS & prescaler độc lập (Polling + DMA), quản lý xung đột phần cứng trên bus dùng chung `PC0..PC11` (LCD 16x2 vs 7-Seg qua `JP1`).
- **Tài liệu:** RM0008 Ch.25 (SPI), Datasheet W25Q32 / MCP4921 / SD Physical Layer (SPI mode) / HD44780.
- **Tự viết:**
  - `drivers/hal/spi.h/.c` (multi-device config, polling + DMA)
  - `drivers/bsp/`:
    - `w25q32` (`PB5` CS — JEDEC ID, Sector Erase 4 KB, Page Program 256 B, Busy polling)
    - `mcp4921` (`PB4` CS — DAC 12-bit phát DC & sóng sin qua LUT + Timer ra jack 3.5mm)
    - `sdcard` (`PA4` CS, `PB11` CD — `CMD0/CMD8/ACMD41/CMD58`, đọc/ghi block 512 B `CMD17/CMD24`)
    - `seg7` & `lcd1602` (bus sharing `PC0..PC11`, `PA9` `TIM1_CH2` contrast PWM — optional tùy chọn theo jumper `JP1`)
  - Lệnh diag: `sflash`, `dac`, `sd`, `seg7`, `lcd`
- **Nghiệm thu:** `pytest -m spi` PASS; đọc đúng JEDEC ID + erase/write/verify CRC32 trên W25Q32; init thành công MicroSD & đọc MBR signature `0x55AA`; chụp sóng SPI + audio sine lưu vào `docs/captures/`.

---

## Phase 6: Internal Flash Controller & Custom Bootloader
- **Trọng tâm:** Driver Flash nội STM32F103RC (`KEYR` unlock, 2 KB page erase, 16-bit half-word program) và **Custom Bootloader** chạy tại `0x0800_0000` (xác thực header + CRC32, nạp qua UART1, jump sang App bằng `SCB->VTOR` + cập nhật `MSP`, quay về Bootloader bằng RAM magic flag).
- **Nghiệm thu:** Nạp firmware App mới qua UART không cần J-Link, kiểm tra nhảy 2 chiều Bootloader ↔ App và rollback khi ảnh hỏng CRC.

---

## Phase 7 (Boss cuối): USB 2.0 Full-Speed Device thuần thanh ghi
- **Trọng tâm:** Làm chủ khối USB PMA (kiến trúc 16-bit/32-bit stride đặc thù của STM32F1), Endpoint 0 Control Transfer, Enumeration (Device/Config/String Descriptors) và dựng lớp **CDC-ACM** hoặc **HID** 100% không dùng USB stack có sẵn.
- **Nghiệm thu:** Cắm cổng USB `J7`, `dmesg` / `lsusb` trên Linux nhận đúng thiết bị tự định nghĩa và truyền nhận 2 chiều ổn định.
