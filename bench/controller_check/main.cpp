// Bench test: does the Thing Plus ESP32 suit the version 1 design?
// Checks the flash size, and that a text file survives a restart and a new
// upload, as the tag list must (FR-040, VT-025, DD-017). Throwaway code.
//
// Nothing needs to be wired to the board. Do NOT connect the MP3 shield
// directly: its serial input is pulled up to about 5 V, above the ESP32's
// 3.6 V limit.

#include <Arduino.h>
#include <LittleFS.h>

const char *TEST_FILE = "/bench.txt";

void showFile() {
  File file = LittleFS.open(TEST_FILE, "r");
  if (!file) {
    Serial.println("No test file. Send w to write one.");
    return;
  }
  Serial.print("Test file says: ");
  Serial.println(file.readString());
}

void writeFile() {
  File file = LittleFS.open(TEST_FILE, "w");
  if (!file || file.printf("written %lu ms after start-up", millis()) == 0) {
    Serial.println("WRITE FAILED");
    return;
  }
  file.close();
  showFile();
}

void printHelp() {
  Serial.println("w = write test file, r = read it, d = delete it");
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("Thing Plus check, built " __DATE__ " " __TIME__);
  Serial.printf("Chip: %s, flash fitted: %u MB\n", ESP.getChipModel(),
                (unsigned)(ESP.getFlashChipSize() / (1024 * 1024)));

  // "true" formats the file area if it has never been used.
  if (!LittleFS.begin(true)) {
    Serial.println("FILE STORAGE FAILED");
    return;
  }
  Serial.printf("File storage: %u of %u KB used\n",
                (unsigned)(LittleFS.usedBytes() / 1024),
                (unsigned)(LittleFS.totalBytes() / 1024));
  showFile();
  printHelp();
}

void loop() {
  if (!Serial.available()) return;
  switch (Serial.read()) {
    case 'w': writeFile(); break;
    case 'r': showFile(); break;
    case 'd':
      LittleFS.remove(TEST_FILE);
      showFile();
      break;
    case 'h': printHelp(); break;
  }
}
