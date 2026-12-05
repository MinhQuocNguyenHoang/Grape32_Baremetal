#ifndef APP_DIAG_SHELL_H
#define APP_DIAG_SHELL_H

/*
 * Diagnostic UART Shell (U-Boot / Board Bring-up style)
 *
 * TODO (Phase 1+): Xây dựng shell giao tiếp qua USART1 VCP (PB6/PB7, 115200 8N1)
 * với nhóm lệnh chuẩn đoán phần cứng:
 *   - help                         : Liệt kê lệnh
 *   - sysinfo                      : CPUID, Flash size, 96-bit UID, SYSCLK/APB1/APB2, reset cause
 *   - md <addr> [count]            : Memory Display (đọc trực tiếp thanh ghi / RAM / Flash)
 *   - mw <addr> <val>              : Memory Write   (ghi trực tiếp thanh ghi / RAM)
 *   - fault <div0|badaddr|undef>   : Kích fault có chủ đích để kiểm chứng core/fault.c
 *   - gpio / led / rgb             : Điều khiển & đọc trạng thái GPIO trên board
 *   - i2c scan | rd | wr           : Quét bus I2C1, đọc/ghi DS1307 & 24Cxx EEPROM
 *   - sflash id | erase | rw       : Kiểm tra SPI Flash W25Q32
 *   - adc | dht11 | rtc | sd       : Đọc cảm biến, đồng hồ thời gian thực, thẻ MicroSD
 */

void diag_shell_init(void);
void diag_shell_poll(void);

#endif /* APP_DIAG_SHELL_H */
