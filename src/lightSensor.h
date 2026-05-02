#ifndef LIGHTSENSOR_H
#define LIGHTSENSOR_H

#include "stm32f10x.h"
#include <stdint.h>

// I2C address — ADDR pin LOW
#define BH1750_ADDR          0x23

// Commands
#define BH1750_POWER_ON      0x01
#define BH1750_RESET         0x07
#define BH1750_CONT_HRES     0x10   // Continuous High-Resolution Mode (1 lux)

void     BH1750_init(void);
uint16_t BH1750_readLux(void);


#endif