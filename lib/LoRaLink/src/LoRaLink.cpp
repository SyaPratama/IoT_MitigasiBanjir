#include "LoRaLink.h"

bool LoRaLink::begin(uint8_t, uint8_t, uint8_t, uint8_t, uint8_t, uint32_t) {
  return false;
}

bool LoRaLink::send(const char*) {
  return false;
}

bool LoRaLink::receive(char*, size_t) {
  return false;
}
