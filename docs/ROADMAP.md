# Lộ trình luyện tập Bare-Metal 100% — Grape32 Unleashed

Mỗi Phase đều có mục tiêu học rõ ràng, tài liệu tham chiếu (RM0008 / PM0056), các file cần tự viết và tiêu chí nghiệm thu trên board thật. Khi hoàn thành mỗi Phase, gửi code để review rồi mới sang Phase kế tiếp.

---

## Phase 0: Bring-up từ con số 0 (Linker + Startup C + Blink)
- **Trọng tâm:** Hiểu trọn vẹn chuỗi từ lúc cấp nguồn → Fetch MSP & Reset Vector → `Reset_Handler` (copy `.data`, zero `.bss`) → `main()` → ghi thanh ghi bật LED.
- **Tài liệu:** [docs/phases/PHASE_00_BRINGUP.md](phases/PHASE_00_BRINGUP.md), RM0008 Ch.3/7/9, PM0056 Ch.2.
- **Tự viết:**
  - `arch/cortex-m3/linker/stm32f103rc_app.ld`
  - `arch/cortex-m3/include/core_cm3.h` (khung cơ bản + inline asm cơ bản)
  - `arch/cortex-m3/src/startup.c` (`.isr_vector` + `Reset_Handler` + `Default_Handler`)
  - `soc/stm32f103rc/include/memory_map.h` & `stm32f103rc.h` (bắt đầu với `RCC`, `GPIOB`)
  - `app/src/main.c` (chớp tắt 4 LED `PB12..PB15` ở 8 MHz HSI mặc định)
- **Nghiệm thu:** Build ra `.elf/.bin` không warning, nạp bằng J-Link OB, 4 LED `PB12..PB15` nhấp nháy đúng thứ tự; kiểm tra `.map` thấy `.isr_vector` tại `0x08000000`, biến global khởi tạo (`.data`) và biến bằng 0 (`.bss`) mang đúng giá trị trong GDB.

---

## Phase 1: Core Architecture, Clock 72 MHz, GPIO, AFIO & EXTI
- **Trọng tâm:** Làm chủ cây clock STM32F103 (Flash wait states 2WS!), Cortex-M3 Core peripherals (`SCB`, `NVIC`, `SysTick`, `DWT`), xử lý bẫy `AFIO` SWJ remap và ngắt ngoài có chống dội.
- **Tài liệu:** RM0008 Ch.3.3.3 (Flash ACR), Ch.7 (RCC), Ch.9 (GPIO & AFIO), Ch.10 (EXTI); PM0056 Ch.4 (SCB, NVIC, SysTick).
- **Tự viết:**
  - Hoàn thiện `core_cm3.h` (`SCB`, `NVIC`, `SysTick`, `DWT_CYCCNT`, `HardFault_Handler` dump stack frame)
  - `drivers/`: `rcc` (HSE 8 MHz → PLL ×9 = 72 MHz, APB1=36 MHz, APB2=72 MHz, ADC=12 MHz), `afio` (shadow `MAPR` + `SWJ_CFG=010`), `gpio`, `exti`
  - `bsp/`: `board_pins.h`, `led` (`PB12..15`), `rgb` (`PA15/PB3/PB10` Active LOW), `button` (`PA0` Active HIGH, `PB1/PB2` Active LOW + debounce)
- **Nghiệm thu:** `delay_ms()` chính xác bằng SysTick 1 ms (đo kiểm bằng DWT cycle counter = 72,000 cycles/ms); nhấn `BTN_WKUP`/`BTN1`/`BTN2` tạo ngắt EXTI đổi màu LED RGB & pattern 4 LED mượt, không bị dội phím.

---

## Phase 2: Timers, PWM, USART1 + RingBuffer & Interactive UART CLI
- **Trọng tâm:** Làm chủ Timer tổng quát & nâng cao (`TIM1`/`TIM2`/`TIM3`/`TIM4`), giao tiếp nối tiếp bất đồng bộ qua ngắt + RingBuffer, tự viết `mini_printf` freestanding và dựng **UART CLI Shell** làm công cụ test xuyên suốt các chặng sau.
- **Tài liệu:** RM0008 Ch.14 (TIM1), Ch.15 (TIM2–5), Ch.27 (USART).
- **Tự viết:**
  - `common/`: `ringbuf`, `mini_printf` (`%d %u %x %s %c`), `cli` (tách token lệnh) + **Host Unit Tests** cho cả 3 module!
  - `drivers/`: `tim` (delay µs, PWM, `TIM1->BDTR.MOE` cho Advanced Timer!), `usart` (`USART1` remap `PB6/PB7`, 115200 8N1, RX interrupt + TX ringbuffer)
  - `bsp/`: `rgb` nâng cấp PWM (`TIM2` full remap), `buzzer` (`PA10` `TIM1_CH3` phát nốt nhạc), `servo` (`PA8` `TIM1_CH1` 50 Hz 0°–180°)
  - `app/`: Tích hợp UART CLI Shell (`help`, `info`, `led`, `rgb`, `buzz`, `servo`)
