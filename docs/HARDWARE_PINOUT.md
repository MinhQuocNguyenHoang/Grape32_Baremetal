# Grape32 Unleashed — Hardware Reference & Verified Pinout

Tài liệu này được đối chiếu trực tiếp từ `hardware/Schematics/Grape32Unleashed_schematic.pdf` và `hardware/User_guide/Hướng dẫn sử dụng board Grape32 Unleashed và Grapini32.pdf`.

---

## 1. Thông số MCU & Bộ nhớ

| Thông số | Giá trị thực tế | Ghi chú |
|---|---|---|
| MCU | **STM32F103RCT6** (LQFP64) | High-density line (Cortex-M3, max 72 MHz) |
| Flash nội | **256 KB** (`0x0800_0000` – `0x0803_FFFF`) | **128 pages × 2 KB/page** (khác Medium-density 1 KB/page!) |
| SRAM nội | **48 KB** (`0x2000_0000` – `0x2000_BFFF`) | Initial MSP = `0x2000_C000` |
| System Memory (ROM Bootloader ST) | `0x1FFF_F000` – `0x1FFF_F7FF` | Chạy khi `BOOT0 = 1, BOOT1 = 0` |
| HSE Crystal (`X3`) | **8 MHz** (`PD0/OSC_IN`, `PD1/OSC_OUT`) | Tụ tải 18pF, qua SB4/SB5 |
| LSE Crystal (`X4`) | **32.768 kHz** (`PC14`, `PC15`) | Tụ tải 12pF, qua SB6/SB7, cấp clock cho RTC |
| VBAT (`BT1`) | Pin 3V coin cell | Nuôi Backup Domain + RTC nội + DS1307 |
| Debugger onboard (`U5`) | STM32F103C8T6 chạy **SEGGER J-Link OB** | Cổng USB `J4` (trái), SWD (`PA13/PA14`), VCP (`PB6/PB7`) |

---

## 2. Cảnh báo sai lệch trong Schematic (Errata bắt buộc nhớ!)

> Đọc kỹ mục này trước khi viết bất kỳ driver nào để tránh mất hàng giờ debug sai phần cứng:

1. **Tên chip trên Schematic bị ghi nhầm:** Trang `STM32F103.SchDoc` ghi `U7 = STM32F103R8T6`, nhưng board thực tế và toàn bộ User Guide/Sample Code dùng **`STM32F103RCT6`** (High-density: 256 KB Flash, 48 KB RAM, Flash page 2 KB, có thêm TIM5/6/7/8, SPI2/3, UART4/5, DAC...).
2. **Kênh ADC của LM35 bị ghi nhầm:** Trang `Sensor.SchDoc` ghi `ADC1_IN8/LM35` cho chân **`PA3`**. Theo Datasheet STM32F103, **`PA3` là `ADC1_IN3`** (còn `ADC1_IN8` là `PB0`, đang nối DHT11!).
3. **Kênh Timer của LCD Contrast PWM bị ghi nhầm:** Trang `Display.SchDoc` ghi `TIM1_CH3/LCD_PWM` cho **`PA9`**. Thực tế theo Datasheet (và `TOP.SchDoc`), **`PA9` là `TIM1_CH2`** (`TIM1_CH3` là `PA10`, nối Buzzer!).
4. **Nhãn màu LED RGB bị đảo giữa `TOP.SchDoc` và `GPIO.SchDoc`:**
   - Theo `GPIO.SchDoc` và User Guide (Hình 3.8): `PA15` = **Green** (`TIM2_CH1`), `PB3` = **Blue** (`TIM2_CH2`), `PB10` = **Red** (`TIM2_CH3`).
   - Lưu ý LED RGB là **Common Anode (nối 3V3)** → mức **0 (LOW) là SÁNG**, mức **1 (HIGH) là TẮT**.
5. **Xung đột chân JTAG mặc định sau Reset:**
   - Sau khi reset, `PA15` (JTDI), `PB3` (JTDO), `PB4` (JNTRST) bị khóa cho JTAG.
   - Trên board, 3 chân này lần lượt nối **RGB_G**, **RGB_B** và **DAC_CS (MCP4921)**.
   - **Bắt buộc** bật clock AFIO (`RCC->APB2ENR |= AFIOEN`) và ghi `AFIO->MAPR` với `SWJ_CFG = 0b010` (chỉ bật SWD, tắt JTAG) ngay trong bước khởi tạo hệ thống!

---

## 3. Cấu hình Jumper & Solder Bridge cần kiểm tra trên board

