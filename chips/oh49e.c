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

static void render_sensor(oh49e_state_t *chip, float field_millitesla) {
  (void)chip;
  (void)field_millitesla;
}

static void update_sensor(void *user_data) {
  (void)user_data;
}

WOKWI_CHIP_INIT {}
