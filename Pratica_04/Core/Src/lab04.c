#include "lab04.h"

int lab04_debounce(Lab04Debounce *d, unsigned button, uint32_t now)
{
    if (button >= 3u) {
        return 0;
    }
    if (d->seen[button] && (uint32_t)(now - d->last[button]) < LAB04_DEBOUNCE_MS) {
        return 0;
    }
    d->seen[button] = 1u;
    d->last[button] = now;
    return 1;
}

void lab04_init(Lab04 *s, uint32_t now)
{
    *s = (Lab04){0};
    s->phase_start = now;
    s->on = 1u; /* D1 começa aceso */
}

uint32_t lab04_duration(const Lab04 *s)
{
    static const uint32_t times[4] = {600u, 240u, 120u, 60u};
    return times[(s->led + s->mode) % 4u];
}

void lab04_buttons(Lab04 *s, uint8_t events, uint32_t now)
{
    if (events & LAB04_A1) {
        s->mode = (uint8_t)((s->mode + 1u) % 4u);
    }
    if (events & LAB04_A2) {
        s->reverse ^= 1u;
    }
    if ((events & LAB04_A3) && !s->flashing) {
        s->flashing = 1u;
        s->pause_start = now;
        s->flash_start = now;
        s->flash_phase = 0u;
    }
    /* Um novo A3 durante a animação é ignorado; A1 e A2 continuam ativos. */
}

void lab04_update(Lab04 *s, uint32_t now)
{
    if (s->flashing) {
        if ((uint32_t)(now - s->flash_start) >= LAB04_FLASH_PHASE_MS) {
            /* Avança apenas uma fase: garante seis pulsos visíveis mesmo se
               o superloop atrasar. Em condições normais a precisão é 1 ms. */
            s->flash_start = now;
            ++s->flash_phase;
            if (s->flash_phase >= LAB04_FLASH_COUNT * 2u) {
                s->flashing = 0u;
                s->phase_start += (uint32_t)(now - s->pause_start);
            }
        }
        return;
    }

    if ((uint32_t)(now - s->phase_start) >= lab04_duration(s)) {
        s->phase_start = now;
        if (s->on) {
            s->on = 0u;
        } else {
            s->led = (uint8_t)((s->led + (s->reverse ? 3u : 1u)) % 4u);
            s->on = 1u;
        }
    }
}

uint8_t lab04_led_mask(const Lab04 *s)
{
    if (s->flashing) {
        return (s->flash_phase % 2u == 0u) ? 0x0fu : 0u;
    }
    return s->on ? (uint8_t)(1u << s->led) : 0u;
}
