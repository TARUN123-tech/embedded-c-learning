#include <limits.h>
#include <stdio.h>
#include "lab.h"

static unsigned long count;
#define CHECK(expr) do { \
    ++count; \
    if (!(expr)) { \
        fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #expr); \
        return 1; \
    } \
} while (0)

int main(void)
{
    /* Arithmetic reference independent of the bitwise implementation. */
    for (unsigned p = 0, weight = 1; p < 8; ++p, weight *= 2) {
        for (unsigned v = 0; v < 256; ++v) {
            bool on = (v / weight) % 2 != 0;
            CHECK(bit_read(v, p) == on);
            CHECK(bit_set(v, p) == (on ? v : v + weight));
            CHECK(bit_clear(v, p) == (on ? v - weight : v));
            CHECK(bit_toggle(v, p) == (on ? v - weight : v + weight));
        }
    }
    CHECK(bit_set(42, 8) == 42);
    CHECK(bit_clear(42, UINT_MAX) == 42);
    CHECK(bit_toggle(42, 8) == 42);
    CHECK(!bit_read(255, UINT_MAX));

    Gpio port = {0, 1, 4};
    CHECK(gpio_read(&port, 2));
    gpio_write(&port, 2, true);
    CHECK(port.out == 1);
    gpio_mode(&port, 2, true);
    CHECK(!gpio_read(&port, 2));
    gpio_mode(&port, 7, true);
    CHECK(port.dir == 0x84);
    gpio_write(&port, 7, true);
    CHECK(port.out == 0x81 && gpio_read(&port, 7));
    gpio_write(&port, 7, false);
    CHECK(port.out == 1);
    gpio_mode(&port, 2, false);
    CHECK(port.dir == 0x80 && gpio_read(&port, 2));
    gpio_mode(&port, 8, true);
    gpio_write(&port, UINT_MAX, true);
    CHECK(port.dir == 0x80 && port.out == 1 && port.in == 4);
    CHECK(!gpio_read(&port, 8));
    printf("PASS %lu checks\n", count);
    return 0;
}