| Vị trí | Thiết lập tiêu chuẩn | Ý nghĩa |
|---|---|---|
| `JP2` (USB Power) | Nối **VBUS_ST ↔ 5V** | Cấp nguồn 5V từ cổng USB J-Link (`J4`) |
| `J6` (VDD Power) | Nối **3V3 ↔ VDD** | Cấp nguồn 3.3V cho STM32F103RCT6 |
| `JP3` (SWD 3x2) | Gắn jumper **SWCLK** (`PA14`) & **SWDIO** (`PA13`) | Kết nối mạch nạp J-Link OB với MCU đích |
| `JP1` (Display Power) | Chọn **VDD_LCD ↔ 5V** HOẶC **VDD_7SEG ↔ 3V3** | Chỉ cấp nguồn 1 trong 2 màn hình (vì chung bus `PC0..PC11`) |
| `J1` (LCD Contrast) | Nối chân 1–2 (biến trở `VR1`) hoặc 2–3 (`PA9` PWM) | Chọn chỉnh tương phản LCD bằng biến trở hay PWM |
| `SB9`, `SB11` | Đóng (mặc định) | Nối `PB6/PB7` (USART1 remap) vào VCP của mạch nạp |
| `SB8` | Đóng (mặc định) | Nối `T_NRST` của mạch nạp vào `NRST` MCU |
| `SB10` | Kiểm tra trước khi dùng `PB3` cho RGB | Nối `PB3` với `T_SWO` của mạch nạp (không dùng SWO thì không xung đột) |
| `BOOT0` | Kéo xuống GND qua R66 (47k) | Mặc định boot từ Main Flash `0x0800_0000` |

---

## 4. Bảng phân bổ chân chi tiết (Master Pinout Map)

### 4.1. System, Clock, Debug & USB
| Chân | Chức năng | Remap / Ghi chú |
|---|---|---|
| `PD0`, `PD1` | `OSC_IN`, `OSC_OUT` (HSE 8 MHz) | Thạch anh `X3` |
| `PC14`, `PC15` | `OSC32_IN`, `OSC32_OUT` (LSE 32.768 kHz) | Thạch anh `X4` cho RTC nội |
| `PA13`, `PA14` | `SWDIO`, `SWCLK` | Tuyệt đối không cấu hình lại nếu muốn nạp/debug qua SWD |
| `PA11`, `PA12` | `USB_DM`, `USB_DP` | USB Type-B `J7`, có điện trở kéo lên `R59 = 1.5kΩ` nối cứng vào VDD trên `PA12` |
| `PB6`, `PB7` | `USART1_TX`, `USART1_RX` | **Bắt buộc `AFIO_MAPR.USART1_REMAP = 1`**; nối VCP mạch nạp |

### 4.2. GPIO: LED, RGB LED, Nút nhấn, Buzzer, Servo
| Chân | Thiết bị | Mức tích cực / Điện trở | Ngoại vi đi kèm |
|---|---|---|---|
| `PB12` | `LED0` (Xanh dương) | **Active HIGH** (470Ω xuống GND) | GPIO Output PP |
| `PB13` | `LED1` (Xanh dương) | **Active HIGH** (470Ω xuống GND) | GPIO Output PP |
| `PB14` | `LED2` (Xanh dương) | **Active HIGH** (470Ω xuống GND) | GPIO Output PP |
| `PB15` | `LED3` (Xanh dương) | **Active HIGH** (470Ω xuống GND) | GPIO Output PP |
| `PA15` | `LED_RGB_G` (Green) | **Active LOW** (Common Anode 3V3, 470Ω) | `TIM2_CH1` (**`TIM2_REMAP=11` + `SWJ_CFG=010`**) |
| `PB3` | `LED_RGB_B` (Blue) | **Active LOW** (Common Anode 3V3, 470Ω) | `TIM2_CH2` (**`TIM2_REMAP=11` + `SWJ_CFG=010`**) |
| `PB10` | `LED_RGB_R` (Red) | **Active LOW** (Common Anode 3V3, 470Ω) | `TIM2_CH3` (**`TIM2_REMAP=11`**) |
| `PA0` | `BTN_WKUP` (`SW1`) | **Active HIGH** (pull-down 47k, RC debounce 100nF) | `EXTI0` / `WKUP` |
| `PB1` | `BTN1` (`SW2`) | **Active LOW** (pull-up 47k, RC debounce 100nF) | `EXTI1` |
| `PB2` | `BTN2` (`SW3` / `BOOT1`) | **Active LOW** (pull-up 47k, RC debounce 100nF) | `EXTI2` (không nhấn khi `BOOT0=1`) |
| `PA8` | `SERVO` (`J2` 5V) | Xung 50 Hz (1.0–2.0 ms) | `TIM1_CH1` |
| `PA10` | `BUZZER` (`Buz1` 5V) | **Active HIGH** qua N-MOSFET `BSS138L` | `TIM1_CH3` hoặc GPIO |

