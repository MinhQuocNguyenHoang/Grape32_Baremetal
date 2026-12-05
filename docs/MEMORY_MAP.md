# Memory Map & Linker Layout — STM32F103RCT6

Tài liệu tham chiếu nhanh cho `boot/stm32f103rc.ld`, `boot/startup.c` và lệnh `md`/`mw` trong `app/diag_shell/`.

---

## 1. Bản đồ không gian địa chỉ hệ thống (RM0008 Table 3)

| Vùng nhớ | Địa chỉ bắt đầu | Địa chỉ kết thúc | Kích thước | Ghi chú |
|---|---|---|---|---|
| **Main Flash** | `0x0800_0000` | `0x0803_FFFF` | **256 KB** | 128 pages × **2 KB/page** (High-density) |
| **System Memory (ROM)** | `0x1FFF_F000` | `0x1FFF_F7FF` | 2 KB | ST factory bootloader (`BOOT0=1, BOOT1=0`) |
| **Electronic Signature** | `0x1FFF_F7E0` | `0x1FFF_F7F3` | 20 B | `0x1FFFF7E0` = Flash size (KB), `0x1FFFF7E8` = 96-bit UID |
| **Option Bytes** | `0x1FFF_F800` | `0x1FFF_F80F` | 16 B | RDP, USER, WRP |
| **SRAM** | `0x2000_0000` | `0x2000_BFFF` | **48 KB** | Initial MSP `_estack = 0x2000_C000` |
| **APB1 Peripherals** | `0x4000_0000` | `0x4000_7FFF` | 32 KB | Max **36 MHz** (`TIM2..7`, `RTC`, `IWDG`, `SPI2/3`, `USART2..5`, `I2C1/2`, `USB`, `BKP`, `PWR`) |
| **APB2 Peripherals** | `0x4001_0000` | `0x4001_7FFF` | 32 KB | Max **72 MHz** (`AFIO`, `EXTI`, `GPIOA..G`, `ADC1..3`, `TIM1/8`, `SPI1`, `USART1`) |
| **AHB Peripherals** | `0x4001_8000` | `0x4002_3FFF` | — | Max **72 MHz** (`DMA1/2`, `RCC`, `Flash IF`, `CRC`) |
| **Cortex-M3 PPB** | `0xE000_0000` | `0xE00F_FFFF` | 1 MB | `DWT` (`0xE0001000`), `SysTick` (`0xE000E010`), `NVIC` (`0xE000E100`), `SCB` (`0xE000ED00`), `CoreDebug` (`0xE000EDF0`) |

---

## 2. Bố trí Section trong Linker Script (`boot/stm32f103rc.ld`)

### Flash (`0x0800_0000` – `0x0803_FFFF`)
```text
0x0800_0000  +-------------------------------+
             | .isr_vector  (KEEP!)          |  word[0] = _estack (0x2000C000)
             |   16 Core + 60 External IRQs  |  word[1] = Reset_Handler | 1
             +-------------------------------+
             | .text   (code thực thi)       |
             | .rodata (const, chuỗi log)    |
             +-------------------------------+  <-- _sidata = LOADADDR(.data)
             | .data init values (LMA)       |  Copy vào RAM lúc Reset_Handler
             +-------------------------------+
             | Free Flash                    |  (Phase 6: tách vùng Bootloader / App)
0x0803_FFFF  +-------------------------------+
```

### SRAM (`0x2000_0000` – `0x2000_BFFF`)
```text
0x2000_0000  +-------------------------------+  <-- _sdata
             | .data (VMA: biến khởi tạo !=0)|
             +-------------------------------+  <-- _edata / _sbss
             | .bss  (NOLOAD: biến = 0)      |
             +-------------------------------+  <-- _ebss
             | ._stack_check (min 2 KB)      |  Linker báo lỗi nếu static RAM tràn
             | ...                           |
             |      ^  Stack mọc đi xuống    |
0x2000_C000  +-------------------------------+  <-- _estack (Initial MSP)
```

---

## 3. Phân vùng dự kiến cho Phase 6 (Custom Bootloader)

| Phân vùng | Địa chỉ | Số page (2 KB) | Kích thước | Ghi chú |
|---|---|---|---|---|
| **Bootloader** | `0x0800_0000` – `0x0800_3FFF` | 8 pages | 16 KB | Vector table mặc định, UART update + CRC32 |
| **App Header + Image** | `0x0800_4000` – `0x0803_F7FF` | 119 pages | 238 KB | Chạy với `SCB->VTOR = 0x0800_4000` (hoặc offset header) |
| **Config / Metadata** | `0x0803_F800` – `0x0803_FFFF` | 1 page | 2 KB | Lưu boot flag / thông số cấu hình bền vững |
