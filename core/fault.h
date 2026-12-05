#ifndef CORE_FAULT_H
#define CORE_FAULT_H

#include <stdint.h>

/*
 * Cortex-M3 Hardware Exception Stack Frame (auto-pushed by CPU on exception entry)
 * Tham chiếu: PM0056 Ch.2.3.7 (Exception entry and return)
 */
typedef struct {
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r12;
    uint32_t lr;
    uint32_t pc;
    uint32_t xpsr;
} fault_stack_frame_t;

/*
 * TODO (Phase 1):
 *   - Bật MemManage, BusFault, UsageFault trong SCB->SHCSR
 *   - Bật DIV_0_TRP (và tùy chọn UNALIGN_TRP) trong SCB->CCR để bắt lỗi sớm
 *   - Triển khai HardFault_Handler / BusFault_Handler / UsageFault_Handler / MemManage_Handler
 *     trong core/fault.c:
 *       1. Dùng __attribute__((naked)) kiểm tra bit 2 của LR (EXC_RETURN) để chọn MSP hay PSP
 *       2. Nhảy vào hàm C in toàn bộ fault_stack_frame_t + SCB->CFSR, HFSR, MMFAR, BFAR
 *          qua USART1 polling trực tiếp (hoạt động ngay cả khi IRQ/DMA đã chết!)
 *       3. Dừng tại bkpt #0
 */
void fault_init(void);

#endif /* CORE_FAULT_H */
