#include "fault.h"
#include "assert.h"

/*
 * TODO (Phase 1): Triển khai HardFault / BusFault / UsageFault / MemManage dump
 * và bsp_assert_failed() dùng USART1 polling TX (không phụ thuộc interrupt/DMA).
 */

void fault_init(void) {
    /* TODO (Phase 1): Enable Usage/Bus/MemManage faults & DIV_0_TRP in SCB */
}

void bsp_assert_failed(const char *file, uint32_t line) {
    (void)file;
    (void)line;
    __asm volatile("cpsid i");
    __asm volatile("bkpt #0");
    for (;;) {
    }
}
