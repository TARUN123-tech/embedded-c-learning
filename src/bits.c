#include "lab.h"

static uint8_t mask(unsigned pin)
{
    /* Check before shifting, even for very large indices. */
    return pin < 8u ? (uint8_t)(1u << pin) : 0;
}

uint8_t bit_set(uint8_t value, unsigned pin)
{
    return (uint8_t)(value | mask(pin));
}

uint8_t bit_clear(uint8_t value, unsigned pin)
{
    return (uint8_t)(value & ~mask(pin));
}

uint8_t bit_toggle(uint8_t value, unsigned pin)
{
    return (uint8_t)(value ^ mask(pin));
}

bool bit_read(uint8_t value, unsigned pin)
{
    return (value & mask(pin)) != 0;
}
