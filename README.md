# Real-Time and Embedded Systems (SEng4033)

Coursework, laboratory implementations, and group mini-project for **SEng4033 - Real-Time and Embedded Systems** (Software Engineering, Jimma Institute of Technology).

- **Microcontroller:** Microchip/Atmel **ATmega32** (8-bit AVR, `8 MHz` internal RC oscillator)
- **Firmware Toolchain:** Atmel Studio 7.0 (`avr-gcc`, C)
- **Circuit Simulation:** Proteus 8 Professional (v8.6 SP2+)

## Repository Contents
| Folder | Description | Status |
| :--- | :--- | :--- |
| `labs/lab-01-io-and-bit-manipulation` | **Lab 1:** Digital I/O port configuration and dynamic pin direction control (`PB7` -> `PB4`) | Completed |
| `mini-project/stopwatch` | **Group Mini-Project (#8):** Digital Stopwatch using Timer1 CTC interrupts, `LM016L` LCD, and control buttons | Completed |
| `course-outline` & `lectures` | Course syllabus, reference slides, and project specification | Reference |

## Quick Start for Group Members
1. **Clone the repository:** `git clone https://github.com/DevNaolAyana/Real-Time-Embedded-Systems-SEng4033.git`
2. **Run Proteus simulation:** Open `mini-project/stopwatch/proteus/stopwatch.pdsprj` in Proteus 8, verify `U1` uses `stopwatch.hex` at `(0100) Int.RC 8MHz`, and click **Play**.
3. **Inspect or rebuild firmware:** Open `mini-project/stopwatch/firmware/stopwatch/stopwatch.atsln` in Atmel Studio 7.0 and press `F7` to compile.
