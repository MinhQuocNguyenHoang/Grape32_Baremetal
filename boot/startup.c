/*
 * Pure-C Startup Code & Vector Table — STM32F103RCT6 (Cortex-M3)
 * Tham chiếu: PM0056 Ch.2.3.4 & RM0008 Ch.10.1.2 (Table 63 — High-density Vector Table)
 *
 * TODO (Phase 0): Tự viết từ con số 0 theo docs/phases/PHASE_00_BRINGUP.md:
 *   1. extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;
 *   2. extern int main(void);
 *   3. void Default_Handler(void) -> vòng lặp vô hạn
 *   4. Khai báo weak alias("Default_Handler") cho các Core Exceptions:
 *        NMI_Handler, HardFault_Handler, MemManage_Handler, BusFault_Handler,
 *        UsageFault_Handler, SVC_Handler, DebugMon_Handler, PendSV_Handler, SysTick_Handler
 *      (Lưu ý: sang Phase 1, core/fault.c sẽ override HardFault/MemManage/BusFault/UsageFault!)
 *   5. void Reset_Handler(void):
 *        - Copy .data từ Flash (&_sidata) sang RAM (&_sdata .. &_edata)
 *        - Zero .bss (&_sbss .. &_ebss)
 *        - Gọi main()
 *        - Vòng lặp vô hạn nếu main() thoát
 *   6. Bảng vector g_pfnVectors[] trong section(".isr_vector"), used:
 *        [0] = (uintptr_t)&_estack
 *        [1] = (uintptr_t)Reset_Handler
 *        ... đủ 16 Core Exceptions + 60 slot IRQ ngoại vi STM32F103xE (Phase 1+)
 */

#include <stdint.h>
