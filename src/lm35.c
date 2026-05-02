#include "stm32f10x.h"
#include "lm35.h"

// ─── Init ─────────────────────────────────────────────────────────────────
void LM35_init(void)
{
	// Enable clocks for GPIOA and ADC1
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_ADC1EN;

	// PA0 — analog input (MODE=00, CNF=00)
	GPIOA->CRL &= ~(GPIO_CRL_MODE0 | GPIO_CRL_CNF0);   // clear PA0 bits → analog mode

	// ADC1 config — single conversion mode
	ADC1->CR2  &= ~(ADC_CR2_CONT);

	// Max sample time on CH0 — 239.5 cycles gives LM35 time to settle
	ADC1->SMPR2 |= (ADC_SMPR2_SMP0_2 | ADC_SMPR2_SMP0_1 | ADC_SMPR2_SMP0_0);

	// Channel 0 (PA0) first in sequence
	ADC1->SQR3  &= ~(ADC_SQR3_SQ1);
	ADC1->SQR3  |=  (0x00);

	// Enable ADC
	ADC1->CR2  |= ADC_CR2_ADON;

	// Calibrate ADC — required on STM32F103 after power on
	ADC1->CR2  |= ADC_CR2_RSTCAL;
	while((ADC1->CR2 & ADC_CR2_RSTCAL) != 0)
	{
		__NOP();
	}
	ADC1->CR2  |= ADC_CR2_CAL;
	while((ADC1->CR2 & ADC_CR2_CAL) != 0)
	{
		__NOP();
	}
}

// ─── Read Temperature ─────────────────────────────────────────────────────
// Takes 8 samples and averages them to reduce noise
// LM35 formula:
//   voltage_mv = adc_value * (3300 / 4095)
//   temp_C     = voltage_mv / 10
int16_t LM35_readTemp(void)
{
	uint32_t adc_sum = 0;
	uint32_t adc_val;
	uint32_t voltage_mv;
	uint8_t  i;

	// Take 8 samples and average
	for(i = 0; i < 8; i++)
	{
		ADC1->CR2 |= ADC_CR2_ADON;                      // start conversion
		while((ADC1->SR & ADC_SR_EOC) == 0)             // wait for end of conversion
		{
			__NOP();
		}
		adc_sum += (ADC1->DR & 0x0FFF);                 // accumulate 12-bit result
	}

	adc_val    = adc_sum / 8;                           // average
	voltage_mv = (adc_val * 3300) / 4095;               // convert to mV
	return (int16_t)(voltage_mv / 10);                  // 10mV per °C
}