#ifndef TIMER_H
#define TIMER_H

#include "stm32f10x.h"
#include "buzzer.h"

// TIM3 — sensor polling every 500ms
void timer3_init(void);

// TIM4 — song note sequencer, period set per note duration
void timer4_init(void);
void timer4_play(const Note *song, uint32_t length);  // start playing a song
void timer4_stop(void);                               // stop playing immediately

#endif