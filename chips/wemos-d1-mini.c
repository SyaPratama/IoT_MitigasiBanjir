#include "graphics.h"

static uint8_t pixels[128 * 180 * 4];

WOKWI_CHIP_INIT {
  uint32_t width = 128;
  uint32_t height = 180;
  buffer_t display = framebuffer_init(&width, &height);

  gfx_clear(pixels, width, height, RGB(239, 239, 230));

  gfx_rect(pixels, width, height, 24, 8, 80, 164, RGB(22, 75, 151));
  gfx_rect(pixels, width, height, 29, 13, 70, 154, RGB(28, 91, 174));

  for (int32_t row = 0; row < 8; row++) {
    int32_t y = 31 + row * 17;
    gfx_circle(pixels, width, height, 25, y, 4, RGB(213, 177, 86));
    gfx_circle(pixels, width, height, 103, y, 4, RGB(213, 177, 86));
    gfx_circle(pixels, width, height, 25, y, 2, RGB(107, 111, 112));
    gfx_circle(pixels, width, height, 103, y, 2, RGB(107, 111, 112));
  }

  gfx_rect(pixels, width, height, 39, 38, 50, 84, RGB(35, 38, 39));
  gfx_rect(pixels, width, height, 43, 42, 42, 76, RGB(45, 49, 50));
  gfx_rect(pixels, width, height, 48, 16, 5, 20, RGB(226, 190, 92));
  gfx_rect(pixels, width, height, 75, 16, 5, 20, RGB(226, 190, 92));
  gfx_rect(pixels, width, height, 48, 16, 32, 4, RGB(226, 190, 92));
  gfx_rect(pixels, width, height, 55, 24, 18, 4, RGB(226, 190, 92));
  gfx_rect(pixels, width, height, 55, 32, 18, 4, RGB(226, 190, 92));

  gfx_rect(pixels, width, height, 46, 147, 36, 16, RGB(188, 193, 193));
  gfx_rect(pixels, width, height, 51, 151, 26, 8, RGB(106, 112, 115));
  gfx_rect(pixels, width, height, 86, 129, 10, 8, RGB(182, 183, 177));
  gfx_rect(pixels, width, height, 34, 128, 5, 5, RGB(222, 42, 40));

  gfx_present(display, pixels, width, height);
}