- **Nghiệm thu:** Host unit tests pass 100%; kết nối `picocom -b 115200` qua USB J-Link VCP gõ lệnh điều khiển mượt LED, pha màu RGB PWM, kêu Buzzer theo tần số và xoay Servo đúng góc.

---

## Phase 3: DMA1 & Cảm biến (ADC1 Multi-channel + 1-Wire DHT11)
- **Trọng tâm:** Chuyển dữ liệu không cần CPU với `DMA1`, hiểu timing chuyển đổi ADC + calibration tự động, và xử lý giao thức bit-banging chính xác từng micro-giây (DHT11).
- **Tài liệu:** RM0008 Ch.11 (ADC), Ch.13 (DMA).
- **Tự viết:**
  - `drivers/`: `dma` (kênh DMA1 cho USART TX, ADC1 Scan+Circular), `adc` (Calibration + Single & Continuous Scan DMA trên `IN1/PA1`, `IN2/PA2`, `IN3/PA3` + cảm biến nhiệt độ nội/Vrefint)
  - `bsp/`: `sensors_analog` (đổi ra mV, % biến trở, độ sáng CDS1, °C của LM35), `dht11` (`PB0`, dùng `DWT` hoặc `TIM` đếm µs chính xác, kiểm tra checksum 8-bit)
  - CLI commands: `adc`, `dht11`, `sensor watch`
- **Nghiệm thu:** Vặn biến trở `VR2`, che quang trở `CDS1`, chạm tay vào `LM35` thấy giá trị đọc qua DMA thay đổi tức thời và ổn định; đọc `DHT11` ra đúng nhiệt độ/độ ẩm, checksum khớp 100%, không treo khi rút cảm biến.

---

## Phase 4: Hệ thống hiển thị dùng chung bus `PC0..PC11` (7-Seg & LCD 16x2)
- **Trọng tâm:** Quản lý xung đột phần cứng (bus sharing `PC0..PC11`), kỹ thuật quét LED 7 đoạn không nhấp nháy bằng Timer ISR, và khởi tạo chuẩn HD44780 8-bit theo đúng datasheet timing (không có chân đọc Busy Flag vì `RW = GND`).
- **Tài liệu:** Datasheet HD44780, `hardware/Schematics/Grape32Unleashed_schematic.pdf` (trang Display).
- **Tự viết:**
  - `bsp/`: `display_mux` (quản lý trạng thái độc quyền LCD vs 7-Seg), `seg7` (quét 4 số qua `TIM3`/`TIM4` ISR ≥ 200 Hz, bảng mã 0–9/A–F/ký tự, dấu chấm DP), `lcd1602` (8-bit parallel `PC0..PC7`, `RS=PC8`, `EN=PC9`, chỉnh contrast bằng `PA9` `TIM1_CH2` PWM)
  - CLI commands: `seg7 <text>`, `lcd <line> <text>`, `lcd contrast <0..100>`
- **Nghiệm thu:** Chuyển jumper `JP1` sang `VDD_7SEG` hiển thị số/đếm giây sắc nét không bóng ma; chuyển `JP1` sang `VDD_LCD` hiển thị 2 dòng ký tự + custom char, đọc cảm biến hiển thị trực tiếp lên LCD.

---

## Phase 5: Bus I2C1 (`DS1307`, `24Cxx EEPROM`), RTC nội & Power/Watchdog
- **Trọng tâm:** Chinh phục ngoại vi khó nổi tiếng của STM32F1 (`I2C1` state machine: EV5/EV6/EV7/EV8, POS bit khi đọc 2 byte, bus recovery khi SDA bị kẹt LOW!), đồng hồ thời gian thực với LSE 32.768 kHz, và cơ chế phục hồi sự cố (`IWDG`).
- **Tài liệu:** RM0008 Ch.5 (PWR), Ch.6 (Backup Registers), Ch.18 (RTC), Ch.19 (IWDG), Ch.26 (I2C); Datasheet DS1307 & AT24Cxx.
- **Tự viết:**
  - `drivers/`: `i2c` (`PB8/PB9` remap, 100 kHz Standard Mode, xử lý đủ trường hợp đọc 1/2/N byte, NACK, timeout & bus recovery 9 xung SCL), `rtc` (LSE 32.768 kHz, BKP domain), `iwdg`, `pwr` (Sleep/Stop)
  - `bsp/`: `ds1307` (BCD encode/decode + Host Unit Test), `eeprom_24c` (byte/page write xử lý page boundary + ACK polling)
  - CLI commands: `i2c scan`, `rtc get/set`, `ds1307 get/set`, `eeprom read/write/dump`, `iwdg test`
