#include <stdio.h>
#include "lab.h"

int main(void)
{
    Gpio port = {0};
    const unsigned button = 2, led = 5;
    gpio_mode(&port, led, true);
    for (unsigned level = 0; level <= 1; ++level) {
        port.in = level ? bit_set(port.in, button) : bit_clear(port.in, button);
        gpio_write(&port, led, gpio_read(&port, button));
        printf("Button %u  LED %d  OUT 0x%02X\n", level,
               gpio_read(&port, led), (unsigned)port.out);
    }
    return 0;
}
