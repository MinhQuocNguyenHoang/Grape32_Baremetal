#ifndef REG_STM32F103RC_H
#define REG_STM32F103RC_H

#include <stddef.h>
#include "core_cm3.h"
#include "memory_map.h"

/*
 * STM32F103RCT6 Peripheral Register Structs & Bitfields (100% Hand-Written, Zero-CMSIS)
 * Tham chiếu: RM0008
 *
 * Mẹo low-level: dùng _Static_assert(offsetof(RCC_TypeDef, APB2ENR) == 0x18, "...")
 * để trình biên dịch tự xác minh struct layout khớp tuyệt đối với RM0008!
 *
 * TODO (Phase 0):
 *   - RCC_TypeDef  (RM0008 7.3.11) & macro RCC
 *   - GPIO_TypeDef (RM0008 9.2)    & macro GPIOB (sau đó thêm A/C/D)
 *   - Bitmask RCC_APB2ENR_IOPBEN (1UL << 3)
 *
 * TODO (Phase 1+):
 *   - Enum IRQn_t (RM0008 Table 63)
 *   - FLASH_TypeDef, AFIO_TypeDef, EXTI_TypeDef, TIM_TypeDef, USART_TypeDef,
 *     DMA_Channel_TypeDef, DMA_TypeDef, ADC_TypeDef, I2C_TypeDef, SPI_TypeDef,
 *     RTC_TypeDef, BKP_TypeDef, IWDG_TypeDef, PWR_TypeDef, USB_TypeDef
 */

#endif /* REG_STM32F103RC_H */
