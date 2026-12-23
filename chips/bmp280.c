#include "graphics.h"

typedef struct {
  buffer_t display;
  timer_t timer;
  i2c_dev_t i2c;
  pin_t scl;
  pin_t sda;
  uint32_t temperature;
  uint32_t pressure;
  uint32_t width;
  uint32_t height;
  uint8_t pixels[144 * 120 * 4];
  uint8_t registers[256];
  uint8_t register_pointer;
  bool expecting_register;
} bmp280_state_t;

static void write_u16(bmp280_state_t *chip, uint8_t address, uint16_t value) {
  (void)chip;
  (void)address;
  (void)value;
}

static void write_u20(bmp280_state_t *chip, uint8_t address, uint32_t value) {
  (void)chip;
  (void)address;
  (void)value;
}

static void update_readings(bmp280_state_t *chip) {
  (void)chip;
}

static void render_sensor(bmp280_state_t *chip) {
  (void)chip;
}

static void refresh_sensor(void *user_data) {
  (void)user_data;
}

static bool on_i2c_connect(void *user_data, uint32_t address, bool read) {
  (void)user_data;
  (void)address;
  (void)read;
  return false;
}

static uint8_t on_i2c_read(void) {
  return 0;
}

static bool on_i2c_write(void *user_data, uint8_t data) {
  (void)user_data;
  (void)data;
  return false;
}

WOKWI_CHIP_INIT {}
