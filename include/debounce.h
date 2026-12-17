#ifndef DEBOUNCE_H
#define DEBOUNCE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { bool stable, candidate; uint32_t since, interval; } Debounce;
void debounce_init(Debounce *d, bool initial, uint32_t now, uint32_t interval);
/* Returns true only on a newly accepted rising edge. Sample regularly. */
bool debounce_update(Debounce *d, bool raw, uint32_t now);
typedef enum { LED_OFF, LED_ON, LED_BLINK } LedMode;
typedef struct { LedMode mode; uint32_t since; } LedFsm;
void led_step(LedFsm *f, bool pressed, uint32_t now);
bool led_output(const LedFsm *f, uint32_t now);
#endif