### 4.3. Display (Dùng chung bus `PC0..PC11` — chọn qua `JP1`)
| Chân | Chế độ LCD 16x2 (8-bit, RW=GND) | Chế độ LED 7-Seg 4 số (Common Anode) |
|---|---|---|
| `PC0`..`PC7` | `LCD_D0`..`LCD_D7` | `SEG_A`, `B`, `C`, `D`, `E`, `F`, `G`, `DP` (**Active LOW**, 330Ω) |
| `PC8` | `LCD_RS` (0=Cmd, 1=Data) | `NUM0` qua P-MOSFET `SI2301DS` (**Active LOW**) |
| `PC9` | `LCD_EN` (xung cạnh xuống) | `NUM1` qua P-MOSFET `SI2301DS` (**Active LOW**) |
| `PC10` | *(không dùng)* | `NUM2` qua P-MOSFET `SI2301DS` (**Active LOW**) |
| `PC11` | *(không dùng)* | `NUM3` qua P-MOSFET `SI2301DS` (**Active LOW**) |
| `PA9` | `LCD_PWM` contrast (khi chọn `J1` 2–3) | `TIM1_CH2` |

### 4.4. Cảm biến (Analog & Digital)
| Chân | Cảm biến | Kênh MCU | Ghi chú điện áp / mạch |
|---|---|---|---|
| `PA1` | Biến trở `VR2` (10kΩ) | `ADC1_IN1` | 0 – 3.3V |
| `PA2` | Quang trở `CDS1` (chia áp với R42 20kΩ) | `ADC1_IN2` | Sáng hơn → điện trở giảm → điện áp tăng |
| `PA3` | Cảm biến nhiệt độ `LM35` (cấp 5V) | **`ADC1_IN3`** *(schematic ghi nhầm IN8!)* | 10 mV/°C (25°C ≈ 250 mV) |
| `PB0` | Cảm biến nhiệt độ/độ ẩm `DHT11` | GPIO Open-Drain / Input | Kéo lên 3.3V qua `R41 = 4.7kΩ`, giao thức 1-wire tùy biến |

### 4.5. Bus I2C1 (Remap — `PB8/PB9`, điện trở kéo lên 4.7kΩ sẵn trên board)
| Chân / Thiết bị | Chi tiết | Địa chỉ I2C (7-bit) |
|---|---|---|
| `PB8` (`I2C1_SCL`), `PB9` (`I2C1_SDA`) | **Bắt buộc `AFIO_MAPR.I2C1_REMAP = 1`**, AF Open-Drain | — |
| `U1` — **DS1307 RTC** | Nguồn 5V, thạch anh 32.768 kHz `X1`, pin `VBAT` | `0x68` |
| `IC1` — **24Cxx EEPROM** | Nguồn 3.3V, WP nối GND (cho phép ghi); `A0/A1/A2` có cầu phân áp 1k/1k — cần scan I2C trên board thực tế để xác nhận mã địa chỉ (`0x50`–`0x57`) | `0x50`..`0x57` |

### 4.6. Bus SPI1 (`PA5/PA6/PA7` — Không remap)
| Chân | Chức năng | Ghi chú |
|---|---|---|
| `PA5` | `SPI1_SCK` | AF Push-Pull |
| `PA6` | `SPI1_MISO` | Input Floating / Pull-up |
| `PA7` | `SPI1_MOSI` | AF Push-Pull |
| `PA4` | `SDCARD_CS` (MicroSD `SD1`) | Active LOW (GPIO Output PP) |
| `PB11` | `SDCARD_CD` (Card Detect) | Input (kiểm tra mức logic khi cắm/rút thẻ) |
| `PB5` | `FLASH_CS` (32M-bit SPI Flash `U4`, họ W25Q32) | Active LOW (GPIO Output PP), WP & HOLD kéo 3V3 |
| `PB4` | `DAC_CS` (**MCP4921** 12-bit SPI DAC `U3`) | Active LOW (**cần `SWJ_CFG = 010`**), `LDAC` nối GND, ngõ ra lọc RC 150Ω+100nF ra jack 3.5mm `J3` |

---

## 5. Ma trận tóm tắt thanh ghi `AFIO->MAPR` cho toàn board

Khi bật toàn bộ ngoại vi cơ bản trên Grape32 Unleashed, cấu hình `AFIO->MAPR` mục tiêu là:
- `SWJ_CFG[26:24] = 0b010` (JTAG-DP Disabled, SW-DP Enabled) — giải phóng `PA15`, `PB3`, `PB4`
- `USART1_REMAP[2] = 1` — `PB6`/`PB7`
- `I2C1_REMAP[1] = 1` — `PB8`/`PB9`
- `TIM2_REMAP[9:8] = 0b11` — Full remap (`PA15`, `PB3`, `PB10`)
- `SPI1_REMAP[0] = 0` — Giữ mặc định (`PA5`/`PA6`/`PA7`)

> **Cảnh báo RM0008 khi ghi `AFIO->MAPR`:** Các bit `SWJ_CFG[26:24]` là **Write-Only** (đọc về luôn không đáng tin). Khi read-modify-write `AFIO->MAPR`, luôn phải gán lại rõ ràng trường `SWJ_CFG` (hoặc lưu shadow copy của `MAPR` trong RAM) để tránh vô tình ghi `000` bật lại JTAG hoặc `100` khóa luôn SWD!
