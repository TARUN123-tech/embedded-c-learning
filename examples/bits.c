#include <stdio.h>
#include "lab.h"

int main(void)
{
    uint8_t flags = 0x01;
    flags = bit_set(flags, 3);
    printf("Set 3     0x%02X\n", (unsigned)flags);
    flags = bit_toggle(flags, 0);
    printf("Toggle 0  0x%02X\n", (unsigned)flags);
    printf("Read 3    %d\n", bit_read(flags, 3));
    flags = bit_clear(flags, 3);
    printf("Clear 3   0x%02X\n", (unsigned)flags);
    return 0;
}
