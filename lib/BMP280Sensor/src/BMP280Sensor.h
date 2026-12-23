#pragma once

#include <Adafruit_BMP280.h>
class BMP280Sensor {
 public:
  bool begin(uint8_t address);
  float readTemperatureC();
  float readPressureHpa();

 private:
  Adafruit_BMP280 sensor;
};
