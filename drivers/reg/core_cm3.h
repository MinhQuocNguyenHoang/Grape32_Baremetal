#ifndef REG_CORE_CM3_H
#define REG_CORE_CM3_H

#include <stdint.h>

/*
 * ARM Cortex-M3 Core Register Structs & Inline ASM (100% Hand-Written, Zero-CMSIS)
 * Tham chiếu: PM0056 (STM32F10xxx Cortex-M3 Programming Manual)
 *
 * TODO (Phase 0):
 *   - #define __IO volatile
 *   - #define __I  volatile const
 *   - #define __O  volatile
 *   - static inline ASM helpers:
 *       cm3_nop(), cm3_wfi(), cm3_bkpt(), cm3_dsb(), cm3_isb(),
 *       cm3_irq_disable(), cm3_irq_enable()
 *
 * TODO (Phase 1):
 *   - Core Peripherals (Private Peripheral Bus 0xE000E000):
 *       + SysTick   (0xE000E010): CTRL, LOAD, VAL, CALIB
 *       + NVIC      (0xE000E100): ISER[8], ICER[8], ISPR[8], ICPR[8], IABR[8], IP[240]
 *       + SCB       (0xE000ED00): CPUID, ICSR, VTOR, AIRCR, SCR, CCR, SHP[12],
 *                                 SHCSR, CFSR, HFSR, DFSR, MMFAR, BFAR, AFSR
 *       + CoreDebug (0xE000EDF0): DEMCR (TRCENA bit để bật DWT)
 *       + DWT       (0xE0001000): CTRL, CYCCNT (đếm chu kỳ CPU chính xác 72 MHz)
 */

#endif /* REG_CORE_CM3_H */
