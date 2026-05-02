#include "stm32f10x.h"
#include "I2C.h"
#include "lightSensor.h"
#include "lcd.h"
#include "buzzer.h"
#include "songs.h"
#include "lm35.h"
#include "fan.h"
#include "delay.h"
#include "timer.h"
#include "system.h"

int main(void)
{
	// --- Init all peripherals ---------------------------------------------
	i2c_init();
	i2c_enable();
	delay_ms(200);
	LCD_init();
	BH1750_init();
	buzzer_init();
	LM35_init();
	fan_init();
	timer4_init();

	// --- Startup — play theme fully, timers not running yet --------------
	LCD_setCursor(0, 0);
	LCD_sendString("Jurassic  Park  ");
	LCD_setCursor(0, 1);
	LCD_sendString("  Loading...    ");
	buzzer_play_full(jurassic_park, jurassic_park_length);
	LCD_clear();

	// --- Start sensor polling interrupt -----------------------------------
	timer3_init();

	// --- Main loop --------------------------------------------------------
	while (1)
	{
		if (g_state.update_ready != 0)
		{
			g_state.update_ready = 0;

			// --- Fan control ----------------------------------------------
			if (g_state.hot)
				fan_on();
			else
				fan_off();

			// --- LCD Row 0 — Temperature ----------------------------------
			LCD_setCursor(0, 0);
			LCD_sendString("Temp:");
			LCD_sendInt(g_state.temp);
			LCD_sendString("C ");
			if (g_state.hot)
				LCD_sendString("! HIGH  ");
			else
				LCD_sendString("        ");

			// --- LCD Row 1 — Light status ---------------------------------
			LCD_setCursor(0, 1);
			if (g_state.dark)
				LCD_sendString("!! DANGER DARK !!");
			else
			{
				LCD_sendString("Light:");
				LCD_sendInt((int16_t)g_state.lux);
				LCD_sendString(" lux    ");
			}

			// --- Song control ---------------------------------------------
			if (g_state.dark)
			{
				if ((TIM4->CR1 & TIM_CR1_CEN) == 0)
					timer4_play(jurassic_park, jurassic_park_length);
			}
			else
			{
				timer4_stop();
				buzzer_off();
			}
		}
	}
}
