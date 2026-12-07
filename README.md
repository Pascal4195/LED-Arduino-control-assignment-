# Switch-to-LED Truth Table Control with Arduino (Wokwi and Tinkercad Simulation)

**Author:** Praise Ndukwe, B.Eng Mechatronics Engineering, AFIT Kaduna
**Course:** _MCT423_
**Matric No:** _U23MTE1043_

## 1. Overview

This project builds and simulates two input/output control circuits. In both, four slide switches control four LEDs following a truth table:

- **SW1** turns **all four** LEDs ON.
- **SW2** turns **LED1 and LED2** ON.
- **SW3** turns **LED3 and LED4** ON (a different pair from SW2).
- **SW4** turns **all** LEDs OFF. It has priority over the other three switches.

1. **Circuit 1 (Wokwi): single Arduino.** One Arduino Uno reads the switches and drives the LEDs.
2. **Circuit 2 (Tinkercad Circuits): two Arduinos.** Arduino A reads the four switches and a light sensor and sends them over a serial wire. Arduino B receives them, applies the truth table, and drives the LEDs.

Both circuits were built by hand in the simulators.

## 2. Truth table

Switch ON = 1, LED ON = 1. LED1 and LED2 always match, and LED3 and LED4 always match.

Logic:
- LED1 = LED2 = (SW1 OR SW2) AND NOT SW4
- LED3 = LED4 = (SW1 OR SW3) AND NOT SW4

| SW1 | SW2 | SW3 | SW4 | LED1 | LED2 | LED3 | LED4 |
|---|---|---|---|---|---|---|---|
| 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 1 | 0 | 0 | 0 | 1 | 1 | 1 | 1 |
| 0 | 1 | 0 | 0 | 1 | 1 | 0 | 0 |
| 1 | 1 | 0 | 0 | 1 | 1 | 1 | 1 |
| 0 | 0 | 1 | 0 | 0 | 0 | 1 | 1 |
| 1 | 0 | 1 | 0 | 1 | 1 | 1 | 1 |
| 0 | 1 | 1 | 0 | 1 | 1 | 1 | 1 |
| 1 | 1 | 1 | 0 | 1 | 1 | 1 | 1 |
| 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| 1 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 |
| 1 | 1 | 0 | 1 | 0 | 0 | 0 | 0 |
| 0 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| 1 | 0 | 1 | 1 | 0 | 0 | 0 | 0 |
| 0 | 1 | 1 | 1 | 0 | 0 | 0 | 0 |
| 1 | 1 | 1 | 1 | 0 | 0 | 0 | 0 |

## 3. Tools used

| Tool | Used for | Link |
|---|---|---|
| Wokwi | Circuit 1 | https://wokwi.com |
| Tinkercad Circuits | Circuit 2 (it can run two Arduinos in one simulation) | https://www.tinkercad.com/circuits |
| GitHub | Hosting the code, README and report | https://github.com |

Wokwi runs one Arduino per project, which is why circuit 2 was built in Tinkercad.

## 4. Components

| Part | Circuit 1 | Circuit 2 |
|---|---|---|
| Arduino Uno | 1 | 2 |
| Slide switch | 4 | 4 (on Arduino A) |
| LED | 4 | 4 (on Arduino B) |
| 220 ohm resistor | 4 | 4 (on Arduino B) |
| Photoresistor | - | 1 (on Arduino A) |
| 10 kohm resistor | - | 1 (sensor divider, on Arduino A) |

## 5. Circuit 1: step-by-step build (Wokwi)

1. Open wokwi.com, choose **New Project**, then **Arduino Uno**.
2. Add 4 slide switches, 4 LEDs and 4 resistors with the blue **+** button. Set each resistor to 220.
3. **Switches:** connect each switch's middle pin to the Arduino pin below, and its pin 1 to GND. Leave pin 3 empty.
4. **LEDs:** connect each Arduino pin below to one end of a resistor, the other end of the resistor to the LED anode (A), and the LED cathode (C) to GND.
5. Replace the default code with `circuit1/sketch.ino`.
6. Press **Start** and test against the truth table.

| Item | Arduino pin |
|---|---|
| SW1 (all ON) | D2 |
| SW2 (LED1 + LED2) | D3 |
| SW3 (LED3 + LED4) | D4 |
| SW4 (all OFF) | D5 |
| LED1 | D8 |
| LED2 | D9 |
| LED3 | D10 |
| LED4 | D11 |

The switches use `INPUT_PULLUP`, so a pin reads LOW when its switch connects it to GND. That means "ON" is the GND side of the switch. No external pull-up resistors are needed.

