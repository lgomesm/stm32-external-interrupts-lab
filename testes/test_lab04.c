#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "lab04.h"

static void debounce_test(void)
{
    Lab04Debounce d = {{0}, {0}};
    assert(lab04_debounce(&d, 0, 0));
    assert(!lab04_debounce(&d, 0, 1));
    assert(!lab04_debounce(&d, 0, 199));
    assert(lab04_debounce(&d, 1, 1)); /* canal independente */
    assert(lab04_debounce(&d, 0, 200));
    assert(!lab04_debounce(&d, 3, 200));
    d.seen[2] = 1; d.last[2] = UINT32_MAX - 99u;
    assert(!lab04_debounce(&d, 2, 98));
    assert(lab04_debounce(&d, 2, 100));
}

static void modes_test(void)
{
    static const uint32_t expected[4][4] = {
        {600,240,120,60}, {240,120,60,600},
        {120,60,600,240}, {60,600,240,120}
    };
    Lab04 s;
    unsigned m, led;
    lab04_init(&s, 0);
    for (m = 0; m < 4; ++m) {
        assert(s.mode == m);
        for (led = 0; led < 4; ++led) {
            s.led = (uint8_t)led;
            assert(lab04_duration(&s) == expected[m][led]);
        }
        lab04_buttons(&s, LAB04_A1, 0);
    }
    assert(s.mode == 0);
}

static void sequence_test(void)
{
    Lab04 s;
    lab04_init(&s, 0);
    assert(lab04_led_mask(&s) == 1);
    lab04_update(&s, 599); assert(lab04_led_mask(&s) == 1);
    lab04_update(&s, 600); assert(lab04_led_mask(&s) == 0);
    lab04_update(&s, 1200); assert(lab04_led_mask(&s) == 2);
    lab04_buttons(&s, LAB04_A2, 1200);
    lab04_update(&s, 1440); assert(lab04_led_mask(&s) == 0);
    lab04_update(&s, 1680); assert(lab04_led_mask(&s) == 1);
    lab04_buttons(&s, LAB04_A2, 1680); assert(!s.reverse);
    lab04_init(&s, UINT32_MAX - 100u);
    lab04_update(&s, 499); assert(!s.on); /* estouro do contador */
}

static void flash_test(void)
{
    Lab04 s;
    unsigned i;
    lab04_init(&s, 0);
    lab04_buttons(&s, LAB04_A3, 100);
    assert(lab04_led_mask(&s) == 15);
    lab04_update(&s, 179); assert(lab04_led_mask(&s) == 15);
    for (i = 1; i <= 11; ++i) {
        lab04_update(&s, 100 + 80*i);
        assert(s.flashing);
        assert(lab04_led_mask(&s) == ((i % 2) ? 0 : 15));
    }
    lab04_buttons(&s, LAB04_A3, 1010); /* não reinicia durante animação */
    lab04_update(&s, 1060);
    assert(!s.flashing && s.led == 0 && s.on);
    assert(lab04_led_mask(&s) == 1);
    lab04_update(&s, 1559); assert(s.on);
    lab04_update(&s, 1560); assert(!s.on); /* restavam 500 ms */

    lab04_init(&s, 0);
    lab04_update(&s, 600); /* pausa na fase apagada */
    lab04_buttons(&s, LAB04_A3 | LAB04_A2, 700);
    for (i = 1; i <= 12; ++i) lab04_update(&s, 700 + 80*i);
    assert(!s.flashing && !s.on && s.reverse);
    lab04_update(&s, 2160); assert(s.led == 3 && s.on);
}

int main(void)
{
    debounce_test(); modes_test(); sequence_test(); flash_test();
    puts("OK: debounce, 4 modos, sentidos, 6 pulsos, retomada e overflow");
    return 0;
}
