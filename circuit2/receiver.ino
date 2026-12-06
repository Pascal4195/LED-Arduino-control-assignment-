/*
  Circuit 2 - Arduino B: RECEIVER (4 LEDs)
  Listens to Arduino A and mirrors each switch onto the LED with
  the same number. If nothing arrives for 1 second, all LEDs turn
  off ("link lost") so a dead link is never shown as a live state.

  LEDs (through 220 ohm resistors): D2, D3, D4, D5
  Link RX (from Arduino A TX D11):  D10
  Link TX (unused, optional):       D11
  Common GND with Arduino A is REQUIRED.
*/

#include <SoftwareSerial.h>

const uint8_t LED_PINS[4] = {2, 3, 4, 5};
const unsigned long LINK_TIMEOUT_MS = 1000;
const int DARK_THRESHOLD = 300;   // below this = "dark" (adjust to taste)

SoftwareSerial link(10, 11);  // RX, TX
String line = "";
unsigned long lastReceived = 0;
bool linkLost = true;

void allLeds(bool on) {
  for (uint8_t i = 0; i < 4; i++) digitalWrite(LED_PINS[i], on ? HIGH : LOW);
}

void handleLine(const String &msg) {
  // expected: 4 chars of 0/1, a comma, then a number
  if (msg.length() < 6 || msg.charAt(4) != ',') return;

  for (uint8_t i = 0; i < 4; i++) {
    digitalWrite(LED_PINS[i], msg.charAt(i) == '1' ? HIGH : LOW);
  }
  int light = msg.substring(5).toInt();

  lastReceived = millis();
  linkLost = false;

  Serial.print("Switches: ");
  Serial.print(msg.substring(0, 4));
  Serial.print("  Light: ");
  Serial.print(light);
  Serial.println(light < DARK_THRESHOLD ? "  (DARK)" : "  (BRIGHT)");
}

void setup() {
  Serial.begin(9600);
  link.begin(9600);
  for (uint8_t i = 0; i < 4; i++) pinMode(LED_PINS[i], OUTPUT);
  allLeds(false);
  Serial.println("Receiver ready, waiting for Arduino A...");
}

void loop() {
  while (link.available()) {
    char c = link.read();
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
