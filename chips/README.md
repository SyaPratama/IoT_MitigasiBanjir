# Wokwi custom components

The Wokwi diagram references three local custom chips: a Wemos D1 Mini, an OH49E, and a BMP280. A native ESP32 DevKit is the Wokwi simulation host because Wokwi does not emulate ESP8266 firmware.

The custom-chip C files currently contain empty template functions. They do not draw component graphics, produce OH49E analog output, or emulate BMP280 I2C behavior. The JSON pin and control metadata remains as a scaffold.

Run `pio run -e wokwi_esp32` to build the simulation firmware scaffold. Run `pio run -e d1_mini` or `pio run -e esp32_dev` to build a physical firmware scaffold. Run `make chips` after editing a chip source file to rebuild its WebAssembly model; building the models requires `clang` and `wasm-ld`. Wokwi for VS Code loads each model from a `[chip.<name>]` section in `wokwi.toml`, where `<name>` matches the `chip-<name>` part type in `diagram.json`.

Wokwi does not emulate ESP8266 firmware or the SX1278 radio.
