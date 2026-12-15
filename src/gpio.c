#include "lab.h"

void gpio_mode(Gpio *port, unsigned pin, bool output)
{
    port->dir = output ? bit_set(port->dir, pin) : bit_clear(port->dir, pin);
}

void gpio_write(Gpio *port, unsigned pin, bool high)
{
    if (bit_read(port->dir, pin)) {
        port->out = high ? bit_set(port->out, pin) : bit_clear(port->out, pin);
    }
}

bool gpio_read(const Gpio *port, unsigned pin)
{
    uint8_t source = bit_read(port->dir, pin) ? port->out : port->in;
    return bit_read(source, pin);
}