## 6. Circuit 2: step-by-step build (Tinkercad)

1. In Tinkercad, choose **Create, then Circuit**.
2. Place **2 Arduino Uno R3** boards. Call them **A** (transmitter) and **B** (receiver).
3. Add 4 slide switches, 1 photoresistor, 1 resistor (10 kohm), 4 LEDs and 4 resistors (220 ohm).

**Arduino A (switches and sensor)**

| Item | Connection |
|---|---|
| SW1-SW4, middle pin | D2, D3, D4, D5 |
| SW1-SW4, side pin | GND |
| Photoresistor, leg 1 | 5V |
| Photoresistor, leg 2 | A0 and one end of the 10 kohm resistor |
| 10 kohm resistor, other end | GND |

**Arduino B (LEDs)**

| Item | Connection |
|---|---|
| D2, D3, D4, D5 (LED1 to LED4) | each through a 220 ohm resistor to an LED anode |
| LED cathodes | GND |

**Link between the boards** (hardware serial)

| From | To |
|---|---|
| A: **TX (D1)** | B: **RX (D0)** |
| A: GND | B: GND (common ground is required) |

TX always goes to RX. Connecting TX to TX will not work.

**Code:** open **Code, then Text**, pick each Arduino in the dropdown at the top of the code panel, and paste:

- Arduino A: `circuit2/transmitter/transmitter.ino`
- Arduino B: `circuit2/receiver/receiver.ino`

Open B's **Serial Monitor**, then press **Start Simulation**.

## 7. How circuit 2 works

Arduino A builds one text line, for example `1010,512`, and sends it at 9600 baud every 100 ms:

- the four digits are the states of SW1-SW4 (`1` = ON),
- the number after the comma is the light-sensor reading (0-1023).

Arduino B reads each line, checks the format, applies the truth table to set LED1-LED4, and prints the switch string, LED pattern and sensor value (marked DARK or BRIGHT) on its serial monitor. If B receives nothing for 1 second, it turns all LEDs off and prints `LINK LOST`, so a broken link is never shown as a live state.

The link uses the Arduino's built-in hardware serial port (D1 TX and D0 RX). Arduino A prints nothing else, because anything it prints would travel down the wire.

## 8. Test results

| Test | Expected | Result |
|---|---|---|
| Circuit 1: all switches OFF | all LEDs OFF | _fill in_ |
| Circuit 1: SW1 only | all LEDs ON | _fill in_ |
| Circuit 1: SW2 only | LED1, LED2 ON | _fill in_ |
| Circuit 1: SW3 only | LED3, LED4 ON | _fill in_ |
| Circuit 1: SW1 + SW4 | all LEDs OFF | _fill in_ |
| Circuit 2: SW1 only | all LEDs ON on B | _fill in_ |
| Circuit 2: SW2 only | LED1, LED2 ON on B | _fill in_ |
| Circuit 2: SW3 only | LED3, LED4 ON on B | _fill in_ |
| Circuit 2: SW4 with others ON | all LEDs OFF on B | _fill in_ |
| Circuit 2: change light level | B prints new value and DARK/BRIGHT | _fill in_ |
| Circuit 2: remove the TX to RX wire | B LEDs OFF, `LINK LOST` | _fill in_ |

## 9. Screenshots and simulation links

- Circuit 1 (Wokwi) link: https://wokwi.com/projects/482669255783467009
- Circuit 2 (Tinkercad) link: https://www.tinkercad.com/things/4usPqFKyGEe-switch-led-link-/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fthings%2F4usPqFKyGEe-smashing-bruticus-rottis&sharecode=ozNlOvN9dB_yN7lebtADpGZ0htzlSk3ibkx9RJISQHs
- Screenshots: _added to a `screenshots/` folder_

## 10. Repository structure

```
switch-led-link/
├── README.md
├── circuit1/
│   └── sketch.ino
└── circuit2/
    ├── transmitter/transmitter.ino
    └── receiver/receiver.ino
```

## 11. Troubleshooting

- **LED stays off:** check the LED direction (anode toward the resistor) and the GND connection.
- **Switch seems inverted:** expected with `INPUT_PULLUP`; ON is the GND side.
- **Receiver shows nothing:** confirm A's TX (D1) goes to B's RX (D0), that both GNDs are joined, and that each Arduino has its own code (A: transmitter, B: receiver).
- **Sensor always reads the same value:** check that the 10 kohm resistor goes to GND and that the junction goes to A0.
