/*
 * Grape32 Unleashed — Mini-BSP Application Entry Point
 *
 * TODO (Phase 0): Tự viết theo docs/phases/PHASE_00_BRINGUP.md
 *   1. Khai báo 2 biến global để tự kiểm chứng Reset_Handler trong GDB:
 *        - static volatile uint32_t g_test_data = 0x12345678UL;  (.data copy)
 *        - static volatile uint32_t g_test_bss;                  (.bss zero)
 *   2. Bật clock GPIOB trong RCC->APB2ENR
 *   3. Cấu hình PB12..PB15 thành Output Push-Pull 2 MHz trong GPIOB->CRH
 *   4. Chớp tắt tuần tự 4 LED bằng GPIOB->BSRR trong vòng lặp vô hạn
 *
 * TODO (Phase 1+):
 *   - rcc_init_72mhz(), fault_init(), board_init(), diag_shell_init()
 *   - Vòng lặp chính gọi diag_shell_poll()
 */

#include "stm32f103rc.h"

int main(void) {
    for (;;) {
        /* TODO (Phase 0): Implement LED blink on PB12..PB15 */
    }
}
