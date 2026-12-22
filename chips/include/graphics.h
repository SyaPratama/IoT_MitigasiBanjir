#ifndef CHIP_GRAPHICS_H
#define CHIP_GRAPHICS_H

#include "wokwi-api.h"

#define RGB(r, g, b) (((uint32_t)(r) << 24) | ((uint32_t)(g) << 16) | \
                      ((uint32_t)(b) << 8) | 0xff)

static void gfx_pixel(uint8_t *pixels, uint32_t width, uint32_t height,
                      int32_t x, int32_t y, uint32_t color) {
  if (x < 0 || y < 0 || x >= (int32_t)width || y >= (int32_t)height) {
    return;
  }

  uint32_t offset = ((uint32_t)y * width + (uint32_t)x) * 4;
  pixels[offset] = (uint8_t)(color >> 24);
  pixels[offset + 1] = (uint8_t)(color >> 16);
  pixels[offset + 2] = (uint8_t)(color >> 8);
  pixels[offset + 3] = (uint8_t)color;
}

static void gfx_rect(uint8_t *pixels, uint32_t width, uint32_t height,
                     int32_t x, int32_t y, int32_t rect_width,
                     int32_t rect_height, uint32_t color) {
  for (int32_t row = 0; row < rect_height; row++) {
    for (int32_t column = 0; column < rect_width; column++) {
      gfx_pixel(pixels, width, height, x + column, y + row, color);
    }
  }
}

static void gfx_circle(uint8_t *pixels, uint32_t width, uint32_t height,
                       int32_t center_x, int32_t center_y, int32_t radius,
                       uint32_t color) {
  for (int32_t y = -radius; y <= radius; y++) {
    for (int32_t x = -radius; x <= radius; x++) {
      if (x * x + y * y <= radius * radius) {
        gfx_pixel(pixels, width, height, center_x + x, center_y + y, color);
      }
    }
  }
}

static void gfx_clear(uint8_t *pixels, uint32_t width, uint32_t height,
                      uint32_t color) {
  gfx_rect(pixels, width, height, 0, 0, (int32_t)width, (int32_t)height,
           color);
}

static void gfx_present(buffer_t display, uint8_t *pixels, uint32_t width,
                        uint32_t height) {
  buffer_write(display, 0, pixels, width * height * 4);
}

#endif
