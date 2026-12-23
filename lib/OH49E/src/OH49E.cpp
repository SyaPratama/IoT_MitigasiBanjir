#include "OH49E.h"

OH49E::OH49E(uint8_t pin) : analogPin(pin) {}

void OH49E::begin() {
}

uint16_t OH49E::readRaw() const {
  return 0;
}

float OH49E::readNormalized(uint16_t) const {
  return 0.0F;
}
