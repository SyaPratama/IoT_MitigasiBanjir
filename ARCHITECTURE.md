# Firmware architecture

The root PlatformIO project builds two physical targets from the same
application: `d1_mini` for Wemos D1 Mini and `esp32_dev` for ESP32 DevKit.
Board pin mappings are selected in `include/board/BoardConfig.h`.

The application in `src/app` coordinates sensor readings and radio telemetry.
Reusable drivers live in PlatformIO libraries under `lib/`: `OH49E`,
`BMP280Sensor`, and `LoRaLink` (SX1278/RA-02 using Sandeep Mistry's LoRa
library). Implementations are intentionally empty templates; returned sensor
values and radio operations are placeholders.

The Wokwi simulation remains a separate PlatformIO environment, `wokwi_esp32`,
with its firmware in `src/wokwi/main.cpp` and diagram/custom chips at the
project root. Its firmware and custom-chip C files are also empty templates.
Wokwi does not emulate ESP8266 or the SX1278 radio.

## Physical wiring

| Signal | Wemos D1 Mini | ESP32 DevKit |
| --- | --- | --- |
| OH49E OUT | A0 | GPIO34 |
| BMP280 SDA | D2 | GPIO21 |
| BMP280 SCL | D1 | GPIO22 |
| LoRa SCK / MISO / MOSI | D5 / D6 / D7 | GPIO18 / GPIO19 / GPIO23 |
| LoRa CS / RESET | D8 / D0 | GPIO5 / GPIO14 |
| LoRa DIO0 | Unused (polling) | Unused (polling) |

Board pin mappings and 433 MHz are placeholders in `BoardConfig.h`; confirm
the module's actual frequency and local radio regulations before transmitting.

Build a physical target with `pio run -e d1_mini` or `pio run -e esp32_dev`.
Build the Wokwi firmware with `pio run -e wokwi_esp32`.
