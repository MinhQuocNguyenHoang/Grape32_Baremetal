/*
 * Linker Script — STM32F103RCT6 (High-Density: 256 KB Flash, 48 KB SRAM)
 * Tham chiếu: docs/MEMORY_MAP.md & docs/phases/PHASE_00_BRINGUP.md
 *
 * TODO (Phase 0): Tự viết linker script từ con số 0:
 *   1. ENTRY(Reset_Handler)
 *   2. MEMORY:
 *        FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 256K
 *        RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 48K
 *   3. _estack = ORIGIN(RAM) + LENGTH(RAM);   (0x2000C000)
 *      _min_stack_size = 0x800;               (2 KB minimum stack reservation)
 *   4. SECTIONS:
 *        - .isr_vector : đặt đầu FLASH, KEEP(*(.isr_vector))
 *        - .text       : *(.text*) *(.rodata*) ALIGN(4)
 *        - _sidata = LOADADDR(.data);
 *        - .data       : >RAM AT>FLASH, định nghĩa _sdata, _edata (ALIGN(4))
 *        - .bss        : (NOLOAD) >RAM, định nghĩa _sbss, _ebss (ALIGN(4))
 *        - ._stack_check (NOLOAD) : . = . + _min_stack_size; >RAM
 *        - /DISCARD/   : *(.ARM.exidx*) *(.ARM.extab*)
 */
