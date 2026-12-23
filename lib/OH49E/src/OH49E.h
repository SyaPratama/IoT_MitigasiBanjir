#pragma once

#include <Arduino.h>

class OH49E {
 public:
  explicit OH49E(uint8_t pin);

  void begin();
  uint16_t readRaw() const;
  float readNormalized(uint16_t adcMaxValue) const;

 private:
  uint8_t analogPin;
};
