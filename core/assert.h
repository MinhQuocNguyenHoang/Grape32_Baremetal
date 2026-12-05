#ifndef CORE_ASSERT_H
#define CORE_ASSERT_H

#include <stdint.h>

/*
 * Low-Level Firmware Assert
 *
 * TODO (Phase 1): Khi đã có USART1 polling TX, triển khai bsp_assert_failed() để:
 *   1. Tắt ngắt (cm3_irq_disable)
 *   2. In "[ASSERT] <file>:<line>\r\n" trực tiếp qua USART1 polling (không dùng IRQ/DMA)
 *   3. Gọi __asm volatile ("bkpt #0") để dừng ngay trong GDB/J-Link, rồi treo vòng lặp
 */

void bsp_assert_failed(const char *file, uint32_t line);

#ifdef DEBUG
#define BSP_ASSERT(expr)                                                                           \
    do {                                                                                           \
        if (!(expr)) {                                                                             \
            bsp_assert_failed(__FILE__, __LINE__);                                                 \
        }                                                                                          \
    } while (0)
#else
#define BSP_ASSERT(expr) ((void)(expr))
#endif

#endif /* CORE_ASSERT_H */
