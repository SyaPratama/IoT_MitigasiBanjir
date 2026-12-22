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

static bmp280_state_t sensor;

static void write_u16(bmp280_state_t *chip, uint8_t address, uint16_t value) {
  chip->registers[address] = (uint8_t)value;
  chip->registers[address + 1] = (uint8_t)(value >> 8);
}

static void write_u20(bmp280_state_t *chip, uint8_t address, uint32_t value) {
  chip->registers[address] = (uint8_t)(value >> 12);
  chip->registers[address + 1] = (uint8_t)(value >> 4);
  chip->registers[address + 2] = (uint8_t)((value & 0x0f) << 4);
}

static void update_readings(bmp280_state_t *chip) {
  float temperature = attr_read_float(chip->temperature);
  float pressure = attr_read_float(chip->pressure);
  int32_t temperature_x100 = (int32_t)(temperature * 100.0f);
  int32_t target_fine = temperature_x100 * 256 / 5;
  int32_t temperature_steps = target_fine * 2048 / 32767 + 40000;
  int32_t raw_temperature = temperature_steps * 8;
  int32_t pressure_pa = (int32_t)(pressure * 100.0f);
  int64_t pressure_delta = (int64_t)pressure_pa * 32767 / 1600000;
  int32_t raw_pressure = 1048576 - (int32_t)pressure_delta;

  if (raw_temperature < 0) {
    raw_temperature = 0;
  } else if (raw_temperature > 1048575) {
    raw_temperature = 1048575;
  }

  if (raw_pressure < 0) {
    raw_pressure = 0;
  } else if (raw_pressure > 1048575) {
    raw_pressure = 1048575;
  }

  write_u20(chip, 0xf7, (uint32_t)raw_pressure);
  write_u20(chip, 0xfa, (uint32_t)raw_temperature);
}

static void render_sensor(bmp280_state_t *chip) {
  float temperature = attr_read_float(chip->temperature);
  float pressure = attr_read_float(chip->pressure);
  int32_t temperature_width = (int32_t)((temperature + 40.0f) * 96.0f / 125.0f);
  int32_t pressure_width = (int32_t)((pressure - 300.0f) * 96.0f / 800.0f);

  gfx_clear(chip->pixels, chip->width, chip->height, RGB(239, 239, 230));
  gfx_rect(chip->pixels, chip->width, chip->height, 15, 8, 114, 104,
           RGB(91, 50, 120));
  gfx_circle(chip->pixels, chip->width, chip->height, 23, 16, 4,
             RGB(207, 176, 92));
  gfx_circle(chip->pixels, chip->width, chip->height, 121, 16, 4,
             RGB(207, 176, 92));
  gfx_circle(chip->pixels, chip->width, chip->height, 23, 104, 4,
             RGB(207, 176, 92));
  gfx_circle(chip->pixels, chip->width, chip->height, 121, 104, 4,
             RGB(207, 176, 92));

  gfx_rect(chip->pixels, chip->width, chip->height, 47, 30, 50, 38,
           RGB(32, 35, 38));
  gfx_rect(chip->pixels, chip->width, chip->height, 52, 35, 40, 28,
           RGB(50, 53, 56));
  gfx_rect(chip->pixels, chip->width, chip->height, 35, 34, 8, 5,
           RGB(180, 176, 166));
  gfx_rect(chip->pixels, chip->width, chip->height, 101, 34, 8, 5,
           RGB(180, 176, 166));
  gfx_rect(chip->pixels, chip->width, chip->height, 35, 61, 8, 5,
           RGB(180, 176, 166));
  gfx_rect(chip->pixels, chip->width, chip->height, 101, 61, 8, 5,
           RGB(180, 176, 166));

  gfx_rect(chip->pixels, chip->width, chip->height, 24, 79, 96, 5,
           RGB(199, 193, 181));
  gfx_rect(chip->pixels, chip->width, chip->height, 24, 79, temperature_width,
           5, RGB(203, 112, 68));
  gfx_rect(chip->pixels, chip->width, chip->height, 24, 92, 96, 5,
           RGB(199, 193, 181));
  gfx_rect(chip->pixels, chip->width, chip->height, 24, 92, pressure_width,
           5, RGB(47, 119, 145));

  gfx_present(chip->display, chip->pixels, chip->width, chip->height);
}

static void refresh_sensor(void *user_data) {
  bmp280_state_t *chip = (bmp280_state_t *)user_data;
  update_readings(chip);
  render_sensor(chip);
}

static bool on_i2c_connect(void *user_data, uint32_t address, bool read) {
  bmp280_state_t *chip = (bmp280_state_t *)user_data;
  (void)address;
  if (!read) {
    chip->expecting_register = true;
  }
  return true;
}

static uint8_t on_i2c_read(void *user_data) {
  bmp280_state_t *chip = (bmp280_state_t *)user_data;
  update_readings(chip);
  return chip->registers[chip->register_pointer++];
}

static bool on_i2c_write(void *user_data, uint8_t data) {
  bmp280_state_t *chip = (bmp280_state_t *)user_data;
  if (chip->expecting_register) {
    chip->register_pointer = data;
    chip->expecting_register = false;
  } else {
    chip->registers[chip->register_pointer++] = data;
  }
  return true;
}

WOKWI_CHIP_INIT {
  sensor.width = 144;
  sensor.height = 120;
  sensor.display = framebuffer_init(&sensor.width, &sensor.height);
  sensor.scl = pin_init("SCL", INPUT_PULLUP);
  sensor.sda = pin_init("SDA", INPUT_PULLUP);
  pin_init("VCC", INPUT);
  pin_init("GND", INPUT);
  pin_init("CSB", INPUT);
  pin_init("SDO", INPUT);
  sensor.temperature = attr_init_float("temperature", 25.0f);
  sensor.pressure = attr_init_float("pressure", 1013.0f);

  sensor.registers[0xd0] = 0x58;
  write_u16(&sensor, 0x88, 20000);
  write_u16(&sensor, 0x8a, 32767);
  write_u16(&sensor, 0x8c, 0);
  write_u16(&sensor, 0x8e, 32767);
  for (uint8_t address = 0x90; address <= 0x9e; address += 2) {
    write_u16(&sensor, address, 0);
  }
  sensor.registers[0xf3] = 0;
  sensor.registers[0xf4] = 0x57;
  sensor.registers[0xf5] = 0;
  update_readings(&sensor);

  i2c_config_t i2c = {
      .user_data = &sensor,
      .address = 0x76,
      .scl = sensor.scl,
      .sda = sensor.sda,
      .connect = on_i2c_connect,
      .read = on_i2c_read,
      .write = on_i2c_write,
  };
  sensor.i2c = i2c_init(&i2c);

  timer_config_t timer = {
      .user_data = &sensor,
      .callback = refresh_sensor,
  };
  sensor.timer = timer_init(&timer);
  timer_start(sensor.timer, 100000, true);
  render_sensor(&sensor);
}
