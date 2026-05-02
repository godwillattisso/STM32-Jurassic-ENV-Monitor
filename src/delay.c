#include "delay.h"

// At 72 MHz ~7200 NOP cycles per ms — tune if your clock differs
void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms * 7200; i++)
        __NOP();
}
