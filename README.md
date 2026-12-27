# Daisy Seed 3 5-Key PWM Piano

A simple embedded C++ project for the **Electrosmith Daisy Seed** that turns five momentary pushbuttons into a playable 5-note keyboard (C4–G4) using Pulse Width Modulation (PWM) to drive a passive speaker.

## Features
* **5-Note Scale:** Plays **C4, D4, E4, F4, and G4** mapped to five physical buttons.
* **PWM Tone Generation:** Uses Hardware Timer 3 (`TIM_3`) downscaled to a 1 MHz clock to generate square-wave frequencies at a 50% duty cycle.
* **Visual & Audio Feedback:** Flashes the onboard LED and plays a startup chime on boot, and illuminates the LED whenever a note is active.
* **Note Sustain:** Holds each triggered note for a brief ~70ms decay window after a button press before automatically muting the speaker.

## Hardware Pinout

| Component | Daisy Seed Pin | Notes |
| :--- | :--- | :--- |
| **Passive Speaker** | `D17` | Driven via `TIM_3` Channel 4 PWM |
| **Button 0 (C4 - 261.63 Hz)** | `D0` | Momentary switch, active-high, external pull-down resistor |
| **Button 1 (D4 - 293.66 Hz)** | `D1` | Momentary switch, active-high, external pull-down resistor |
| **Button 2 (E4 - 329.63 Hz)** | `D2` | Momentary switch, active-high, external pull-down resistor |
| **Button 3 (F4 - 349.23 Hz)** | `D3` | Momentary switch, active-high, external pull-down resistor |
| **Button 4 (G4 - 392.00 Hz)** | `D4` | Momentary switch, active-high, external pull-down resistor |

## How It Works
1. **Initialization:** Configures the Daisy Seed hardware, initializes `TIM_3` with a prescaler of `199` (producing a 1 MHz timer clock), and sets up GPIO pins `D0`–`D4` with software debouncing (`100 Hz` update rate) and `NOPULL` configuration for external pull-down circuits.
2. **Frequency Calculation:** The `setTone()` function converts target musical frequencies into timer periods using $$\text{Period} = \frac{1,000,000}{\text{Frequency}}$$ and applies a 50% duty cycle.
3. **Main Loop:** Polls and debounces all five switches every `10ms`. Pressing a button triggers its corresponding frequency, turns on the onboard LED, and resets a `sustain` counter (`70`) that counts down by `10` per loop cycle until muting the output.