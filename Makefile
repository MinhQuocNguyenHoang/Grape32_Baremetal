# ==============================================================================
# Grape32 Unleashed (STM32F103RCT6) — Bare-Metal Mini-BSP Makefile (Linux)
# 100% Hand-Written Registers, C11 Freestanding, Zero-CMSIS / Zero-HAL / Zero-LL
# ==============================================================================

TARGET          ?= grape32_bsp
BUILD_TYPE      ?= debug
TOOLCHAIN       ?= arm-none-eabi-

CC              := $(TOOLCHAIN)gcc
AS              := $(TOOLCHAIN)gcc
OBJCOPY         := $(TOOLCHAIN)objcopy
OBJDUMP         := $(TOOLCHAIN)objdump
SIZE            := $(TOOLCHAIN)size

BUILD_DIR       := build/$(BUILD_TYPE)
OBJ_DIR         := $(BUILD_DIR)/obj

ELF             := $(BUILD_DIR)/$(TARGET).elf
BIN             := $(BUILD_DIR)/$(TARGET).bin
HEX             := $(BUILD_DIR)/$(TARGET).hex
LST             := $(BUILD_DIR)/$(TARGET).lst
MAP             := $(BUILD_DIR)/$(TARGET).map

LINKER_SCRIPT   := boot/stm32f103rc.ld

# Pretty output by default; run `make V=1` for full compiler commands
ifeq ($(V),1)
Q :=
else
Q := @
endif

# ==============================================================================
# Sources — Uncomment each module progressively as you implement each Phase
# ==============================================================================
# --- Phase 0: Bring-up (Boot + Reg + Blink) ---
C_SRCS := \
	boot/startup.c \
	core/mem.c \
	app/main.c

# --- Phase 1: Clock 72MHz, SysTick/DWT, Fault Dump, USART1 & Diag Shell ---
# C_SRCS += \
# 	core/fault.c \
# 	core/time.c \
# 	core/ringbuf.c \
# 	core/log.c \
# 	drivers/hal/rcc.c \
# 	drivers/hal/afio.c \
# 	drivers/hal/gpio.c \
# 	drivers/hal/usart.c \
# 	drivers/bsp/board.c \
# 	drivers/bsp/led.c \
# 	app/diag_shell/diag_shell.c

# --- Phase 2: EXTI, Timers, PWM & DMA1 ---
# C_SRCS += \
# 	drivers/hal/exti.c \
# 	drivers/hal/tim.c \
# 	drivers/hal/dma.c \
# 	drivers/bsp/button.c \
# 	drivers/bsp/rgb.c \
# 	drivers/bsp/buzzer.c \
# 	drivers/bsp/servo.c

# --- Phase 3: ADC1 + DMA & Sensors (Analog + DHT11) ---
# C_SRCS += \
# 	drivers/hal/adc.c \
# 	drivers/bsp/sensors_analog.c \
# 	drivers/bsp/dht11.c

# --- Phase 4: I2C1 (DS1307, 24Cxx), RTC, IWDG & PWR ---
# C_SRCS += \
# 	drivers/hal/i2c.c \
# 	drivers/hal/rtc.c \
# 	drivers/hal/iwdg.c \
# 	drivers/hal/pwr.c \
# 	drivers/bsp/ds1307.c \
# 	drivers/bsp/eeprom_24c.c

# --- Phase 5: SPI1 (W25Q32 Flash, MCP4921 DAC, MicroSD) & Shared Display ---
# C_SRCS += \
# 	drivers/hal/spi.c \
# 	drivers/bsp/w25q32.c \
# 	drivers/bsp/mcp4921.c \
# 	drivers/bsp/sdcard.c \
# 	drivers/bsp/seg7.c \
# 	drivers/bsp/lcd1602.c

# --- Phase 6: Internal Flash & Custom Bootloader ---
# C_SRCS += \
# 	drivers/hal/flash.c

# --- Phase 7: USB 2.0 FS Device (Pure Register) ---
# C_SRCS += \
# 	drivers/hal/usb.c

ASM_SRCS :=

# ==============================================================================
# Include directories
# ==============================================================================
INC_DIRS := \
	drivers/reg \
	drivers/hal \
	drivers/bsp \
	core \
	app/diag_shell

INCLUDES := $(addprefix -I,$(INC_DIRS))

# ==============================================================================
# Compiler & Linker Flags
# ==============================================================================
MCU_FLAGS := \
	-mcpu=cortex-m3 \
	-mthumb \
	-mfloat-abi=soft

ifeq ($(BUILD_TYPE),release)
OPT_FLAGS := -O2 -g0 -DNDEBUG
else ifeq ($(BUILD_TYPE),debug)
OPT_FLAGS := -Og -g3 -DDEBUG
else
$(error Invalid BUILD_TYPE '$(BUILD_TYPE)'. Use 'debug' or 'release')
endif

WARN_FLAGS := \
	-Wall \
	-Wextra \
	-Wpedantic \
	-Wshadow \
	-Wconversion \
	-Wstrict-prototypes \
	-Werror

CFLAGS := \
	$(MCU_FLAGS) \
	-std=c11 \
	-ffreestanding \
	-fno-builtin \
	-ffunction-sections \
	-fdata-sections \
	-fno-common \
	$(OPT_FLAGS) \
	$(WARN_FLAGS) \
	$(INCLUDES) \
	-MMD -MP

