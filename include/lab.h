#ifndef LAB_H
#define LAB_H
#include <stdbool.h>
#include <stdint.h>

/* Pins 0..7. Invalid indices leave values unchanged and read false. */
uint8_t bit_set(uint8_t value, unsigned pin);
uint8_t bit_clear(uint8_t value, unsigned pin);
uint8_t bit_toggle(uint8_t value, unsigned pin);
bool bit_read(uint8_t value, unsigned pin);

typedef struct {
    uint8_t dir; /* 1 selects output */
    uint8_t out; /* output latch */
    uint8_t in;  /* external input levels */
} Gpio;

void gpio_mode(Gpio *port, unsigned pin, bool output);
void gpio_write(Gpio *port, unsigned pin, bool high);
bool gpio_read(const Gpio *port, unsigned pin);
#endif
