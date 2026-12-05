cmake_minimum_required(VERSION 3.21)

project(grape32_bsp C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# ==============================================================================
# STM32F103RCT6 Bare-Metal Mini-BSP (100% Hand-Written Regs, Zero-CMSIS/HAL/LL)
# ==============================================================================
set(MCU_FLAGS
    -mcpu=cortex-m3
    -mthumb
    -mfloat-abi=soft
)

set(COMMON_COMPILE_FLAGS
    ${MCU_FLAGS}
    -ffreestanding
    -fno-builtin
    -ffunction-sections
    -fdata-sections
    -fno-common
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
    -Wstrict-prototypes
    -Werror
)

set(CMAKE_C_FLAGS_DEBUG   "-Og -g3 -DDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-O2 -g0 -DNDEBUG")

set(BSP_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/reg
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/hal
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers/bsp
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/app/diag_shell
)

# Uncomment each module progressively as you implement each Phase
set(BSP_SOURCES
    # --- Phase 0: Bring-up (Boot + Reg + Blink) ---
    boot/startup.c
    core/mem.c
    app/main.c

    # --- Phase 1: Clock 72MHz, SysTick/DWT, Fault Dump, USART1 & Diag Shell ---
    # core/fault.c
    # core/time.c
    # core/ringbuf.c
    # core/log.c
    # drivers/hal/rcc.c
    # drivers/hal/afio.c
    # drivers/hal/gpio.c
    # drivers/hal/usart.c
    # drivers/bsp/board.c
    # drivers/bsp/led.c
    # app/diag_shell/diag_shell.c

    # --- Phase 2: EXTI, Timers, PWM & DMA1 ---
    # drivers/hal/exti.c
    # drivers/hal/tim.c
    # drivers/hal/dma.c
    # drivers/bsp/button.c
    # drivers/bsp/rgb.c
    # drivers/bsp/buzzer.c
    # drivers/bsp/servo.c

    # --- Phase 3: ADC1 + DMA & Sensors (Analog + DHT11) ---
    # drivers/hal/adc.c
    # drivers/bsp/sensors_analog.c
    # drivers/bsp/dht11.c

    # --- Phase 4: I2C1 (DS1307, 24Cxx), RTC, IWDG & PWR ---
    # drivers/hal/i2c.c
    # drivers/hal/rtc.c
    # drivers/hal/iwdg.c
    # drivers/hal/pwr.c
    # drivers/bsp/ds1307.c
    # drivers/bsp/eeprom_24c.c

    # --- Phase 5: SPI1 (W25Q32 Flash, MCP4921 DAC, MicroSD) & Shared Display ---
    # drivers/hal/spi.c
    # drivers/bsp/w25q32.c
    # drivers/bsp/mcp4921.c
    # drivers/bsp/sdcard.c
    # drivers/bsp/seg7.c
    # drivers/bsp/lcd1602.c

    # --- Phase 6: Internal Flash & Custom Bootloader ---
    # drivers/hal/flash.c

    # --- Phase 7: USB 2.0 FS Device (Pure Register) ---
    # drivers/hal/usb.c
)

set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/boot/stm32f103rc.ld)

add_executable(grape32_bsp.elf ${BSP_SOURCES})
target_include_directories(grape32_bsp.elf PRIVATE ${BSP_INCLUDE_DIRS})
target_compile_options(grape32_bsp.elf PRIVATE ${COMMON_COMPILE_FLAGS})
target_link_options(grape32_bsp.elf PRIVATE
    ${MCU_FLAGS}
    -nostdlib
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/grape32_bsp.map
    -T${LINKER_SCRIPT}
)
# Link only libgcc (compiler runtime helpers like 64-bit div/mod), NO libc!
target_link_libraries(grape32_bsp.elf PRIVATE gcc)

set_target_properties(grape32_bsp.elf PROPERTIES
    LINK_DEPENDS ${LINKER_SCRIPT}
)

# Generate .bin, .hex, .lst and print section sizes after every build
add_custom_command(TARGET grape32_bsp.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:grape32_bsp.elf> ${CMAKE_CURRENT_BINARY_DIR}/grape32_bsp.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:grape32_bsp.elf> ${CMAKE_CURRENT_BINARY_DIR}/grape32_bsp.hex
    COMMAND ${CMAKE_OBJDUMP} -d -S     $<TARGET_FILE:grape32_bsp.elf> > ${CMAKE_CURRENT_BINARY_DIR}/grape32_bsp.lst
    COMMAND ${CMAKE_SIZE} --format=berkeley $<TARGET_FILE:grape32_bsp.elf>
    COMMENT "Generating .bin, .hex, .lst and memory usage report"
)