ASFLAGS := \
	$(MCU_FLAGS) \
	$(OPT_FLAGS) \
	$(INCLUDES) \
	-MMD -MP

LDFLAGS := \
	$(MCU_FLAGS) \
	-nostdlib \
	-Wl,--gc-sections \
	-Wl,--print-memory-usage \
	-Wl,-Map=$(MAP) \
	-T$(LINKER_SCRIPT)

# Link only libgcc (compiler runtime helpers like 64-bit div/mod), NO libc!
LDLIBS := -lgcc

# ==============================================================================
# Objects & Auto-Dependencies
# ==============================================================================
C_OBJS   := $(patsubst %.c,$(OBJ_DIR)/%.o,$(C_SRCS))
ASM_OBJS := $(patsubst %.S,$(OBJ_DIR)/%.o,$(ASM_SRCS))
OBJS     := $(C_OBJS) $(ASM_OBJS)
DEPS     := $(OBJS:.o=.d)

# ==============================================================================
# Build Rules
# ==============================================================================
.PHONY: all release size check flash flash-cubeprog flash-jlink flash-openocd debug serial setup-udev format format-check clean distclean help

all: $(ELF) $(BIN) $(HEX) $(LST) size

release:
	$(Q)$(MAKE) BUILD_TYPE=release all

$(ELF): $(OBJS) $(LINKER_SCRIPT)
	@echo "[LD]      $@"
	$(Q)mkdir -p $(dir $@)
	$(Q)$(CC) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

$(BIN): $(ELF)
	@echo "[OBJCOPY] $@"
	$(Q)$(OBJCOPY) -O binary $< $@

$(HEX): $(ELF)
	@echo "[OBJCOPY] $@"
	$(Q)$(OBJCOPY) -O ihex $< $@

$(LST): $(ELF)
	@echo "[OBJDUMP] $@"
	$(Q)$(OBJDUMP) -d -S $< > $@

$(OBJ_DIR)/%.o: %.c
	@echo "[CC]      $<"
	$(Q)mkdir -p $(dir $@)
	$(Q)$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.S
	@echo "[AS]      $<"
	$(Q)mkdir -p $(dir $@)
	$(Q)$(AS) $(ASFLAGS) -c $< -o $@

size: $(ELF)
	$(Q)$(SIZE) --format=berkeley $<

# ==============================================================================
# Utility Targets (Linux)
# ==============================================================================
check: $(ELF) $(BIN)
	./scripts/check_elf.py --elf $(ELF) --bin $(BIN)

CUBEPROG_PORT ?= JLINK
FLASH_ADDR    ?= 0x08000000

flash: flash-cubeprog

flash-cubeprog: $(BIN)
	./scripts/flash_cubeprog.sh $(BIN) $(FLASH_ADDR) $(CUBEPROG_PORT)

flash-jlink: $(BIN)
	./scripts/flash_jlink.sh $(BIN)

flash-openocd: $(ELF)
	./scripts/flash_openocd.sh $(ELF)

debug: $(ELF)
	./scripts/debug_jlink.sh $(ELF)

PORT ?= /dev/ttyACM0
BAUD ?= 115200
serial:
	./scripts/serial.sh $(PORT) $(BAUD)

setup-udev:
	./scripts/setup_udev.sh

FORMAT_DIRS  := boot core drivers app
FORMAT_FILES := $(shell find $(FORMAT_DIRS) -type f \( -name '*.c' -o -name '*.h' \))

format:
	@echo "[FORMAT]  clang-format ($(words $(FORMAT_FILES)) files)"
	$(Q)clang-format -i $(FORMAT_FILES)

format-check:
	@echo "[FORMAT]  checking ($(words $(FORMAT_FILES)) files)"
	$(Q)clang-format --dry-run --Werror $(FORMAT_FILES)

clean:
	@echo "[CLEAN]   $(BUILD_DIR)"
	$(Q)rm -rf $(BUILD_DIR)

distclean:
	@echo "[CLEAN]   build/"
	$(Q)rm -rf build

help:
	@echo "Grape32 Unleashed Bare-Metal Makefile"
	@echo ""
	@echo "Usage:"
	@echo "  make                 Build debug firmware (build/debug/)"
	@echo "  make release         Build release firmware (build/release/)"
	@echo "  make V=1             Build with full compiler/linker commands"
	@echo "  make check           Verify ELF/BIN with scripts/check_elf.py"
	@echo "  make flash           Flash .bin via STM32CubeProgrammer (CUBEPROG_PORT=$(CUBEPROG_PORT))"
	@echo "  make flash-jlink     Flash .bin via SEGGER J-Link OB (scripts/flash_jlink.sh)"
	@echo "  make flash-openocd   Flash .elf via ST-Link/OpenOCD"
	@echo "  make debug           Start J-Link GDB Server and attach GDB"
	@echo "  make serial          Open UART1 VCP console (PORT=$(PORT) BAUD=$(BAUD))"
	@echo "  make setup-udev      One-time install of Linux udev rules (J-Link & ST-Link)"
	@echo "  make format          Auto-format all .c/.h files with clang-format"
	@echo "  make format-check    Check formatting without modifying files"
	@echo "  make clean           Remove $(BUILD_DIR)"
	@echo "  make distclean       Remove entire build/ directory"

-include $(DEPS)