- **Nghiệm thu:** `i2c scan` phát hiện đúng `0x68` (DS1307) và `0x5x` (EEPROM); ghi/đọc dữ liệu vượt ranh giới page EEPROM không mất byte; rút nguồn giữ pin coin-cell vẫn giữ đúng giờ RTC/DS1307.

---

## Phase 6: Bus SPI1 (`MCP4921 DAC`, `W25Q32 Flash`, `MicroSD Card`)
- **Trọng tâm:** Quản lý nhiều thiết bị chung 1 bus SPI với cấu hình tốc độ/CS độc lập, phát tín hiệu tương tự (Audio Sine/Wave qua DAC + Timer/DMA), giao tiếp NOR Flash (JEDEC ID, Sector Erase, Page Program), và giao thức khởi tạo/đọc ghi block MicroSD qua SPI.
- **Tài liệu:** RM0008 Ch.25 (SPI); Datasheet MCP4921, W25Q32, SD Physical Layer Simplified Spec (SPI mode).
- **Tự viết:**
  - `drivers/`: `spi` (`SPI1` `PA5/PA6/PA7`, hỗ trợ đổi baud prescaler & mode, polling + DMA)
  - `bsp/`:
    - `mcp4921` (`PB4` CS — phát mức DC & sóng sin ra jack 3.5mm bằng bảng LUT + Timer)
    - `spi_flash` (`PB5` CS — đọc JEDEC ID, Read/Write Enable, Sector Erase 4 KB, Page Program 256 B, Status Busy polling)
    - `sdcard` (`PA4` CS, `PB11` CD — chuỗi init `CMD0/CMD8/ACMD41/CMD58`, đọc/ghi sector 512 B với `CMD17/CMD24`; tùy chọn đọc MBR/FAT32 cơ bản)
  - CLI commands: `dac dc/sine`, `sflash id/erase/write/read`, `sd init/read/write`
- **Nghiệm thu:** Nghe được âm thanh sóng sin/tone rõ từ jack 3.5mm; đọc đúng JEDEC ID của Flash `U4`, xóa/ghi/đọc lại khớp CRC32; khởi tạo thành công thẻ MicroSD SDHC và đọc được sector 0 (MBR signature `0x55AA`).

---

## Phase 7: Internal Flash Controller & Custom Bootloader
- **Trọng tâm:** Tự viết driver Flash nội STM32F103RC (Unlock KEYR, Erase page 2 KB, Program half-word 16-bit) và xây dựng **Custom Bootloader** hoàn chỉnh.
- **Ghi chú:** *Kiến trúc chi tiết (phân vùng Flash, giao thức nạp UART/CRC32, cơ chế jump `SCB->VTOR`, RAM magic flag, dual-slot hay SPI Flash staging/rollback) sẽ được thảo luận & lập spec riêng khi hoàn tất Phase 6.*
- **Nghiệm thu:** Bootloader chạy tại `0x0800_0000`, xác thực tính toàn vẹn App (CRC32 + Header), nạp App mới không cần J-Link và nhảy sang chạy App + quay lại Bootloader theo lệnh CLI thành công.

---

## Phase 8 (Boss cuối): USB 2.0 Full-Speed Device thuần thanh ghi
- **Trọng tâm:** Chinh phục khối USB PMA (Packet Memory Area — chú ý kiến trúc truy cập 16-bit/32-bit stride của STM32F1!), Endpoint 0 Control Transfer, Enumeration (Device/Config/String Descriptors), và dựng lớp **CDC-ACM (Virtual COM)** hoặc **HID** không dùng bất kỳ thư viện USB stack nào.
- **Tài liệu:** RM0008 Ch.23 (USB full-speed device interface), USB 2.0 Specification Ch.9.
- **Nghiệm thu:** Cắm cáp vào cổng USB `J7` (bên phải board), Linux `dmesg` / `lsusb` nhận diện đúng thiết bị tự tạo (VID/PID/Product String) và truyền nhận dữ liệu 2 chiều ổn định.
