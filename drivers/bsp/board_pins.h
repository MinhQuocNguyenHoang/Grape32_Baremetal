#ifndef BSP_BOARD_PINS_H
#define BSP_BOARD_PINS_H

/*
 * Grape32 Unleashed — Verified Board Pinout Mapping
 * Đối chiếu đầy đủ + các lỗi errata trong docs/HARDWARE_PINOUT.md
 *
 * TODO (Phase 1+): Định nghĩa port/pin & mức tích cực cho các ngoại vi trên board:
 *   - LED0..LED3 : PB12..PB15 (Active HIGH)
 *   - LED RGB    : PA15 (G), PB3 (B), PB10 (R) (Active LOW, TIM2 full remap + SWJ_CFG=010)
 *   - Buttons    : PA0 (WKUP Active HIGH), PB1 (BTN1 Active LOW), PB2 (BTN2 Active LOW)
 *   - USART1 VCP : PB6 (TX), PB7 (RX) (AFIO USART1_REMAP = 1)
 *   - I2C1       : PB8 (SCL), PB9 (SDA) (AFIO I2C1_REMAP = 1) -> DS1307 (0x68), 24Cxx (0x5x)
 *   - SPI1       : PA5 (SCK), PA6 (MISO), PA7 (MOSI); CS: PA4 (SD), PB5 (W25Q32), PB4 (MCP4921)
 *   - Sensors    : PA1 (VR2), PA2 (CDS1), PA3 (LM35 = ADC1_IN3!), PB0 (DHT11)
 *   - Display    : PC0..PC11 (shared LCD 16x2 / 7-Seg qua JP1), PA9 (TIM1_CH2 contrast PWM)
 *   - Actuators  : PA8 (Servo TIM1_CH1), PA10 (Buzzer TIM1_CH3)
 */

#endif /* BSP_BOARD_PINS_H */
