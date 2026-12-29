// Bench test: how fast does the MY1690X start, stop, pause and change track?
// Answers OQ-040, against the limits in FR-062. Also, can it count the tracks in
// a folder, and what happens if a track is missing (OQ-050)? Throwaway code.
//
// Times run from just before the serial command is sent until the BUSY pin
// changes. BUSY is not the sound itself, so also check by ear or on video.
//
// Pins are from the SparkFun shield schematic v11:
// D8 = MY1690X TX, D9 = MY1690X RX, D4 = BUSY.

#include <Arduino.h>
#include <SoftwareSerial.h>
#include "SparkFun_MY1690_MP3_Library.h"

const uint8_t PIN_MP3_TX = 8;
const uint8_t PIN_MP3_RX = 9;
const uint8_t PIN_BUSY = 4;

const uint8_t REPEATS = 20;
const uint32_t TIMEOUT_US = 2000000UL;
const uint32_t NO_CHANGE = 0xFFFFFFFFUL;

SoftwareSerial mp3Serial(PIN_MP3_TX, PIN_MP3_RX);
SparkFunMY1690 mp3;

struct Stats {
  uint32_t minUs = NO_CHANGE;
  uint32_t maxUs = 0;
  uint32_t sumUs = 0;
  uint8_t count = 0;
  uint8_t missed = 0;

  void add(uint32_t us) {
    if (us == NO_CHANGE) {
      missed++;
      return;
    }
    if (us < minUs) minUs = us;
    if (us > maxUs) maxUs = us;
    sumUs += us;
    count++;
  }

  void print(const __FlashStringHelper *name) const {
    Serial.print(name);
    if (count > 0) {
      Serial.print(F(" min "));
      Serial.print(minUs / 1000.0, 1);
      Serial.print(F("  mean "));
      Serial.print(sumUs / count / 1000.0, 1);
      Serial.print(F("  max "));
      Serial.print(maxUs / 1000.0, 1);
      Serial.print(F(" ms"));
    }
    Serial.print(F("  no change seen: "));
    Serial.println(missed);
  }
};

// Commands go out through sendCommand(), because the library's own functions
// also wait for a reply, which would be added to the measured time.
void sendSimple(uint8_t command) {
  mp3.commandBytes[0] = command;
  mp3.sendCommand(1);
}

void sendPlayTrack(uint16_t track) {
  mp3.commandBytes[0] = MP3_COMMAND_SELECT_TRACK_PLAY;
  mp3.commandBytes[1] = track >> 8;
  mp3.commandBytes[2] = track & 0xFF;
  mp3.sendCommand(3);
}

uint32_t waitForBusy(uint8_t level, uint32_t startUs) {
  while (digitalRead(PIN_BUSY) != level) {
    if (micros() - startUs > TIMEOUT_US) return NO_CHANGE;
  }
  return micros() - startUs;
}

void runTest() {
  Stats start, pause, resume, change, stop;
  Serial.println(F("Running. This takes about 1 minute."));
  sendSimple(MP3_COMMAND_STOP);
  delay(300);

  for (uint8_t i = 0; i < REPEATS; i++) {
    uint32_t t = micros();
    sendPlayTrack(1);
    start.add(waitForBusy(HIGH, t));
    delay(500);

    t = micros();
    sendSimple(MP3_COMMAND_PAUSE);
    pause.add(waitForBusy(LOW, t));
    delay(300);

    t = micros();
    sendSimple(MP3_COMMAND_PLAY);
    resume.add(waitForBusy(HIGH, t));
    delay(500);

    // Changing track should make BUSY drop, then rise again.
    t = micros();
    sendPlayTrack(2);
    if (waitForBusy(LOW, t) == NO_CHANGE) {
      change.add(NO_CHANGE);
    } else {
      change.add(waitForBusy(HIGH, t));
    }
    delay(500);

    t = micros();
    sendSimple(MP3_COMMAND_STOP);
    stop.add(waitForBusy(LOW, t));
    delay(300);
    Serial.print('.');
  }

  Serial.println();
  start.print(F("Start: "));
  pause.print(F("Pause: "));
  resume.print(F("Resume:"));
  change.print(F("Change:"));
  stop.print(F("Stop:  "));
  Serial.println(F("FR-062 limit 500 ms, target 200 ms."));
}

