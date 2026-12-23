#pragma once

#include <Arduino.h>

#include "BMP280Sensor.h"
#include "LoRaLink.h"
#include "OH49E.h"

class TelemetryApp {
 public:
  TelemetryApp();
  void begin();
  void loop();

 private:
  OH49E hallSensor;
  BMP280Sensor pressureSensor;
  LoRaLink radio;
  uint32_t lastSampleAt = 0;
  bool bmpReady = false;
  bool loraReady = false;
};
