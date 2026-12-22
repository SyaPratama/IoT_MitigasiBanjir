#ifndef WOKWI_API_H
#define WOKWI_API_H

#include <stdbool.h>
#include <stdint.h>

typedef int32_t pin_t;
typedef uint32_t buffer_t;
typedef uint32_t timer_t;
typedef uint32_t i2c_dev_t;

enum {
  LOW = 0,
  HIGH = 1,
  INPUT = 0,
  OUTPUT = 1,
  INPUT_PULLUP = 2,
  INPUT_PULLDOWN = 3,
  ANALOG = 4,
  OUTPUT_LOW = 16,
  OUTPUT_HIGH = 17,
};

__attribute__((export_name("__wokwi_api_version_1")))
int32_t wokwi_api_version_1(void) {
  return 1;
}

typedef struct {
  void *user_data;
  uint32_t address;
  pin_t scl;
  pin_t sda;
  bool (*connect)(void *user_data, uint32_t address, bool read);
  uint8_t (*read)(void *user_data);
  bool (*write)(void *user_data, uint8_t data);
  void (*disconnect)(void *user_data);
  uint32_t reserved[8];
} i2c_config_t;

typedef struct {
  void *user_data;
  void (*callback)(void *user_data);
  uint32_t reserved[8];
} timer_config_t;

extern __attribute__((import_name("pinInit")))
pin_t pin_init(const char *name, uint32_t mode);
extern __attribute__((import_name("pinDACWrite")))
float pin_dac_write(pin_t pin, float voltage);

extern __attribute__((import_name("attrInit")))
uint32_t attr_init_float(const char *name, float default_value);
extern __attribute__((import_name("attrReadFloat")))
float attr_read_float(uint32_t attr_id);

extern __attribute__((import_name("i2cInit")))
i2c_dev_t i2c_init(const i2c_config_t *config);
extern __attribute__((import_name("timerInit")))
timer_t timer_init(const timer_config_t *config);
extern __attribute__((import_name("timerStart")))
void timer_start(timer_t timer_id, uint32_t micros, bool repeat);

extern __attribute__((import_name("framebufferInit")))
buffer_t framebuffer_init(uint32_t *pixel_width, uint32_t *pixel_height);
extern __attribute__((import_name("bufferWrite")))
void buffer_write(buffer_t buffer, uint32_t offset, uint8_t *data,
                  uint32_t data_len);

#define WOKWI_CHIP_INIT \
  __attribute__((export_name("chipInit"))) void chip_init(void)

#endif
