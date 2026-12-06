#include "wokwi-api.h"
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
  pin_t pin_out;
  pin_t pin_en;
  uint32_t attr_flow;
  timer_t timer;
  bool level;
} chip_state_t;

static void on_timer(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  float flow = attr_read_float(chip->attr_flow);
  bool pompaOn = pin_read(chip->pin_en);

  if (pompaOn && flow > 0.01f) {
    // YF-S201: frekuensi (Hz) = 7,5 x aliran (L/menit)
    float freq = 7.5f * flow;
    uint32_t setengah = (uint32_t)(500000.0f / freq);   // setengah periode, mikrodetik
    chip->level = !chip->level;
    pin_write(chip->pin_out, chip->level ? HIGH : LOW);
    timer_start(chip->timer, setengah, false);
  } else {
    chip->level = false;
    pin_write(chip->pin_out, LOW);
    timer_start(chip->timer, 10000, false);             // cek lagi 10 ms
  }
}

void chip_init(void) {
  chip_state_t *chip = malloc(sizeof(chip_state_t));
  chip->pin_out = pin_init("OUT", OUTPUT_LOW);
  chip->pin_en = pin_init("EN", INPUT_PULLDOWN);
  chip->attr_flow = attr_init_float("flow", 10.0f);
  chip->level = false;

  const timer_config_t cfg = { .callback = on_timer, .user_data = chip };
  chip->timer = timer_init(&cfg);
  timer_start(chip->timer, 10000, false);
}
//V2
