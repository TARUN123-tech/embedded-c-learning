#include "debounce.h"
#include <stdio.h>
int main(void) {
    Debounce d; LedFsm f={LED_OFF,0};
    debounce_init(&d,false,0,20);
    for(uint32_t t=0;t<3000;t++) {
        bool raw=(t>=100 && t<200)||(t>=700 && t<800)||(t>=2200 && t<2300);
        if(debounce_update(&d,raw,t)) {
            led_step(&f,true,t);
            printf("t=%lu ms mode=%d\n",(unsigned long)t,(int)f.mode);
        }
    }
    return 0;
}
