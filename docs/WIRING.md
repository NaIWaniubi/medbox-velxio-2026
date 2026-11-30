# MedBox wiring

All logic uses 3.3 V. Power the FireBeetle over USB or connect 5 V to `VIN`; do not feed 5 V into a GPIO.

## Pin map

| Peripheral | Pin | FireBeetle connection |
|---|---|---|
| OLED | VCC | `3V3` |
| OLED | GND | `GND` |
| OLED | SCL | `20` / `SCL` |
| OLED | SDA | `19` / `SDA` |
| DS3231 RTC | VCC | `3V3.1` |
| DS3231 RTC | GND | `GND.1` |
| DS3231 RTC | SCL | `20.1` / `SCL.1` |
| DS3231 RTC | SDA | `19.1` / `SDA.1` |
| microSD module | VCC | `3V3` |
| microSD module | GND | `GND` |
| microSD module | SCK | `23` / `SCK` |
| microSD module | DI | `22` / `MOSI` |
| microSD module | DO | `21` / `MISO` |
| microSD module | CS | `5` |
| Push button | VCC | `3V3.1` |
| Push button | GND | `GND.1` |
| Push button | DOUT | `4` |
| Active buzzer | VCC | `3V3` |
| Active buzzer | GND | `GND` |
| Active buzzer | SIG | `8` |
| Vibration motor | VCC | `3V3.1` |
| Vibration motor | GND | `GND.1` |
| Vibration motor | SIG | `3` |

The on-board indicator is GPIO15 and needs no external wire.

## Assembly order

1. Insert the FireBeetle into the breadboard with both pin rows accessible.
2. Wire shared power first: 3V3 and GND for the OLED, buzzer and microSD module.
3. Add the I2C devices on the second power pair: RTC SDA/SCL, then OLED SDA/SCL.
4. Wire the SPI bus and CS for the microSD module.
5. Wire the button, active buzzer and vibration motor last.
6. Insert a FAT32-formatted microSD card and a coin cell in the DS3231 module.
7. Compare every connection with the table before powering the board.

## Simulator and hardware

- Velxio board: `dfrobot-firebeetle2-esp32c6`
- Arduino FQBN: `esp32:esp32:dfrobot_firebeetle2_esp32c6`
- I2C: `Wire.begin(19, 20)`
- SPI: `SPI.begin(23, 21, 22, SD_CS)` with `SD_CS = 5`
- Active buzzer: drive SIG HIGH/LOW; do not use `tone()` for pitch control.
- GPIO9 is the BOOT strap and is intentionally unused.
