// Set-up check for the Arduino UNO: flashes the onboard LED at 2 Hz, and counts
// the flashes in the serial monitor. Nothing needs to be connected but USB.

#include <Arduino.h>

const uint16_t HALF_PERIOD_MS = 250;  // 250 ms on + 250 ms off = 2 Hz

uint32_t flashes = 0;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("UNO blink test, 2 flashes per second"));
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(HALF_PERIOD_MS);
  digitalWrite(LED_BUILTIN, LOW);
  delay(HALF_PERIOD_MS);

  flashes++;
  if (flashes % 2 == 0) {
    Serial.print(F("Seconds: "));
    Serial.println(flashes / 2);
  }
}
