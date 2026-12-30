# Smart Parking System (Arduino Uno)

A small model car park that detects which slots are occupied, shows the number of free slots, and controls separate entry and exit barriers. Built as a Computer Architecture course project.

## Features

- IR sensor in each of 3 slots
- Green LED for a free slot, red LED for an occupied one
- 16x2 I2C LCD showing the free slot count or `PARKING FULL`
- Entry barrier opens when a car is within 4 cm **and** a slot is free
- Exit barrier opens when a car is within 5 cm
- Barriers stay open for 3 seconds
- Live sensor readings on the Serial Monitor

## Entry and exit gates

The exit gate has its own ultrasonic sensor and servo, separate from the entry gate.

| Gate | Ultrasonic TRIG / ECHO | Servo signal | Range | Opens when |
|---|---|---|---|---|
| Entry | D12 / D13 | D11 | 4 cm | A car is detected and a slot is free |
| Exit | A0 / A1 | A2 | 5 cm | A car is detected, even if parking is full |

The free slot count comes from the IR sensors, so it goes up when a car leaves its slot.

## How it works

The Arduino repeats one loop:

1. **Sense:** read the IR sensors and both ultrasonic sensors.
2. **Decide:** count the free slots and check whether a car is at a gate.
3. **Act:** update the LEDs and LCD, and move a barrier if needed.

## Components

| Component | Quantity |
|---|---|
| Arduino Uno R3 and USB cable | 1 |
| Breadboard | 1 |
| IR obstacle sensor | 3 |
| HC-SR04 ultrasonic sensor | 2 |
| SG90 servo motor | 2 |
| 16x2 LCD with I2C backpack | 1 |
| Red LED | 3 |
| Green LED | 3 |
| 220 ohm resistor | 6 |
| Jumper wires | As needed |
| 4xAA battery pack (recommended for servos) | 1 |

## Wiring

| Part | Arduino pin |
|---|---|
| IR sensor OUT (slots 1, 2, 3) | D2, D3, D4 |
| Red LEDs (slots 1, 2, 3) | D5, D6, D7 |
| Green LEDs (slots 1, 2, 3) | D8, D9, D10 |
| Entry servo signal | D11 |
| Entry ultrasonic TRIG / ECHO | D12 / D13 |
| Exit ultrasonic TRIG / ECHO | A0 / A1 |
| Exit servo signal | A2 |
| LCD SDA / SCL | A4 / A5 |

- Connect each sensor's and the LCD's VCC to 5V and GND to GND.
- Wire each LED as: pin → 220 ohm resistor → long leg; short leg → GND.
- If the servos use a battery pack, connect their red wires to its positive terminal and join its negative terminal to Arduino GND.

## Setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In the Library Manager, install **LiquidCrystal I2C** (Frank de Brabander).
3. Open `smart_parking_system.ino`.
4. Select **Tools → Board → Arduino Uno** and the correct port.
5. Click **Upload**.
6. Open the Serial Monitor at **9600 baud**.

## Configuration

| Constant | Default | Meaning |
|---|---|---|
| `NUM_SLOTS` | 3 | Number of slots in use (up to 3) |
| `ENTRY_RANGE` | 4 | Entry detection distance in cm |
| `EXIT_RANGE` | 5 | Exit detection distance in cm |

## Troubleshooting

| Problem | What to try |
|---|---|
| LCD is blank | Change the address `0x27` to `0x3F`, or adjust the contrast screw |
| Slot always reads occupied | Adjust the screw on the IR sensor |
| Distance always reads 0 | Check VCC, GND, TRIG and ECHO |
| Arduino restarts when a barrier moves | Power the servos from a battery pack |
| `Permission denied` on Linux | Add your user to the `uucp` group (Arch) or `dialout` group (Debian/Ubuntu), then log in again |

## Limitations

- The program pauses while a barrier is open, so other sensors are not read during those 3 seconds.
- A car that has passed the entry gate but not yet parked is not counted, so another car could be let in for the same slot.

## Possible improvements

- Non-blocking gate timing with `millis()`
- Buzzer when parking is full (A3 is free)
- Wi-Fi status page using an ESP32
