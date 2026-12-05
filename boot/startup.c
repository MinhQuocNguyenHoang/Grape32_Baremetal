#include <stdint.h>

/* Linker symbols */
extern uint32_t _estack;
extern const uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

void Reset_Handler(void);
void Default_Handler(void);

/* Main function prototype */
extern int main(void);

/* Cortex-M3 Core Exception Handlers */
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* Cortex-M3 External Interrupt Handlers (STM32F103RCT6) */
void WWDG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TAMPER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Channel7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ADC1_2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USB_HP_CAN1_TX_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USB_LP_CAN1_RX0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_SCE_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI9_5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USBWakeUp_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_BRK_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_UP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_TRG_COM_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM8_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ADC3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FSMC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SDIO_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Channel4_5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

/* Vector table */
__attribute__((section(".isr_vector"), used)) const uintptr_t vector_table[] = {
    (uintptr_t)&_estack,           /* 0x000 Initial Stack Pointer (MSP) */
    (uintptr_t)Reset_Handler,      /* 0x004 Reset */
    (uintptr_t)NMI_Handler,        /* 0x008 NMI */
    (uintptr_t)HardFault_Handler,  /* 0x00C HardFault */
    (uintptr_t)MemManage_Handler,  /* 0x010 MemManage */
    (uintptr_t)BusFault_Handler,   /* 0x014 BusFault */
    (uintptr_t)UsageFault_Handler, /* 0x018 UsageFault */
    0U,                            /* 0x01C Reserved */
    0U,                            /* 0x020 Reserved */
    0U,                            /* 0x024 Reserved */
    0U,                            /* 0x028 Reserved */
    (uintptr_t)SVC_Handler,        /* 0x02C SVCall */
    (uintptr_t)DebugMon_Handler,   /* 0x030 DebugMonitor */
    0U,                            /* 0x034 Reserved */
    (uintptr_t)PendSV_Handler,     /* 0x038 PendSV */
    (uintptr_t)SysTick_Handler,    /* 0x03C SysTick */
    /* External Interrupts (IRQ 0..59) */
    (uintptr_t)WWDG_IRQHandler,            /* 0x040 IRQ 0:  WWDG */
    (uintptr_t)PVD_IRQHandler,             /* 0x044 IRQ 1:  PVD */
    (uintptr_t)TAMPER_IRQHandler,          /* 0x048 IRQ 2:  TAMPER */
    (uintptr_t)RTC_IRQHandler,             /* 0x04C IRQ 3:  RTC */
    (uintptr_t)FLASH_IRQHandler,           /* 0x050 IRQ 4:  FLASH */
    (uintptr_t)RCC_IRQHandler,             /* 0x054 IRQ 5:  RCC */
    (uintptr_t)EXTI0_IRQHandler,           /* 0x058 IRQ 6:  EXTI0 */
    (uintptr_t)EXTI1_IRQHandler,           /* 0x05C IRQ 7:  EXTI1 */
    (uintptr_t)EXTI2_IRQHandler,           /* 0x060 IRQ 8:  EXTI2 */
    (uintptr_t)EXTI3_IRQHandler,           /* 0x064 IRQ 9:  EXTI3 */
    (uintptr_t)EXTI4_IRQHandler,           /* 0x068 IRQ 10: EXTI4 */
    (uintptr_t)DMA1_Channel1_IRQHandler,   /* 0x06C IRQ 11: DMA1_Channel1 */
    (uintptr_t)DMA1_Channel2_IRQHandler,   /* 0x070 IRQ 12: DMA1_Channel2 */
    (uintptr_t)DMA1_Channel3_IRQHandler,   /* 0x074 IRQ 13: DMA1_Channel3 */
    (uintptr_t)DMA1_Channel4_IRQHandler,   /* 0x078 IRQ 14: DMA1_Channel4 */
    (uintptr_t)DMA1_Channel5_IRQHandler,   /* 0x07C IRQ 15: DMA1_Channel5 */
    (uintptr_t)DMA1_Channel6_IRQHandler,   /* 0x080 IRQ 16: DMA1_Channel6 */
    (uintptr_t)DMA1_Channel7_IRQHandler,   /* 0x084 IRQ 17: DMA1_Channel7 */
    (uintptr_t)ADC1_2_IRQHandler,          /* 0x088 IRQ 18: ADC1_2 */
    (uintptr_t)USB_HP_CAN1_TX_IRQHandler,  /* 0x08C IRQ 19: USB_HP_CAN1_TX */
    (uintptr_t)USB_LP_CAN1_RX0_IRQHandler, /* 0x090 IRQ 20: USB_LP_CAN1_RX0 */
    (uintptr_t)CAN1_RX1_IRQHandler,        /* 0x094 IRQ 21: CAN1_RX1 */
    (uintptr_t)CAN1_SCE_IRQHandler,        /* 0x098 IRQ 22: CAN1_SCE */
    (uintptr_t)EXTI9_5_IRQHandler,         /* 0x09C IRQ 23: EXTI9_5 */
    (uintptr_t)TIM1_BRK_IRQHandler,        /* 0x0A0 IRQ 24: TIM1_BRK */
    (uintptr_t)TIM1_UP_IRQHandler,         /* 0x0A4 IRQ 25: TIM1_UP */
    (uintptr_t)TIM1_TRG_COM_IRQHandler,    /* 0x0A8 IRQ 26: TIM1_TRG_COM */
    (uintptr_t)TIM1_CC_IRQHandler,         /* 0x0AC IRQ 27: TIM1_CC */
    (uintptr_t)TIM2_IRQHandler,            /* 0x0B0 IRQ 28: TIM2 */
    (uintptr_t)TIM3_IRQHandler,            /* 0x0B4 IRQ 29: TIM3 */
    (uintptr_t)TIM4_IRQHandler,            /* 0x0B8 IRQ 30: TIM4 */
    (uintptr_t)I2C1_EV_IRQHandler,         /* 0x0BC IRQ 31: I2C1_EV */
    (uintptr_t)I2C1_ER_IRQHandler,         /* 0x0C0 IRQ 32: I2C1_ER */
    (uintptr_t)I2C2_EV_IRQHandler,         /* 0x0C4 IRQ 33: I2C2_EV */
    (uintptr_t)I2C2_ER_IRQHandler,         /* 0x0C8 IRQ 34: I2C2_ER */
    (uintptr_t)SPI1_IRQHandler,            /* 0x0CC IRQ 35: SPI1 */
    (uintptr_t)SPI2_IRQHandler,            /* 0x0D0 IRQ 36: SPI2 */
    (uintptr_t)USART1_IRQHandler,          /* 0x0D4 IRQ 37: USART1 */
    (uintptr_t)USART2_IRQHandler,          /* 0x0D8 IRQ 38: USART2 */
    (uintptr_t)USART3_IRQHandler,          /* 0x0DC IRQ 39: USART3 */
    (uintptr_t)EXTI15_10_IRQHandler,       /* 0x0E0 IRQ 40: EXTI15_10 */
    (uintptr_t)RTC_Alarm_IRQHandler,       /* 0x0E4 IRQ 41: RTC_Alarm */
    (uintptr_t)USBWakeUp_IRQHandler,       /* 0x0E8 IRQ 42: USBWakeUp */
    (uintptr_t)TIM8_BRK_IRQHandler,        /* 0x0EC IRQ 43: TIM8_BRK */
    (uintptr_t)TIM8_UP_IRQHandler,         /* 0x0F0 IRQ 44: TIM8_UP */
    (uintptr_t)TIM8_TRG_COM_IRQHandler,    /* 0x0F4 IRQ 45: TIM8_TRG_COM */
    (uintptr_t)TIM8_CC_IRQHandler,         /* 0x0F8 IRQ 46: TIM8_CC */
    (uintptr_t)ADC3_IRQHandler,            /* 0x0FC IRQ 47: ADC3 */
    (uintptr_t)FSMC_IRQHandler,            /* 0x100 IRQ 48: FSMC */
    (uintptr_t)SDIO_IRQHandler,            /* 0x104 IRQ 49: SDIO */
    (uintptr_t)TIM5_IRQHandler,            /* 0x108 IRQ 50: TIM5 */
    (uintptr_t)SPI3_IRQHandler,            /* 0x10C IRQ 51: SPI3 */
    (uintptr_t)UART4_IRQHandler,           /* 0x110 IRQ 52: UART4 */
    (uintptr_t)UART5_IRQHandler,           /* 0x114 IRQ 53: UART5 */
    (uintptr_t)TIM6_IRQHandler,            /* 0x118 IRQ 54: TIM6 */
    (uintptr_t)TIM7_IRQHandler,            /* 0x11C IRQ 55: TIM7 */
    (uintptr_t)DMA2_Channel1_IRQHandler,   /* 0x120 IRQ 56: DMA2_Channel1 */
    (uintptr_t)DMA2_Channel2_IRQHandler,   /* 0x124 IRQ 57: DMA2_Channel2 */
    (uintptr_t)DMA2_Channel3_IRQHandler,   /* 0x128 IRQ 58: DMA2_Channel3 */
    (uintptr_t)DMA2_Channel4_5_IRQHandler, /* 0x12C IRQ 59: DMA2_Channel4_5 */
};

_Static_assert(sizeof(vector_table) == 76U * sizeof(uintptr_t),
               "STM32F103xC/D/E vector table must have 76 entries");

void Reset_Handler(void) {
    /* Copy .data section from FLASH to RAM */
    const uint32_t *pSrc = &_sidata;
    uint32_t *pDst = &_sdata;
    while (pDst < &_edata) {
        *pDst++ = *pSrc++;
    }

    /* Zero-initialize .bss section */
    pDst = &_sbss;
    while (pDst < &_ebss) {
        *pDst++ = 0U;
    }

    /* Call main application */
    main();

    /* Trap if main returns */
    while (1) {
    }
}

void Default_Handler(void) {
    while (1) {
    }
}
