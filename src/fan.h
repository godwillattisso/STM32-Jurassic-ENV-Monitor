#ifndef FAN_H
#define FAN_H

#include "stm32f10x.h"

// Fan connected to PA6 via MOSFET
// PA6 HIGH = MOSFET ON = fan ON
// PA6 LOW  = MOSFET OFF = fan OFF

void fan_init(void);
void fan_on(void);
void fan_off(void);

#endif
