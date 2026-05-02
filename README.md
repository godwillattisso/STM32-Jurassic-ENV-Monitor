# STM32-Jurassic-ENV-Monitor
A bare-metal STM32F103 environmental monitoring and control system themed around Jurassic Park. Built entirely from scratch — no HAL, no RTOS, no shortcuts. Every peripheral driver, every interrupt handler, every timing calculation written by hand in C.

---

## What It Does

- Reads temperature every 500ms via LM35 analog sensor (ADC1, 8-sample averaged)
- Reads ambient light every 500ms via BH1750 digital sensor (I2C)
- Displays live data on a 16x2 I2C LCD — temperature on Row 0, light status on Row 1
- Controls a fan via MOSFET when temperature exceeds a configurable threshold
- Plays the Jurassic Park theme on startup and whenever darkness is detected
- Stops the song instantly when light is restored — fully interrupt-driven, zero blocking

---

## Architecture

The system runs across three concurrent execution contexts with no RTOS:

```
TIM3 ISR  (500ms)     -> reads LM35 + BH1750, updates shared state
TIM4 ISR  (per note)  -> advances song note by note, checks dark flag
Main Loop             -> updates LCD, controls fan — never blocks
```

A shared `volatile SystemState` struct decouples all three contexts cleanly.

---

## Hardware

| Component | Interface | MCU Pin |
|---|---|---|
| LM35 Temperature Sensor | ADC1 CH0 | PA0 |
| AI-3035-TWT-3V-R Buzzer | TIM2 CH2 PWM | PA1 |
| DC Fan via N-ch MOSFET | GPIO Output | PA6 |
| BH1750 Light Sensor | I2C1 | PB6 (SCL), PB7 (SDA) |
| HD44780 16x2 LCD (PCF8574) | I2C1 (shared bus) | PB6 (SCL), PB7 (SDA) |

**MCU:** STM32F103C8T6 (Blue Pill) @ 72MHz — bare-metal, no HAL

---

## Project Structure

```
main.c              — Init + main loop
I2C.c / .h          — Low-level I2C1 bus driver
lightSensor.c / .h  — BH1750 ambient light sensor
lcd.c / .h          — HD44780 LCD via PCF8574 I2C backpack
lm35.c / .h         — LM35 ADC temperature sensor
buzzer.c / .h       — TIM2 PWM tone generation
fan.c / .h          — MOSFET fan control
timer.c / .h        — TIM3 sensor ISR + TIM4 song sequencer ISR
system.c / .h       — Shared volatile state struct
songs.c / .h        — Jurassic Park note array
notes.h             — Note frequency defines B0 through C8
delay.c / .h        — Shared delay_ms utility
```

---

## Key Technical Details

- **I2C shared bus** — BH1750 (0x23) and LCD (0x27) on the same PB6/PB7 bus
- **ADC calibration** — hardware RSTCAL/CAL sequence executed on every power-on
- **Non-blocking audio** — TIM4 reprogrammed per note duration, checks dark flag at every note boundary for immediate stop
- **Volatile shared state** — g_state marked volatile to prevent compiler register caching across ISR boundaries
- **Modular drivers** — one .c/.h pair per peripheral, zero cross-dependencies between device layers
- **STM32 named defines** — all register access uses GPIO_CRL_MODEx, GPIO_BSRR_BSx etc. — no raw magic numbers

---

## Build and Flash

**Requirements:** Keil uVision 5, STM32F1xx CMSIS pack, ST-Link

1. Clone the repository
2. Open project in Keil uVision
3. Add all .c files to the source group
4. Build, flash, press RESET

On startup the LCD shows "Jurassic Park / Loading..." while the theme plays, then enters normal operation.

---

## Configuration

All thresholds defined in system.h:

```c
#define TEMP_THRESHOLD    25    // degrees C — fan activates above this
#define DARK_THRESHOLD    10    // lux — JP theme plays below this
```

---

## Skills Demonstrated

Bare-metal C, STM32F103, Interrupt-driven architecture, I2C protocol, ADC, PWM, Timer ISRs, Volatile shared state, Modular embedded driver design, Hardware debugging

---

## Documentation

Full Engineering Handover Package included — covers system requirements, hardware interface table, software architecture, wiring diagram, test record, and known limitations.

---

*Built for ENEL 351 — Embedded Systems Engineering*
