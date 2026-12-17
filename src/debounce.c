#include "debounce.h"
void debounce_init(Debounce *d, bool initial, uint32_t now, uint32_t interval) {
    *d = (Debounce){initial, initial, now, interval};
}
bool debounce_update(Debounce *d, bool raw, uint32_t now) {
    if (raw != d->candidate) { d->candidate = raw; d->since = now; }
    if (d->stable != d->candidate && (uint32_t)(now - d->since) >= d->interval) {
        d->stable = d->candidate;
        return d->stable;
    }
    return false;
}
void led_step(LedFsm *f, bool pressed, uint32_t now) {
    if (pressed) { f->mode = (LedMode)((f->mode + 1) % 3); f->since = now; }
}
bool led_output(const LedFsm *f, uint32_t now) {
    return f->mode == LED_ON || (f->mode == LED_BLINK && ((uint32_t)(now - f->since) / 500u) % 2u == 0u);
}
