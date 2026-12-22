# Wokwi custom components

The Wokwi diagram loads three local custom chips: a pinout-only Wemos D1 Mini visual, an adjustable OH49E analog sensor, and an adjustable BMP280 I2C model.

Click a sensor while the simulation is running to adjust its custom controls. The OH49E field control changes its analog output, while BMP280 controls change its I2C temperature and pressure readings at address `0x76`.

Run `make chips` after editing a chip source file to rebuild its WebAssembly model. Building requires `clang` and `wasm-ld`. Wokwi for VS Code loads each model from a `[chip.<name>]` section in `wokwi.toml`, where `<name>` matches the `chip-<name>` part type in `diagram.json`.

Wokwi does not emulate ESP8266 firmware. The Wemos custom chip is a visual pinout model only; the PlatformIO `d1_mini` firmware remains for physical hardware.
