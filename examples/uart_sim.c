#include "ring_buffer.h"
#include <stdio.h>
int main(void) {
    RingBuffer rb; uint8_t v; rb_init(&rb);
    const char msg[]="UART demo";
    for(size_t i=0;i<sizeof msg-1;i++) if(!rb_push(&rb,(uint8_t)msg[i])) return 1;
    while(rb_pop(&rb,&v)) putchar(v);
    putchar('\n'); return 0;
}
