#ifndef BUZZER_H
#define BUZZER_H

#include "stm32f10x.h"
#include <stdint.h>

typedef struct
{
    uint32_t freq_hz;
    uint32_t duration_ms;
} Note;

void buzzer_init(void);
void buzzer_on(void);
void buzzer_off(void);
void buzzer_tone(uint32_t freq_hz);
void buzzer_play_full(const Note *song, uint32_t length);  // blocking — startup only

#endif