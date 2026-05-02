#include "stm32f10x.h"
#include "fan.h"

void fan_init(void)
{
	// Enable clock for GPIOA
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

	// PA6 — output push-pull 2MHz
	GPIOA->CRL &= ~(GPIO_CRL_MODE6 | GPIO_CRL_CNF6);   // clear PA6 config bits
	GPIOA->CRL |=   GPIO_CRL_MODE6_1;                  // MODE6=10 (output 2MHz), CNF6=00 (push-pull)

	// Start with fan OFF
	GPIOA->BRR = GPIO_BRR_BR6;                         // PA6 LOW → MOSFET OFF → fan OFF
}

void fan_on(void)
{
	GPIOA->BSRR = GPIO_BSRR_BS6;                       // PA6 HIGH → MOSFET ON → fan ON
}

void fan_off(void)
{
	GPIOA->BRR = GPIO_BRR_BR6;                         // PA6 LOW → MOSFET OFF → fan OFF
}
