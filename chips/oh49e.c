#include "graphics.h"

typedef struct {
  buffer_t display;
  timer_t timer;
  pin_t output;
  uint32_t field;
  uint32_t width;
  uint32_t height;
  uint8_t pixels[100 * 120 * 4];
} oh49e_state_t;

static oh49e_state_t sensor;

static void render_sensor(oh49e_state_t *chip, float field_millitesla) {
  gfx_clear(chip->pixels, chip->width, chip->height, RGB(239, 239, 230));

  gfx_rect(chip->pixels, chip->width, chip->height, 25, 16, 50, 42,
           RGB(23, 24, 25));
  gfx_rect(chip->pixels, chip->width, chip->height, 31, 10, 38, 6,
           RGB(23, 24, 25));
  gfx_rect(chip->pixels, chip->width, chip->height, 20, 25, 5, 26,
           RGB(23, 24, 25));
  gfx_rect(chip->pixels, chip->width, chip->height, 75, 25, 5, 26,
           RGB(23, 24, 25));

  gfx_rect(chip->pixels, chip->width, chip->height, 34, 57, 4, 44,
           RGB(168, 168, 162));
  gfx_rect(chip->pixels, chip->width, chip->height, 48, 57, 4, 44,
           RGB(168, 168, 162));
  gfx_rect(chip->pixels, chip->width, chip->height, 62, 57, 4, 44,
           RGB(168, 168, 162));

  int32_t center = 50;
  int32_t magnitude = (int32_t)(field_millitesla * 0.7f);
  int32_t indicator = center + magnitude;
  gfx_rect(chip->pixels, chip->width, chip->height, 10, 109, 80, 4,
           RGB(194, 194, 185));
  gfx_rect(chip->pixels, chip->width, chip->height, 10, 109, indicator, 4,
           RGB(170, 88, 52));
  gfx_present(chip->display, chip->pixels, chip->width, chip->height);
}

static void update_sensor(void *user_data) {
  oh49e_state_t *chip = (oh49e_state_t *)user_data;
  float field_millitesla = attr_read_float(chip->field);
  float voltage = 1.65f + field_millitesla * 0.014f;

  if (voltage < 0.0f) {
    voltage = 0.0f;
  } else if (voltage > 3.3f) {
    voltage = 3.3f;
  }

  pin_dac_write(chip->output, voltage);
  render_sensor(chip, field_millitesla);
}

WOKWI_CHIP_INIT {
  sensor.width = 100;
  sensor.height = 120;
  sensor.display = framebuffer_init(&sensor.width, &sensor.height);
  sensor.output = pin_init("OUT", ANALOG);
  sensor.field = attr_init_float("magneticField", 0.0f);

  timer_config_t config = {
      .user_data = &sensor,
      .callback = update_sensor,
  };
  sensor.timer = timer_init(&config);
  timer_start(sensor.timer, 20000, true);
  update_sensor(&sensor);
}
