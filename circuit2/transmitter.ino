/*
  Circuit 2 - Arduino A: TRANSMITTER (switches + light sensor)
  Reads 4 slide switches and a light sensor, then sends one line
  over a serial link to Arduino B every 100 ms.

  Message format:  "1010,512\n"
                    |   |
                    |   +-- light sensor reading (0-1023)
                    +------ SW1..SW4 states (1 = ON)

  Switches (INPUT_PULLUP, ON = LOW): D2, D3, D4, D5
  Light sensor output:               A0
  Link TX (to Arduino B RX):         D11
  Link RX (unused, optional):        D10
  Common GND with Arduino B is REQUIRED.
*/

#include <SoftwareSerial.h>

const uint8_t SWITCH_PINS[4] = {2, 3, 4, 5};
const uint8_t SENSOR_PIN = A0;
const unsigned long SEND_INTERVAL_MS = 100;

SoftwareSerial link(10, 11);  // RX, TX
unsigned long lastSend = 0;

void setup() {
  Serial.begin(9600);   // Serial Monitor (debug)
  link.begin(9600);     // link to Arduino B
  for (uint8_t i = 0; i < 4; i++) pinMode(SWITCH_PINS[i], INPUT_PULLUP);
  Serial.println("Transmitter ready");
}

void loop() {
  if (millis() - lastSend < SEND_INTERVAL_MS) return;
  lastSend = millis();

  char bits[5];
  for (uint8_t i = 0; i < 4; i++) {
    bits[i] = (digitalRead(SWITCH_PINS[i]) == LOW) ? '1' : '0';
  }
  bits[4] = '\0';

  int light = analogRead(SENSOR_PIN);

  link.print(bits);
  link.print(',');
  link.println(light);          // ends with \r\n

  Serial.print("Sent: ");
  Serial.print(bits);
  Serial.print(",");
  Serial.println(light);
}
