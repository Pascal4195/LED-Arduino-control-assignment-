/*
  Circuit 1 - One Arduino Uno: 4 slide switches -> 4 LEDs
  Each switch directly controls the LED with the same number.

  Switches (INPUT_PULLUP, ON = LOW): D2, D3, D4, D5
  LEDs (through 220 ohm resistors):  D8, D9, D10, D11
*/

const uint8_t SWITCH_PINS[4] = {2, 3, 4, 5};
const uint8_t LED_PINS[4]    = {8, 9, 10, 11};

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 4; i++) {
    pinMode(SWITCH_PINS[i], INPUT_PULLUP);  // no external resistor needed
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  Serial.println("Circuit 1 ready: 4 switches -> 4 LEDs");
}

void loop() {
  static uint8_t lastState = 0xFF;  // forces first print
  uint8_t state = 0;

  for (uint8_t i = 0; i < 4; i++) {
    bool on = (digitalRead(SWITCH_PINS[i]) == LOW);  // LOW = switch ON
    digitalWrite(LED_PINS[i], on ? HIGH : LOW);
    if (on) state |= (1 << i);
  }

  if (state != lastState) {  // print only when something changes
    Serial.print("Switches (SW1..SW4): ");
    for (uint8_t i = 0; i < 4; i++) Serial.print((state >> i) & 1);
    Serial.println();
    lastState = state;
  }
  delay(10);
}
