#ifndef REG_MEMORY_MAP_H
#define REG_MEMORY_MAP_H

/*
 * STM32F103RCT6 (High-Density) Base Address Map (100% Hand-Written)
 * Tham chiếu: RM0008 Ch.3.3 (Memory map — Table 3)
 *
 * TODO (Phase 0):
 *   - FLASH_BASE       0x08000000UL
 *   - SRAM_BASE        0x20000000UL
 *   - PERIPH_BASE      0x40000000UL
 *   - APB1PERIPH_BASE  (PERIPH_BASE + 0x00000000UL)
 *   - APB2PERIPH_BASE  (PERIPH_BASE + 0x00010000UL)
 *   - AHBPERIPH_BASE   (PERIPH_BASE + 0x00020000UL)
 *   - RCC_BASE         (AHBPERIPH_BASE  + 0x00001000UL)  // 0x40021000
 *   - GPIOB_BASE       (APB2PERIPH_BASE + 0x00000C00UL)  // 0x40010C00
 *
 * TODO (Phase 1+):
 *   - Electronic Signature (RM0008 Ch.30 — dùng cho lệnh diag `sysinfo`):
 *       FLASH_SIZE_REG_ADDR  0x1FFFF7E0UL  (uint16_t, đơn vị KB)
 *       UID_BASE_ADDR        0x1FFFF7E8UL  (96-bit Unique Device ID: 3 x uint32_t)
 *   - Peripheral base addresses:
 *       FLASH_R_BASE, AFIO_BASE, EXTI_BASE, GPIOA..GPIOD_BASE,
 *       TIM1..TIM4_BASE, USART1_BASE, DMA1_BASE, ADC1_BASE,
 *       I2C1_BASE, SPI1_BASE, RTC_BASE, BKP_BASE, IWDG_BASE, PWR_BASE, USB_BASE
 */

#endif /* REG_MEMORY_MAP_H */
