#pragma once

#include <stddef.h>
#include <stdint.h>

class LoRaLink {
 public:
  bool begin(uint8_t sckPin, uint8_t misoPin, uint8_t mosiPin,
             uint8_t chipSelectPin, uint8_t resetPin, uint32_t frequencyHz);
  bool send(const char* payload);
  bool receive(char* buffer, size_t bufferSize);

 private:
  bool ready = false;
};
