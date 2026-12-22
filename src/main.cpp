#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>

namespace {
constexpr uint8_t HALL_PIN = A0;
constexpr uint8_t BMP_I2C_ADDRESS = 0x76;
Adafruit_BMP280 bmp;
bool bmpReady = false;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.begin(115200);
  Wire.begin(D2, D1);

  bmpReady = bmp.begin(BMP_I2C_ADDRESS);
  if (!bmpReady) {
    Serial.println("BMP280 not found at I2C address 0x76");
  }
}

void loop() {
  Serial.print("OH49E analog value: ");
  Serial.println(analogRead(HALL_PIN));

  if (bmpReady) {
    Serial.print("Temperature: ");
    Serial.print(bmp.readTemperature());
    Serial.print(" C, pressure: ");
    Serial.print(bmp.readPressure() / 100.0F);
    Serial.println(" hPa");
  }

  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  delay(1000);
}