void sendPlayFolderTrack(uint8_t folder, uint8_t track) {
  mp3.commandBytes[0] = 0x42;  // MY1690X manual V1.1, section 6.2.19
  mp3.commandBytes[1] = folder;
  mp3.commandBytes[2] = track;
  mp3.sendCommand(3);
}

// Prints whatever the player sends back, until it is quiet for 100 ms.
void printReply() {
  Serial.print(F("  reply \""));
  uint32_t lastMs = millis();
  while (millis() - lastMs < 100) {
    if (!mp3Serial.available()) continue;
    char c = mp3Serial.read();
    Serial.print(c >= ' ' && c <= '~' ? c : '.');
    lastMs = millis();
  }
  Serial.println('"');
}

void query(const __FlashStringHelper *name, uint8_t command) {
  Serial.print(name);
  sendSimple(command);
  printReply();
}

void tryFolderTrack(uint8_t folder, uint8_t track) {
  Serial.print(F("Folder "));
  Serial.print(folder);
  Serial.print(F(" track "));
  Serial.print(track);
  uint32_t t = micros();
  sendPlayFolderTrack(folder, track);
  uint32_t us = waitForBusy(HIGH, t);
  if (us == NO_CHANGE) {
    Serial.print(F(": did not start."));
  } else {
    Serial.print(F(": started after "));
    Serial.print(us / 1000.0, 1);
    Serial.print(F(" ms."));
  }
  printReply();
  query(F("  status"), MP3_COMMAND_GET_STATUS);
  query(F("  tracks in folder"), MP3_COMMAND_GET_SONGS_IN_FOLDER_COUNT);
  sendSimple(MP3_COMMAND_STOP);
  delay(300);
  query(F("  tracks in folder, after stop"),
        MP3_COMMAND_GET_SONGS_IN_FOLDER_COUNT);
}

// Silent, so that it also shows whether tracks can be counted unheard.
void runCountTest() {
  sendSimple(MP3_COMMAND_STOP);
  delay(300);
  mp3.setVolume(0);
  delay(60);
  tryFolderTrack(1, 1);
  tryFolderTrack(2, 1);
  tryFolderTrack(1, 200);  // Missing track
  tryFolderTrack(97, 1);   // Missing folder
  mp3.setVolume(10);
  Serial.println(F("Count test finished."));
}

void printHelp() {
  Serial.println(F("t = timing test, c = count test, 1 or 2 = play that track, p = pause, "
                   "r = resume, s = stop"));
}

void setup() {
  Serial.begin(115200);
  mp3Serial.begin(9600);
  Serial.println(F("MY1690X timing test"));

  if (!mp3.begin(mp3Serial, PIN_BUSY)) {
    Serial.println(F("MP3 shield not found. Check that it is seated."));
    while (true) {}
  }
  uint16_t songs = mp3.getSongCount();
  Serial.print(F("Songs on card: "));
  Serial.println(songs);
  if (songs < 2) {
    Serial.println(F("Two songs are needed: 0001.mp3 and 0002.mp3."));
    while (true) {}
  }
  mp3.setPlayModeNoLoop();
  mp3.setVolume(10);
  printHelp();
}

void loop() {
  if (!Serial.available()) return;
  switch (Serial.read()) {
    case 't': runTest(); break;
    case 'c': runCountTest(); break;
    case '1': sendPlayTrack(1); break;
    case '2': sendPlayTrack(2); break;
    case 'p': sendSimple(MP3_COMMAND_PAUSE); break;
    case 'r': sendSimple(MP3_COMMAND_PLAY); break;
    case 's': sendSimple(MP3_COMMAND_STOP); break;
    case 'h': printHelp(); break;
  }
}
