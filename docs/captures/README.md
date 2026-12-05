# Waveform Captures (`docs/captures/`)

Thư mục này dùng để lưu ảnh chụp sóng từ **Logic Analyzer / Oscilloscope** làm bằng chứng kiểm chứng timing thực tế cho từng phase:

- `phase2_pwm_tim1_tim2.png` — Xung PWM điều khiển Servo (50 Hz) / LED RGB
- `phase3_dht11_1wire.png` — Timing start pulse 18 ms + 40-bit frame của DHT11
- `phase4_i2c_ds1307_eeprom.png` — Giao dịch I2C1 100 kHz (`START`, address, `ACK`/`NACK`, `STOP`) & bus recovery
- `phase5_spi_w25q32_jedec.png` — Sóng `SCK/MOSI/MISO/CS` đọc JEDEC ID `0x9F` từ W25Q32
- `phase5_dac_mcp4921_sine.png` — Sóng sin analog ngõ ra jack 3.5mm từ MCP4921
