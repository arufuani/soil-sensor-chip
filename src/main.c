#include "wokwi-api.h"
#include <stdlib.h>

typedef struct {
  pin_t pin_ao;
  uint32_t attr_moisture;
} chip_state_t;

static void on_timer(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  float m = attr_read_float(chip->attr_moisture);

  // Meniru sensor asli: tanah kering = tegangan tinggi
  float volt = 5.0f * (100.0f - m) / 100.0f;
  pin_dac_write(chip->pin_ao, volt);
}

void chip_init(void) {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  chip->pin_ao = pin_init("AO", ANALOG);
  chip->attr_moisture = attr_init_float("moisture", 50.0f);

  const timer_config_t cfg = { .callback = on_timer, .user_data = chip };
  timer_t t = timer_init(&cfg);
  timer_start(t, 50000, true);      // perbarui tiap 50 ms
}
// ??????
