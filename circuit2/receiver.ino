/*
  Circuit 2 - Arduino B: RECEIVER (4 LEDs, truth table)
  Reads the line sent by Arduino A on the hardware serial port (RX = D0),
  applies the truth table, and drives the LEDs.

  SW1 = ALL four LEDs ON
  SW2 = LED1 and LED2 ON
  SW3 = LED3 and LED4 ON
  SW4 = ALL LEDs OFF (overrides the others)

  If nothing arrives for 1 second, all LEDs turn off ("link lost").

  LEDs (through 220 ohm resistors): D2, D3, D4, D5
  Link:  A's TX (D1)  ->  B's RX (D0)
  Common GND with Arduino A is REQUIRED.
*/

const uint8_t LED_PINS[4] = {2, 3, 4, 5};
const unsigned long LINK_TIMEOUT_MS = 1000;
const int DARK_THRESHOLD = 300;   // below this = "dark" (adjust to taste)

String line = "";
unsigned long lastReceived = 0;
bool linkLost = true;

void allLeds(bool on) {
  for (uint8_t i = 0; i < 4; i++) digitalWrite(LED_PINS[i], on ? HIGH : LOW);
}

void handleLine(const String &msg) {
  // expected: 4 chars of 0/1, a comma, then a number
  if (msg.length() < 6 || msg.charAt(4) != ',') return;

  bool sw1 = msg.charAt(0) == '1';
  bool sw2 = msg.charAt(1) == '1';
  bool sw3 = msg.charAt(2) == '1';
  bool sw4 = msg.charAt(3) == '1';

  // Truth table logic (SW4 has priority)
  bool led12 = !sw4 && (sw1 || sw2);   // LED1 and LED2
  bool led34 = !sw4 && (sw1 || sw3);   // LED3 and LED4

  digitalWrite(LED_PINS[0], led12 ? HIGH : LOW);
  digitalWrite(LED_PINS[1], led12 ? HIGH : LOW);
  digitalWrite(LED_PINS[2], led34 ? HIGH : LOW);
  digitalWrite(LED_PINS[3], led34 ? HIGH : LOW);

  int light = msg.substring(5).toInt();

  lastReceived = millis();
  linkLost = false;

  Serial.print("Switches: ");
  Serial.print(msg.substring(0, 4));
  Serial.print("  LEDs: ");
  Serial.print(led12); Serial.print(led12); Serial.print(led34); Serial.print(led34);
  Serial.print("  Light: ");
  Serial.print(light);
  Serial.println(light < DARK_THRESHOLD ? "  (DARK)" : "  (BRIGHT)");
}

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 4; i++) pinMode(LED_PINS[i], OUTPUT);
  allLeds(false);
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      handleLine(line);
      line = "";
    } else if (c != '\r') {
      line += c;
      if (line.length() > 20) line = "";  // junk protection
    }
  }

  if (!linkLost && millis() - lastReceived > LINK_TIMEOUT_MS) {
    allLeds(false);
    linkLost = true;
    Serial.println("LINK LOST - LEDs off");
  }
}
