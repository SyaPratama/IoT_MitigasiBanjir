#include "BMP280Sensor.h"

bool BMP280Sensor::begin(uint8_t) {
  return false;
}

float BMP280Sensor::readTemperatureC() {
  return 0.0F;
}

float BMP280Sensor::readPressureHpa() {
  return 0.0F;
}
