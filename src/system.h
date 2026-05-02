#ifndef SYSTEM_H
#define SYSTEM_H

#include "stm32f10x.h"
#include <stdint.h>

// ─── Thresholds ───────────────────────────────────────────────────────────
#define TEMP_THRESHOLD    25     // degrees C — fan + alarm above this
#define DARK_THRESHOLD    10     // lux — JP theme below this

// ─── System state — written by TIM3 ISR, read by main loop ───────────────
typedef struct
{
    int16_t  temp;           // latest temperature reading in C
    uint16_t lux;            // latest light reading in lux
    uint8_t  hot;            // 1 = temp above threshold
    uint8_t  dark;           // 1 = light below threshold
    uint8_t  update_ready;   // 1 = new data available, main loop clears this
} SystemState;

// Declared volatile — modified by ISR, read by main
extern volatile SystemState g_state;

#endif
