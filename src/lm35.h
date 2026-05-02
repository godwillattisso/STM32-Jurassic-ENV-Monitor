#ifndef LM35_H
#define LM35_H

#include "stm32f10x.h"
#include <stdint.h>

// LM35 on PA0 — ADC1 Channel 0
// Output: 10mV per degree Celsius
// Vref = 3.3V, ADC = 12-bit (0–4095)

void    LM35_init(void);
int16_t LM35_readTemp(void);   // returns temperature in degrees C

#endif
