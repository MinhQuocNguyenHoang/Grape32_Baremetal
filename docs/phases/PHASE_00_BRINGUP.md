# Phase 0 Spec: Bring-up từ con số 0 (Linker + Startup C + Blink LED)

Mục tiêu của Phase 0 là **tự tay xây dựng chuỗi khởi động hoàn chỉnh nhỏ nhất** để CPU ARM Cortex-M3 chạy được vào hàm `main()` và chớp tắt 4 LED đơn sắc (`PB12..PB15`) trên board **Grape32 Unleashed** — không dùng bất kỳ 1 dòng code hay header nào từ ST/ARM.

---

## 1. Tài liệu cần mở song song khi code
- **RM0008:**
  - Mục **3.3.1** (Memory map) & **Table 3** (Flash memory organization — High-density: 256 KB, `0x0800_0000`)
  - Mục **7.3.7** (`RCC_APB2ENR` — bật clock cho `GPIOB`: bit `IOPBEN`)
  - Mục **9.2.2** (`GPIOB_CRH` — cấu hình `PB12..PB15` ở chế độ Output Push-Pull 2 MHz)
  - Mục **9.2.5** (`GPIOB_BSRR` — set/reset chân nguyên tử)
- **PM0056:**
  - Mục **2.3.4** (Vector table: entry 0 = Initial SP, entry 1 = Reset Handler, các exception chuẩn Cortex-M3)

---

## 2. Các file bạn cần tự hoàn thiện trong Phase 0

### Bước 0.1 — Linker Script: `firmware/arch/cortex-m3/linker/stm32f103rc_app.ld`
Yêu cầu kỹ thuật:
1. Khai báo `ENTRY(Reset_Handler)`.
2. Khai báo vùng nhớ `MEMORY`:
   - `FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 256K`
   - `RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 48K`
3. Định nghĩa symbol đỉnh stack: `_estack = ORIGIN(RAM) + LENGTH(RAM);` (`0x2000C000`).
4. Khai báo các `SECTIONS` theo thứ tự:
   - `.isr_vector`: đặt đầu tiên trong `FLASH`, dùng `KEEP(*(.isr_vector))` để `--gc-sections` không xóa mất bảng vector!
   - `.text`: chứa `*(.text*)`, `*(.rodata*)`, căn lề 4 byte (`ALIGN(4)`).
   - `_sidata = LOADADDR(.data);` — địa chỉ dữ liệu khởi tạo nằm trong Flash (LMA).
   - `.data`: đặt trong `RAM` nhưng load từ `FLASH` (`>RAM AT>FLASH`), xuất ra `_sdata` và `_edata` (căn lề 4 byte).
   - `.bss`: đặt trong `RAM` (`NOLOAD`), xuất ra `_sbss` và `_ebss` (căn lề 4 byte).
   - Giữ tối thiểu một vùng kiểm tra stack (ví dụ `_min_stack_size = 0x800;`) để linker báo lỗi ngay nếu biến static chiếm hết RAM.

### Bước 0.2 — Kiểu & Macro lõi: `firmware/arch/cortex-m3/include/core_cm3.h`
Yêu cầu tối thiểu cho Phase 0:
- Định nghĩa `#define __IO volatile`, `#define __I volatile const`, `#define __O volatile`.
- Một vài inline assembly nhỏ gọn (`static inline`):
  - `cm3_nop(void)` (`__asm volatile ("nop")`)
  - `cm3_wfi(void)` (`__asm volatile ("wfi")`)
  - `cm3_irq_disable(void)` (`cpsid i`) / `cm3_irq_enable(void)` (`cpsie i`)

### Bước 0.3 — Register Map tối thiểu: `firmware/soc/stm32f103rc/include/`
1. Trong `memory_map.h`:
   - `FLASH_BASE = 0x08000000UL`, `SRAM_BASE = 0x20000000UL`
   - `PERIPH_BASE = 0x40000000UL`
   - `APB1PERIPH_BASE = PERIPH_BASE + 0x00000000UL`
   - `APB2PERIPH_BASE = PERIPH_BASE + 0x00010000UL`
   - `AHBPERIPH_BASE  = PERIPH_BASE + 0x00020000UL`
   - `RCC_BASE   = AHBPERIPH_BASE  + 0x00001000UL` (`0x40021000`)
   - `GPIOB_BASE = APB2PERIPH_BASE + 0x00000C00UL` (`0x40010C00`)
