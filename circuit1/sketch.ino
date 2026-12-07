/*
  Circuit 1 - One Arduino Uno: 4 slide switches -> 4 LEDs (truth table)

  SW1 = turns ALL four LEDs ON
  SW2 = turns LED1 and LED2 ON
  SW3 = turns LED3 and LED4 ON
  SW4 = turns ALL LEDs OFF (overrides the other switches)

  Switches (INPUT_PULLUP, ON = LOW): D2, D3, D4, D5
  LEDs (through 220 ohm resistors):  D8, D9, D10, D11
*/

const uint8_t SWITCH_PINS[4] = {2, 3, 4, 5};
const uint8_t LED_PINS[4]    = {8, 9, 10, 11};

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 4; i++) {
    pinMode(SWITCH_PINS[i], INPUT_PULLUP);
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
  Serial.println("Circuit 1 ready (truth table control)");
}

void loop() {
  static int lastCode = -1;

  bool sw1 = (digitalRead(SWITCH_PINS[0]) == LOW);
  bool sw2 = (digitalRead(SWITCH_PINS[1]) == LOW);
  bool sw3 = (digitalRead(SWITCH_PINS[2]) == LOW);
  bool sw4 = (digitalRead(SWITCH_PINS[3]) == LOW);

  // Truth table logic (SW4 has priority)
  bool led12 = !sw4 && (sw1 || sw2);   // LED1 and LED2
  bool led34 = !sw4 && (sw1 || sw3);   // LED3 and LED4

  digitalWrite(LED_PINS[0], led12 ? HIGH : LOW);
  digitalWrite(LED_PINS[1], led12 ? HIGH : LOW);
  digitalWrite(LED_PINS[2], led34 ? HIGH : LOW);
  digitalWrite(LED_PINS[3], led34 ? HIGH : LOW);

  int code = (sw1 ? 1 : 0) | (sw2 ? 2 : 0) | (sw3 ? 4 : 0) | (sw4 ? 8 : 0);
  if (code != lastCode) {              // print only when something changes
    Serial.print("SW1..SW4 = ");
    Serial.print(sw1); Serial.print(sw2); Serial.print(sw3); Serial.print(sw4);
    Serial.print("  ->  LED1..LED4 = ");
    Serial.print(led12); Serial.print(led12); Serial.print(led34); Serial.println(led34);
    lastCode = code;
  }
  delay(10);
}
