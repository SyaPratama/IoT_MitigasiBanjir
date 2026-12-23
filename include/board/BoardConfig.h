#pragma once

#include <Arduino.h>

namespace board_config {

constexpr uint8_t BMP280_I2C_ADDRESS = 0x76;
constexpr uint32_t LORA_FREQUENCY_HZ = 433000000UL;

#if defined(ARDUINO_ARCH_ESP8266)
constexpr uint8_t OH49E_PIN = A0;
constexpr uint16_t ADC_MAX_VALUE = 1023;
constexpr uint8_t I2C_SDA_PIN = D2;
constexpr uint8_t I2C_SCL_PIN = D1;
constexpr uint8_t LORA_SCK_PIN = D5;
constexpr uint8_t LORA_MISO_PIN = D6;
constexpr uint8_t LORA_MOSI_PIN = D7;
constexpr uint8_t LORA_CS_PIN = D8;
constexpr uint8_t LORA_RESET_PIN = D0;
#elif defined(ARDUINO_ARCH_ESP32)
constexpr uint8_t OH49E_PIN = 34;
constexpr uint16_t ADC_MAX_VALUE = 4095;
constexpr uint8_t I2C_SDA_PIN = 21;
constexpr uint8_t I2C_SCL_PIN = 22;
constexpr uint8_t LORA_SCK_PIN = 18;
constexpr uint8_t LORA_MISO_PIN = 19;
constexpr uint8_t LORA_MOSI_PIN = 23;
constexpr uint8_t LORA_CS_PIN = 5;
constexpr uint8_t LORA_RESET_PIN = 14;
#else
#error "Unsupported board architecture"
#endif

}
