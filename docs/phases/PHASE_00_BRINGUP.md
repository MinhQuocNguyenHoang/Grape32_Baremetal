# Phase 0 Spec: Bring-up từ con số 0 (Boot + Register Structs + Blink LED)

Mục tiêu của Phase 0 là **tự tay xây dựng chuỗi khởi động tối giản hoàn chỉnh** để Cortex-M3 nhảy vào `main()` và chớp tắt 4 LED `PB12..PB15` trên **Grape32 Unleashed** — 100% tự viết thanh ghi, không dùng bất kỳ file header hay thư viện nào của ST/ARM.

---

## 1. Tài liệu cần mở song song khi code
- **RM0008:**
  - Mục **3.3.1** & **Table 3** (Memory map — High-density: 256 KB Flash `0x0800_0000`, 48 KB SRAM `0x2000_0000`)
  - Mục **7.3.7** (`RCC_APB2ENR` — bit `IOPBEN` bật clock cho `GPIOB`)
  - Mục **9.2.2** (`GPIOB_CRH` — cấu hình `PB12..PB15` Output Push-Pull 2 MHz)
  - Mục **9.2.5** (`GPIOB_BSRR` — set/reset chân nguyên tử)
- **PM0056:**
  - Mục **2.3.4** (Vector table: entry 0 = Initial MSP, entry 1 = Reset Handler, các exception Cortex-M3)

---

## 2. Các file bạn cần tự hoàn thiện trong Phase 0

### Bước 0.1 — Linker Script: `boot/stm32f103rc.ld`
Yêu cầu kỹ thuật:
1. `ENTRY(Reset_Handler)`
2. `MEMORY`:
   - `FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 256K`
   - `RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 48K`
3. `_estack = ORIGIN(RAM) + LENGTH(RAM);` (`0x2000C000`) và `_min_stack_size = 0x800;`
4. `SECTIONS` theo thứ tự:
   - `.isr_vector`: đặt đầu `FLASH`, dùng `KEEP(*(.isr_vector))` để `--gc-sections` không xóa bảng vector.
   - `.text`: chứa `*(.text*)`, `*(.rodata*)`, căn lề 4 byte (`ALIGN(4)`).
   - `_sidata = LOADADDR(.data);` — LMA nằm trong Flash.
   - `.data`: `>RAM AT>FLASH`, xuất `_sdata` và `_edata` (`ALIGN(4)`).
   - `.bss`: `(NOLOAD) >RAM`, xuất `_sbss` và `_ebss` (`ALIGN(4)`).
   - `._stack_check (NOLOAD)`: `. = . + _min_stack_size;` để linker báo lỗi ngay nếu biến static tràn RAM.

### Bước 0.2 — Định nghĩa thanh ghi lõi: `drivers/reg/core_cm3.h`
Tối thiểu cho Phase 0:
- `#define __IO volatile`, `#define __I volatile const`, `#define __O volatile`
- Inline asm (`static inline`): `cm3_nop()`, `cm3_wfi()`, `cm3_bkpt()`, `cm3_irq_disable()`, `cm3_irq_enable()`.

### Bước 0.3 — Register Map & Struct tự viết: `drivers/reg/`
1. Trong `drivers/reg/memory_map.h`:
   - `FLASH_BASE = 0x08000000UL`, `SRAM_BASE = 0x20000000UL`, `PERIPH_BASE = 0x40000000UL`
   - `APB1PERIPH_BASE`, `APB2PERIPH_BASE`, `AHBPERIPH_BASE`
   - `RCC_BASE = 0x40021000UL`, `GPIOB_BASE = 0x40010C00UL`
2. Trong `drivers/reg/stm32f103rc.h`:
   - Tự định nghĩa `RCC_TypeDef` đúng từng offset theo RM0008 7.3.11 (ít nhất đến `APB2ENR` tại offset `0x18`) và kiểm chứng bằng `_Static_assert(offsetof(RCC_TypeDef, APB2ENR) == 0x18U, "RCC_APB2ENR offset mismatch");`.
   - Tự định nghĩa `GPIO_TypeDef` (`CRL=0x00`, `CRH=0x04`, `IDR=0x08`, `ODR=0x0C`, `BSRR=0x10`, `BRR=0x14`, `LCKR=0x18`) kèm `_Static_assert`.
   - Macro con trỏ `RCC`, `GPIOB` và bitmask `RCC_APB2ENR_IOPBEN` (`1UL << 3`).

### Bước 0.4 — Startup Code thuần C: `boot/startup.c`
1. Khai báo `extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;` và `extern int main(void);`.
2. Viết `Reset_Handler(void)`:
   - Copy từng word `uint32_t` từ `&_sidata` sang `&_sdata..&_edata`.
   - Zero từng word `&_sbss..&_ebss`.
   - Gọi `main()`, kèm `for (;;) {}` nếu `main()` thoát.
3. Viết `Default_Handler(void)` và khai báo các Core Exception Handlers với `__attribute__((weak, alias("Default_Handler")))`.
4. Khai báo bảng vector `g_pfnVectors[]` trong `__attribute__((section(".isr_vector"), used))` (entry `[0] = (uintptr_t)&_estack`, `[1] = (uintptr_t)Reset_Handler`, đủ 16 Core Exceptions).

### Bước 0.5 — Blink LED đầu tiên: `app/main.c`
- Khai báo `static volatile uint32_t g_test_data = 0x12345678UL;` và `static volatile uint32_t g_test_bss;` để tự kiểm chứng `.data`/`.bss` trong GDB.
- Bật clock `GPIOB` qua `RCC->APB2ENR`.
- Cấu hình `PB12..PB15` trong `GPIOB->CRH` là Output Push-Pull 2 MHz (`MODE=0b10`, `CNF=0b00` → mỗi chân `0x2`).
- Chớp tuần tự 4 LED bằng `GPIOB->BSRR` (Set bit `12..15`, Reset bit `28..31`).

---

## 3. Tiêu chí nghiệm thu (Acceptance Checklist)

```bash
cmake --preset debug
cmake --build --preset debug
./scripts/check_elf.py
```

- [ ] Build sạch với `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror`.
- [ ] `./scripts/check_elf.py` báo **ELF CHECK PASSED** (`.isr_vector` tại `0x08000000`, MSP `0x2000C000`, Reset vector có bit Thumb = 1, không có symbol `libc`).
- [ ] Kiểm tra `build/debug/grape32_bsp.map`: `.data` có VMA tại `0x20000000` và LMA nằm sau `.text`/`.rodata` trong Flash.
- [ ] Nạp bằng `./scripts/flash_jlink.sh` → 4 LED `PB12..PB15` sáng/tắt tuần tự.
- [ ] Cắm GDB (`./scripts/debug_jlink.sh`), dừng tại `main`:
  - `p/x g_test_data` → `0x12345678`
  - `p/x g_test_bss` → `0x0`
