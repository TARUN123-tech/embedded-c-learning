#include "lab.h"
#include "ring_buffer.h"
#include "debounce.h"
#include <limits.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x); return 1; } } while (0)
int main(void) {
    for (unsigned p=0;p<8;p++) {
        Gpio g={0,0x55,0xff}, other={0};
        uint8_t old=g.out;
        gpio_write(&g,p,true); gpio_write(&g,p,false);
        CHECK(g.out==old && gpio_read(&g,p));
        gpio_mode(&g,p,true); gpio_write(&g,p,true);
        CHECK(g.out==bit_set(old,p) && gpio_read(&g,p));
        gpio_mode(&g,p,false); CHECK(gpio_read(&g,p));
        gpio_mode(&g,p,true); CHECK(gpio_read(&g,p));
        gpio_write(&g,p,false); CHECK(g.out==bit_clear(old,p));
        CHECK(g.in==0xff && other.out==0 && other.dir==0);
    }
    const unsigned invalid[]={8,32,UINT_MAX};
    for(size_t i=0;i<sizeof invalid/sizeof invalid[0];i++){
        unsigned p=invalid[i];
        CHECK(bit_set(42,p)==42 && bit_clear(42,p)==42 && bit_toggle(42,p)==42 && !bit_read(255,p));
    }
    RingBuffer rb; uint8_t v=99; rb_init(&rb);
    CHECK(rb_is_empty(&rb) && !rb_pop(&rb,&v) && v==99);
    for(unsigned i=0;i<RB_CAPACITY;i++) CHECK(rb_push(&rb,(uint8_t)i));
    CHECK(rb_is_full(&rb) && !rb_push(&rb,99));
    for(unsigned i=0;i<8;i++) CHECK(rb_pop(&rb,&v) && v==i);
    for(unsigned i=0;i<8;i++) CHECK(rb_push(&rb,(uint8_t)(RB_CAPACITY+i)));
    for(unsigned i=8;i<RB_CAPACITY+8;i++) CHECK(rb_pop(&rb,&v) && v==i);
    CHECK(rb_is_empty(&rb));
    Debounce d; debounce_init(&d,false,0,20);
    CHECK(!debounce_update(&d,true,1));
    CHECK(!debounce_update(&d,false,5));
    CHECK(!debounce_update(&d,true,10));
    CHECK(!debounce_update(&d,true,29));
    CHECK(debounce_update(&d,true,30));
    CHECK(!debounce_update(&d,true,100));
    CHECK(!debounce_update(&d,false,101));
    CHECK(!debounce_update(&d,false,121));
    CHECK(!debounce_update(&d,true,122));
    CHECK(debounce_update(&d,true,142));
    debounce_init(&d,false,UINT32_MAX-10u,20);
    CHECK(!debounce_update(&d,true,UINT32_MAX-10u));
    CHECK(debounce_update(&d,true,9));
    LedFsm f={LED_OFF,0};
    CHECK(!led_output(&f,0));
    led_step(&f,true,10); CHECK(led_output(&f,10));
    led_step(&f,true,20); CHECK(led_output(&f,20) && !led_output(&f,520));
    led_step(&f,false,600); CHECK(f.mode==LED_BLINK);
    led_step(&f,true,700); CHECK(!led_output(&f,700));
    puts("PASS extended GPIO, ring buffer, debounce and FSM tests");
    return 0;
}