2. Trong `stm32f103rc.h`:
   - Định nghĩa `typedef struct { ... } RCC_TypeDef;` đúng offset từng thanh ghi theo bảng *RCC register map* (RM0008 7.3.11) — ít nhất đủ đến `APB2ENR` (offset `0x18`).
   - Định nghĩa `typedef struct { ... } GPIO_TypeDef;` đúng offset (`CRL=0x00`, `CRH=0x04`, `IDR=0x08`, `ODR=0x0C`, `BSRR=0x10`, `BRR=0x14`, `LCKR=0x18`).
   - Macro con trỏ `RCC` và `GPIOB`, cùng bitmask `RCC_APB2ENR_IOPBEN` (`1UL << 3`).

### Bước 0.4 — Startup Code bằng C thuần: `firmware/arch/cortex-m3/src/startup.c`
Yêu cầu kỹ thuật:
1. Khai báo `extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;`.
2. Khai báo `extern int main(void);`.
3. Viết `void Reset_Handler(void)`:
   - Copy từng `uint32_t` từ `&_sidata` sang `&_sdata` cho đến `&_edata`.
   - Gán `0` từ `&_sbss` đến `&_ebss`.
   - Gọi `main()`.
   - Vòng lặp vô hạn `for (;;) {}` phòng trường hợp `main()` return.
4. Viết `void Default_Handler(void)` (vòng lặp vô hạn) và khai báo các exception handler chuẩn với `__attribute__((weak, alias("Default_Handler")))`:
   - `NMI_Handler`, `HardFault_Handler`, `MemManage_Handler`, `BusFault_Handler`, `UsageFault_Handler`, `SVC_Handler`, `DebugMon_Handler`, `PendSV_Handler`, `SysTick_Handler`.
5. Khai báo bảng vector đặt trong section `.isr_vector` (`__attribute__((section(".isr_vector"), used))`):
   - `g_pfnVectors[]`: phần tử `[0]` là `(uint32_t)&_estack` (hoặc union/void*), `[1]` là `Reset_Handler`, ..., đủ 16 Core Exceptions (và chừa sẵn 60 slot IRQ ngoại vi STM32F103xE cho các phase sau).

### Bước 0.5 — Chương trình Blink đầu tiên: `firmware/app/src/main.c`
- Khai báo thêm 1 biến global đã khởi tạo (ví dụ `static volatile uint32_t g_test_data = 0x12345678UL;`) và 1 biến global chưa khởi tạo (`static volatile uint32_t g_test_bss;`) để tự kiểm chứng `.data`/`.bss` của `Reset_Handler`!
- Bật clock `GPIOB` qua `RCC->APB2ENR`.
- Cấu hình `PB12..PB15` trong `GPIOB->CRH` là **General purpose output push-pull, 2 MHz** (`MODE = 0b10`, `CNF = 0b00` → mỗi chân là `0x2` trong nibble tương ứng).
- Chớp tuần tự 4 LED bằng `GPIOB->BSRR` (Set ở bit `12..15`, Reset ở bit `28..31`) với vòng lặp delay thô (dùng `cm3_nop()`).

---

## 3. Tiêu chí nghiệm thu (Acceptance Checklist)

Chạy các lệnh sau và kiểm tra tất cả đều đạt:

```bash
cd firmware
cmake --preset stm32-debug
cmake --build --preset stm32-debug
```

- [ ] Biên dịch sạch sẽ với `-Wall -Wextra -Werror`, không link `libc` ẩn.
- [ ] Kiểm tra file `.map` (`build/stm32-debug/app.map`):
  - `.isr_vector` bắt đầu đúng tại `0x08000000`.
  - `.data` có VMA bắt đầu tại `0x20000000` và LMA nằm ngay sau `.text`/`.rodata` trong Flash.
  - `.bss` nằm ngay sau `.data` trong RAM.
- [ ] Kiểm tra disassembly (`arm-none-eabi-objdump -s -j .isr_vector build/stm32-debug/app.elf`):
  - 4 byte đầu tiên là `00 c0 00 20` (little-endian của `0x2000C000`).
  - 4 byte tiếp theo là địa chỉ `Reset_Handler | 1` (bit 0 = 1 biểu thị chế độ Thumb!).
- [ ] Nạp lên Grape32 Unleashed bằng `./scripts/flash_jlink.sh` → 4 LED `PB12..PB15` sáng/tắt tuần tự.
- [ ] Cắm GDB (`./scripts/debug_jlink.sh`), đặt breakpoint tại `main`:
  - `p/x g_test_data` ra đúng `0x12345678` (chứng tỏ copy `.data` chạy đúng).
  - `p/x g_test_bss` ra đúng `0x0` (chứng tỏ zero `.bss` chạy đúng).
