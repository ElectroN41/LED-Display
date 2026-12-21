# LED Matrix Display (Arduino + Wokwi Simulation)

An Arduino Uno project that drives a MAX7219 8x8 LED matrix in the Wokwi simulator. This first stage sets up the hardware and runs a small test to confirm that the matrix, wiring and power are working before building the full display features.


## Overview

LED matrix displays are used in signboards, scoreboards, clocks and notice boards. Each LED in the grid can be switched on or off individually, so the display can show shapes, characters and animations. This project uses a MAX7219 driver chip, which controls all 64 LEDs of the matrix over just three data pins (DIN, CLK and CS), so the Arduino needs very few connections.

Because it runs in a simulator, no physical hardware is needed. The Arduino's 5V pin acts as the power supply in the simulation.

## Features of the Test Program

- Initialises the MAX7219 and sets the brightness
- **Test 1:** turns all 64 LEDs on to confirm every LED works
- **Test 2:** lights the LEDs one by one, row by row, to confirm each LED address is correct
- **Test 3:** shows a heart pattern, then fades its brightness in and out
- Prints the status of each test on the Serial Monitor

## Components

| Component | Quantity | Purpose |
|---|---|---|
| Arduino Uno | 1 | Main controller |
| MAX7219 8x8 LED matrix | 1 | Display |
| Power supply (5V from Arduino) | 1 | Powers the matrix |
| Jumper wires | 5 | Connections |

## Pin Connections

| Matrix pin | Arduino pin |
|---|---|
| VCC | 5V |
| GND | GND |
| DIN | D12 |
| CS | D10 |
| CLK | D11 |

The Arduino and the matrix share a common GND.

## Block Diagram

```
 ┌──────────────┐   DIN, CLK, CS   ┌──────────────────┐
 │ Arduino Uno  │─────────────────►│ MAX7219 8x8 LED  │
 │              │──── 5V / GND ───►│ Matrix           │
 └──────┬───────┘                  └──────────────────┘
        │
        └──► Serial Monitor (test status)
```

## How It Works

1. The Arduino sends data to the MAX7219 using the `LedControl` library.
2. The MAX7219 handles multiplexing and keeps all 64 LEDs lit without extra work from the Arduino.
3. Each row of the matrix is set with one byte, where each bit is one LED (1 = on, 0 = off).
4. The heart pattern is stored as an array of 8 bytes and written to the matrix row by row.
5. Brightness is changed through the MAX7219's intensity register (0 to 15).

## How to Run

1. Open the Wokwi link above, or create a new Arduino Uno project on [wokwi.com](https://wokwi.com).
2. Copy `sketch.ino`, `diagram.json` and `libraries.txt` into the project.
3. Click **Start Simulation**.
4. Open the **Serial Monitor** and watch the matrix.

Library used: `LedControl`.

## Test Results

| Test | Expected Output | Result |
|---|---|---|
| Serial Monitor | "Matrix initialised" and test messages shown | Pass |
| Test 1 | All 64 LEDs on | Pass |
| Test 2 | LEDs light one by one | Pass |
| Test 3 | Heart pattern appears and fades in and out | Pass |

## Real Hardware Power Note

A single MAX7219 matrix can draw up to about 320 mA at full brightness.
- One matrix can run from the Arduino over USB.
- For several matrices, use a separate 5V supply of 1 A or more, connect its GND to the Arduino GND, and keep the brightness low.


## Project Structure

```
led-display/
├── sketch.ino
├── diagram.json
├── libraries.txt
├── media/
└── README.md
```

## Future Work

- Scrolling text messages
- Animations and custom characters
- Chaining several matrices for a wider display
- Showing the time from an RTC module or messages typed on the Serial Monitor

## Author

[Your name] | [Your course / college] | [Date]
