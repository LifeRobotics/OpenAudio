// Lets the same tests run on a PC and on the Thing Plus. Each test file
// defines runTests(), and includes this file last.
#pragma once

#include <unity.h>

void setUp() {}
void tearDown() {}

static int runAll() {
  UNITY_BEGIN();
  runTests();
  return UNITY_END();
}

#ifdef ARDUINO
#include <Arduino.h>
void setup() {
  delay(2000);  // Time for the PC to open the serial port
  runAll();
}
void loop() {}
#else
int main() { return runAll(); }
#endif
