#ifndef LAB04_H
#define LAB04_H

#include <stdint.h>

/* Cada tempo é a duração de uma fase (aceso ou apagado), em ms. */
#define LAB04_DEBOUNCE_MS 200u
#define LAB04_FLASH_PHASE_MS 80u
#define LAB04_FLASH_COUNT 6u

enum { LAB04_A1 = 1u, LAB04_A2 = 2u, LAB04_A3 = 4u };

typedef struct {
    uint32_t last[3];
    uint8_t seen[3];
} Lab04Debounce;

typedef struct {
    uint32_t phase_start;
    uint32_t pause_start;
    uint32_t flash_start;
    uint8_t mode;          /* 0..3: rodízio dos tempos */
    uint8_t reverse;       /* 0: D1->D4; 1: D4->D1 */
    uint8_t led;           /* 0..3: D1..D4 */
    uint8_t on;
    uint8_t flashing;
    uint8_t flash_phase;   /* 0..11: seis fases ON e seis OFF */
} Lab04;

/* Estas funções são independentes da HAL e podem ser testadas no PC. */
int lab04_debounce(Lab04Debounce *d, unsigned button, uint32_t now);
void lab04_init(Lab04 *s, uint32_t now);
void lab04_buttons(Lab04 *s, uint8_t events, uint32_t now);
void lab04_update(Lab04 *s, uint32_t now);
uint8_t lab04_led_mask(const Lab04 *s); /* bit 0 = D1 ... bit 3 = D4 */
uint32_t lab04_duration(const Lab04 *s);

#endif
