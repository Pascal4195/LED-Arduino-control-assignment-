# Switch-to-LED Control with Arduino (Wokwi and Tinkercad Simulation)

**Author:** Praise Ndukwe, B.Eng Mechatronics Engineering, AFIT Kaduna
**Course:** _(add course code)_

## 1. Overview

This project builds and simulates two input/output control circuits:

1. **Circuit 1 (Wokwi): single Arduino.** Four slide switches directly control four LEDs on one Arduino Uno.
2. **Circuit 2 (Tinkercad Circuits): two Arduinos.** Arduino A reads four slide switches and a light sensor. Arduino B drives four LEDs. A sends the switch states to B over a serial wire, and B mirrors them on its LEDs.

Both circuits were built by hand in the simulators (no imported circuit files).

## 2. Tools used

| Tool | Used for | Link |
|---|---|---|
| Wokwi | Circuit 1 | https://wokwi.com |
| Tinkercad Circuits | Circuit 2 (it can run two Arduinos in one simulation) | https://www.tinkercad.com/circuits |
| GitHub | Hosting the code, README and report | https://github.com |

Wokwi runs one Arduino per project, which is why circuit 2 was built in Tinkercad.

## 3. Components

| Part | Circuit 1 | Circuit 2 |
|---|---|---|
| Arduino Uno | 1 | 2 |
| Slide switch | 4 | 4 (on Arduino A) |
| LED | 4 | 4 (on Arduino B) |
| 220 ohm resistor | 4 | 4 (on Arduino B) |
| Photoresistor | - | 1 (on Arduino A) |
| 10 kohm resistor | - | 1 (sensor divider, on Arduino A) |

## 4. Circuit 1: step-by-step build (Wokwi)

1. Open wokwi.com, choose **New Project**, then **Arduino Uno**.
2. Add 4 slide switches, 4 LEDs and 4 resistors with the blue **+** button. Set each resistor to 220.
3. **Switches:** connect each switch's middle pin to the Arduino pin below, and its pin 1 to GND. Leave pin 3 empty.
4. **LEDs:** connect each Arduino pin below to one end of a resistor, the other end of the resistor to the LED anode (A), and the LED cathode (C) to GND.
5. Replace the default code with `circuit1/sketch.ino`.
6. Press **Start** and test.

| Channel | Switch (middle pin) | LED (via 220 ohm) |
|---|---|---|
| 1 | D2 | D8 |
| 2 | D3 | D9 |
| 3 | D4 | D10 |
| 4 | D5 | D11 |

The switches use `INPUT_PULLUP`, so a pin reads LOW when its switch connects it to GND. That means "ON" is the GND side of the switch. No external pull-up resistors are needed.

## 5. Circuit 2: step-by-step build (Tinkercad)

1. In Tinkercad, choose **Create, then Circuit**.
2. Place **2 Arduino Uno R3** boards. Call them **A** (transmitter) and **B** (receiver).
3. Add 4 slide switches, 1 photoresistor, 1 resistor (10 kohm), 4 LEDs and 4 resistors (220 ohm).

**Arduino A (switches and sensor)**

| Item | Connection |
|---|---|
| Switch 1-4, middle pin | D2, D3, D4, D5 |
| Switch 1-4, side pin | GND |
| Photoresistor, leg 1 | 5V |
| Photoresistor, leg 2 | A0 and one end of the 10 kohm resistor |
| 10 kohm resistor, other end | GND |

**Arduino B (LEDs)**

| Item | Connection |
|---|---|
| D2, D3, D4, D5 | each through a 220 ohm resistor to an LED anode |
| LED cathodes | GND |

**Link between the boards**

| From | To |
|---|---|
| A: D11 (TX) | B: D10 (RX) |
| A: GND | B: GND (common ground is required) |

**Code:** open **Code, then Text**, pick each Arduino in the dropdown at the top of the code panel, and paste:

- Arduino A: `circuit2/transmitter/transmitter.ino`
- Arduino B: `circuit2/receiver/receiver.ino`

Open B's **Serial Monitor**, then press **Start Simulation**.

## 6. How circuit 2 works

Arduino A builds one text line, for example `1010,512`, and sends it at 9600 baud every 100 ms:

- the four digits are the states of switches 1-4 (`1` = ON),
- the number after the comma is the light-sensor reading (0-1023).

Arduino B reads each line, checks the format, sets LED 1-4 to match, and prints the switch string and sensor value (marked DARK or BRIGHT) on its serial monitor. If B receives nothing for 1 second, it turns all LEDs off and prints `LINK LOST`, so a broken link is never shown as a live state.

SoftwareSerial is used on D10/D11 so the normal USB serial (Serial Monitor) stays free for debugging.

## 7. Test results

| Test | Expected | Result |
|---|---|---|
| Circuit 1: all switches OFF | all LEDs OFF | _fill in_ |
| Circuit 1: switch 3 ON | only LED 3 ON | _fill in_ |
| Circuit 2: switches 1 and 4 ON on A | LED 1 and 4 ON on B | _fill in_ |
| Circuit 2: change light level | B prints new value and DARK/BRIGHT | _fill in_ |
| Circuit 2: remove D11 to D10 wire | B LEDs OFF, `LINK LOST` | _fill in_ |

## 8. Screenshots and simulation links

- Circuit 1 (Wokwi) link: https://wokwi.com/projects/482669255783467009
- Circuit 2 (Tinkercad) link: https://www.tinkercad.com/things/4usPqFKyGEe/editel?sharecode=ozNlOvN9dB_yN7lebtADpGZ0htzlSk3ibkx9RJISQHs
- Screenshots: _add to a `screenshots/` folder_

## 9. Repository structure

```
switch-led-link/
├── README.md
├── circuit1/
│   └── sketch.ino
└── circuit2/
    ├── transmitter/transmitter.ino
    └── receiver/receiver.ino
```

## 10. Troubleshooting

- **LED stays off:** check the LED direction (anode toward the resistor) and the GND connection.
- **Switch seems inverted:** expected with `INPUT_PULLUP`; ON is the GND side.
- **Receiver shows nothing:** confirm A's D11 goes to B's D10 and that both GNDs are joined.
- **Sensor always reads the same value:** check that the 10 kohm resistor goes to GND and that the junction goes to A0.
