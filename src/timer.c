#include "stm32f10x.h"
#include "timer.h"
#include "system.h"
#include "lm35.h"
#include "lightSensor.h"
#include "buzzer.h"
#include "notes.h"

// ─── TIM3 — Sensor polling every 500ms ────────────────────────────────────
// APB1 = 36MHz
// PSC = 35999 → tick = 1kHz
// ARR = 499   → period = 500ms
void timer3_init(void)
{
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

	TIM3->PSC  = 35999;
	TIM3->ARR  = 499;
	TIM3->DIER |= TIM_DIER_UIE;
	TIM3->CR1  |= TIM_CR1_CEN;

	NVIC_SetPriority(TIM3_IRQn, 1);
	NVIC_EnableIRQ(TIM3_IRQn);
}

// TIM3 ISR — reads sensors, updates g_state
void TIM3_IRQHandler(void)
{
	if ((TIM3->SR & TIM_SR_UIF) != 0)
	{
		TIM3->SR &= ~TIM_SR_UIF;

		g_state.temp = LM35_readTemp();
		g_state.lux  = BH1750_readLux();
		g_state.hot  = (g_state.temp > TEMP_THRESHOLD) ? 1 : 0;
		g_state.dark = (g_state.lux  < DARK_THRESHOLD) ? 1 : 0;
		g_state.update_ready = 1;
	}
}

// ─── TIM4 — Song note sequencer ───────────────────────────────────────────
// Period is reprogrammed per note based on note duration
// PSC = 35999 → tick = 1kHz → ARR = duration_ms directly

static const Note    *s_song      = 0;
static uint32_t       s_length    = 0;
static uint32_t       s_index     = 0;
static uint8_t        s_playing   = 0;
static uint8_t        s_gap       = 0;   // 1 = currently in inter-note gap

void timer4_init(void)
{
	RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;

	TIM4->PSC  = 35999;     // tick = 1kHz
	TIM4->ARR  = 499;       // default period — overwritten per note
	TIM4->DIER |= TIM_DIER_UIE;

	NVIC_SetPriority(TIM4_IRQn, 2);
	NVIC_EnableIRQ(TIM4_IRQn);
	// Timer starts stopped — timer4_play() enables it
}

void timer4_play(const Note *song, uint32_t length)
{
	s_song    = song;
	s_length  = length;
	s_index   = 0;
	s_gap     = 0;
	s_playing = 1;

	// Load first note immediately
	if (s_song[0].freq_hz == NOTE_REST)
		buzzer_off();
	else
		buzzer_tone(s_song[0].freq_hz);

	// Set TIM4 period to first note duration
	TIM4->ARR = s_song[0].duration_ms;
	TIM4->CNT = 0;
	TIM4->CR1 |= TIM_CR1_CEN;
}

void timer4_stop(void)
{
	s_playing = 0;
	TIM4->CR1 &= ~TIM_CR1_CEN;   // stop timer only — caller manages buzzer state
}

// TIM4 ISR — advances to next note
void TIM4_IRQHandler(void)
{
	if ((TIM4->SR & TIM_SR_UIF) != 0)
	{
		TIM4->SR &= ~TIM_SR_UIF;

		if (s_playing == 0)
			return;

		// If dark cleared — stop song immediately
		if (g_state.dark == 0)
		{
			s_playing = 0;
			TIM4->CR1 &= ~TIM_CR1_CEN;
			buzzer_off();   // song was playing — silence it
			return;
		}

		if (s_gap)
		{
			// Gap finished — move to next note
			s_gap = 0;
			s_index++;

			if (s_index >= s_length)
			{
				// Song finished — stop and silence
				s_playing = 0;
				TIM4->CR1 &= ~TIM_CR1_CEN;
				buzzer_off();
				return;
			}

			// Play next note
			if (s_song[s_index].freq_hz == NOTE_REST)
				buzzer_off();
			else
				buzzer_tone(s_song[s_index].freq_hz);

			TIM4->ARR = s_song[s_index].duration_ms;
			TIM4->CNT = 0;
		}
		else
		{
			// Note finished — start inter-note gap (20ms silence)
			buzzer_off();
			s_gap     = 1;
			TIM4->ARR = 20;
			TIM4->CNT = 0;
		}
	}
}