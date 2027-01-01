# ATmega32 Digital Stopwatch - SEng4033 Mini-Project

A real-time digital stopwatch built on the **ATmega32** microcontroller in **AVR C** (Atmel Studio 7.0) and simulated in **Proteus 8 Professional**. It displays elapsed time in `MM:SS.t` format (minutes, seconds, and tenths of a second) on a **16x2 LCD (`LM016L`)** with **Start**, **Stop**, and **Reset** buttons.

## Features
- **0.1 s Hardware Timebase:** Uses **Timer1** in **CTC (Clear Timer on Compare Match)** mode with `TIMER1_COMPA_vect` interrupts.
- **Live Status Display:** Shows `[RDY ]`, `[RUN ]`, or `[STOP]` on row 1 and `TIME: MM:SS.t` on row 2.
- **Debounced Active-Low Buttons:** Three pushbuttons on `PORTC` using internal pull-up resistors.
- **Atomic Variable Reads:** Uses `cli()` and `sei()` when reading or resetting multi-byte counters in `main()`.

## Pin Configuration
| Component / Signal | ATmega32 Pin | Direction / Notes |
| :--- | :--- | :--- |
| LCD `D0` - `D7` | `PD0` - `PD7` (Pins 14-21) | Output (`DDRD = 0xFF`) - 8-bit data bus |
| LCD `RS` | `PB0` (Pin 1) | Output (`0` = Command, `1` = Data) |
| LCD `RW` | `PB1` (Pin 2) | Output (Held `0` for Write mode) |
| LCD `E` | `PB5` (Pin 6) | Output (High-to-low enable pulse) |
| LCD `VDD` / `VSS`, `VEE` | `+5V` / `GND` | `VEE` tied to `GND` for maximum contrast |
| Start Button | `PC0` (Pin 22) | Input with internal pull-up (active-low to `GND`) |
| Stop Button | `PC1` (Pin 23) | Input with internal pull-up (active-low to `GND`) |
| Reset Button | `PC2` (Pin 24) | Input with internal pull-up (active-low to `GND`) |

## Timer1 CTC Timing Calculation
- **System Clock (`F_CPU`):** 8 MHz (`Int.RC 8MHz`)
- **Timer1 Prescaler:** 64 (`CS11 = 1`, `CS10 = 1`)
- **Timer Tick Frequency:** `8,000,000 Hz / 64 = 125,000 Hz` (1 tick = `8 microseconds`)
- **Ticks Needed for 100 ms (0.1 s):** `0.1 s / 0.000008 s = 12,500 ticks`
- **Compare Match Register (`OCR1A`):** `12,500 - 1 = 12,499` (counts `0` to `12,499`)

## How to Run in Proteus 8
1. Open `mini-project/stopwatch/proteus/stopwatch.pdsprj` in **Proteus 8 Professional**.
2. Double-click `U1` (`ATMEGA32`) and confirm **Program File** points to `mini-project/stopwatch/firmware/stopwatch/stopwatch/Debug/stopwatch.hex` and **CKSEL Fuses** is `(0100) Int.RC 8MHz`.
3. Click **Play** at the bottom-left and test **Start** (`PC0`), **Stop** (`PC1`), and **Reset** (`PC2`).
