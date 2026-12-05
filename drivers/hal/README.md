# Low-Level Peripheral Drivers (`drivers/hal/`)

Tầng driver ngoại vi trực tiếp trên struct thanh ghi tự định nghĩa trong `drivers/reg/` (không dùng ST HAL/LL/CMSIS, không `malloc`, không trạng thái ẩn).

Đặt file `.h` và `.c` cạnh nhau để tra cứu nhanh:
- **Phase 1:** `rcc.h/.c`, `afio.h/.c`, `gpio.h/.c`, `usart.h/.c`
- **Phase 2:** `exti.h/.c`, `tim.h/.c`, `dma.h/.c`
- **Phase 3:** `adc.h/.c`
- **Phase 4:** `i2c.h/.c`, `rtc.h/.c`, `iwdg.h/.c`, `pwr.h/.c`
- **Phase 5:** `spi.h/.c`
- **Phase 6:** `flash.h/.c`
- **Phase 7:** `usb.h/.c`

Khi thêm file `.c` mới, bỏ comment dòng tương ứng trong `CMakeLists.txt` ở thư mục gốc.
