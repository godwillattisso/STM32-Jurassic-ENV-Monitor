// Routines for Buzzer PWM operations
// GT-111P Magnetic Buzzer on PA1 (TIM2_CH2)
#include "stm32f10x.h"
#include "buzzer.h"
#include "notes.h"

#define BUZZER_PSC   (72 - 1)
#define BUZZER_ARR   (488 - 1)
#define BUZZER_DUTY  (244)

void buzzer_init(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

	GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);
	GPIOA->CRL |=  (GPIO_CRL_CNF1_1 | GPIO_CRL_MODE1);  // AF push-pull 50MHz

	TIM2->PSC   = BUZZER_PSC;
	TIM2->ARR   = BUZZER_ARR;
	TIM2->CCR2  = 0;

	TIM2->CCMR1 &= ~TIM_CCMR1_OC2M;
	TIM2->CCMR1 |=  TIM_CCMR1_OC2M_2 | TIM_CCMR1_OC2M_1;
	TIM2->CCMR1 |=  TIM_CCMR1_OC2PE;

	TIM2->CCER  |=  TIM_CCER_CC2E;
	TIM2->CR1   |=  TIM_CR1_ARPE;
	TIM2->CR1   |=  TIM_CR1_CEN;
}

void buzzer_on(void)
{
	TIM2->CCR2 = BUZZER_DUTY;
}

void buzzer_off(void)
{
	TIM2->CCR2 = 0;
}

void buzzer_tone(uint32_t freq_hz)
{
	if (freq_hz < 200)  freq_hz = 200;
	if (freq_hz > 4000) freq_hz = 4000;

	TIM2->ARR  = (1000000 / freq_hz) - 1;
	TIM2->CCR2 = (TIM2->ARR * 75) / 100;
}

// --- Blocking play — used only at startup --------------------------------
void buzzer_play_full(const Note *song, uint32_t length)
{
	uint32_t i, d;

	for (i = 0; i < length; i++)
	{
		if (song[i].freq_hz == NOTE_REST)
			buzzer_off();
		else
			buzzer_tone(song[i].freq_hz);

		for (d = 0; d < song[i].duration_ms; d++)
		{
			for (volatile uint32_t j = 0; j < 8000; j++) { __NOP(); }
		}

		buzzer_off();
		for (d = 0; d < 20; d++)
		{
			for (volatile uint32_t j = 0; j < 8000; j++) { __NOP(); }
		}
	}

	buzzer_off();
}