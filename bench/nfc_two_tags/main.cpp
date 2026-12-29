// Bench test: can the PN532 read a card while a token is at the reader?
// Answers OQ-030. Throwaway code.
//
// The DFRobot library only ever asks the PN532 for one tag, so this sketch
// talks to the chip directly and asks for two. The I2C address, frame layout
// and set-up values follow the DFRobot_PN532 1.0.1 source.

#include <Arduino.h>
#include <Wire.h>

const uint8_t PN532_ADDRESS = 0x24;
const uint8_t CMD_SAM_CONFIGURATION = 0x14;
const uint8_t CMD_RF_CONFIGURATION = 0x32;
const uint8_t CMD_IN_LIST_PASSIVE_TARGET = 0x4A;

const uint8_t TRIALS = 20;
const uint8_t MAX_KNOWN = 6;
const uint8_t MAX_UID = 10;

struct Uid {
  uint8_t length;
  uint8_t bytes[MAX_UID];
};

struct KnownTag {
  Uid uid;
  uint8_t seen;
};

KnownTag known[MAX_KNOWN];
uint8_t knownCount = 0;

uint8_t payload[32];
uint8_t payloadLength = 0;
bool truncated = false;

void writeFrame(const uint8_t *command, uint8_t length) {
  uint8_t frameLength = length + 1;
  uint8_t sum = 0xD4;
  Wire.beginTransmission(PN532_ADDRESS);
  Wire.write((uint8_t)0x00);
  Wire.write((uint8_t)0x00);
  Wire.write((uint8_t)0xFF);
  Wire.write(frameLength);
  Wire.write((uint8_t)(0x100 - frameLength));
  Wire.write((uint8_t)0xD4);
  for (uint8_t i = 0; i < length; i++) {
    Wire.write(command[i]);
    sum += command[i];
  }
  Wire.write((uint8_t)(0x100 - sum));
  Wire.write((uint8_t)0x00);
  Wire.endTransmission();
}

bool waitReady(uint16_t timeoutMs) {
  uint32_t start = millis();
  while (millis() - start < timeoutMs) {
    if (Wire.requestFrom(PN532_ADDRESS, (uint8_t)1) == 1 && (Wire.read() & 1)) {
      return true;
    }
    delay(2);
  }
  return false;
}

// Sends a command and leaves the reply data, after the reply code, in payload.
bool runCommand(const uint8_t *command, uint8_t length, uint16_t timeoutMs) {
  static const uint8_t ACK[6] = {0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00};
  payloadLength = 0;
  truncated = false;

  writeFrame(command, length);
  if (!waitReady(100)) return false;
  Wire.requestFrom(PN532_ADDRESS, (uint8_t)7);
  Wire.read();  // status byte
  bool ackOk = true;
  for (uint8_t i = 0; i < 6; i++) {
    if (Wire.read() != ACK[i]) ackOk = false;
  }
  if (!ackOk) return false;

  if (!waitReady(timeoutMs)) return false;
  uint8_t frame[31];
  // 32 bytes is the most that the UNO's I2C buffer holds.
  uint8_t got = Wire.requestFrom(PN532_ADDRESS, (uint8_t)32);
  if (got < 9) return false;
  Wire.read();  // status byte
  got--;
  for (uint8_t i = 0; i < got; i++) frame[i] = Wire.read();

  if (frame[0] != 0x00 || frame[1] != 0x00 || frame[2] != 0xFF) return false;
  if ((uint8_t)(frame[3] + frame[4]) != 0) return false;
  if (frame[5] != 0xD5 || frame[6] != command[0] + 1) return false;

  uint8_t dataLength = frame[3];  // counts from frame[5]
  if (5 + dataLength + 1 > got) {
    truncated = true;
    dataLength = min(dataLength, (uint8_t)(got - 5));
  } else {
    uint8_t sum = 0;
    for (uint8_t i = 0; i <= dataLength; i++) sum += frame[5 + i];
    if (sum != 0) return false;
  }
  payloadLength = dataLength - 2;
  memcpy(payload, frame + 7, payloadLength);
  return true;
}

void printUid(const Uid &uid) {
  for (uint8_t i = 0; i < uid.length; i++) {
    if (uid.bytes[i] < 0x10) Serial.print('0');
    Serial.print(uid.bytes[i], HEX);
  }
}

// Returns the number of tags read, or -1 if the reader did not answer.
int8_t readTags(Uid *tags, uint16_t &elapsedMs) {
  // Turn the field off first, so that each trial starts from fresh.
  const uint8_t fieldOff[] = {CMD_RF_CONFIGURATION, 0x01, 0x00};
  if (!runCommand(fieldOff, sizeof(fieldOff), 100)) return -1;
  delay(20);

  // Up to 2 tags, 106 kbps type A.
  const uint8_t list[] = {CMD_IN_LIST_PASSIVE_TARGET, 0x02, 0x00};
  uint32_t start = millis();
  bool ok = runCommand(list, sizeof(list), 1000);
  elapsedMs = millis() - start;
  if (!ok || payloadLength < 1) return -1;

  uint8_t reported = payload[0];
  uint8_t pos = 1;
  uint8_t found = 0;
  while (found < reported && found < 2) {
    // Tag number, 2 bytes SENS_RES, SEL_RES, UID length, UID.
    if (pos + 5 > payloadLength) break;
    uint8_t selRes = payload[pos + 3];
    uint8_t uidLength = payload[pos + 4];
    pos += 5;
    if (uidLength > MAX_UID || pos + uidLength > payloadLength) break;
    tags[found].length = uidLength;
    memcpy(tags[found].bytes, payload + pos, uidLength);
    pos += uidLength;
    found++;
    // Smart cards add an ATS block, whose first byte is its length.
    if ((selRes & 0x20) && pos < payloadLength) pos += payload[pos];
  }
  if (found < reported) {
    Serial.println(F("  (2nd tag reported, but its reply was cut short)"));
  }
  return found;
}

void countTag(const Uid &uid) {
  for (uint8_t i = 0; i < knownCount; i++) {
    if (known[i].uid.length == uid.length &&
        memcmp(known[i].uid.bytes, uid.bytes, uid.length) == 0) {
      known[i].seen++;
      return;
    }
  }
  if (knownCount < MAX_KNOWN) {
    known[knownCount].uid = uid;
    known[knownCount].seen = 1;
    knownCount++;
  }
}

void runTrials() {
  uint8_t results[3] = {0, 0, 0};
  uint8_t errors = 0;
  uint16_t slowestMs = 0;
  knownCount = 0;

  for (uint8_t i = 0; i < TRIALS; i++) {
    Uid tags[2];
    uint16_t elapsedMs = 0;
    int8_t count = readTags(tags, elapsedMs);
    if (count < 0) {
      errors++;
      continue;
    }
    results[count]++;
    if (elapsedMs > slowestMs) slowestMs = elapsedMs;
    for (int8_t t = 0; t < count; t++) countTag(tags[t]);
  }

  Serial.print(F("Trials: "));
  Serial.print(TRIALS);
  Serial.print(F("  no tag: "));
  Serial.print(results[0]);
  Serial.print(F("  one tag: "));
  Serial.print(results[1]);
  Serial.print(F("  two tags: "));
  Serial.print(results[2]);
  Serial.print(F("  reader errors: "));
  Serial.print(errors);
  Serial.print(F("  slowest: "));
  Serial.print(slowestMs);
  Serial.println(F(" ms"));
  for (uint8_t i = 0; i < knownCount; i++) {
    Serial.print(F("  "));
    printUid(known[i].uid);
    Serial.print(F(" read "));
    Serial.print(known[i].seen);
    Serial.print(F(" of "));
    Serial.println(TRIALS);
  }
}

bool startReader() {
  const uint8_t sam[] = {CMD_SAM_CONFIGURATION, 0x01, 0x14, 0x01};
  // Stop looking after a few tries, instead of waiting for a tag for ever.
  const uint8_t retries[] = {CMD_RF_CONFIGURATION, 0x05, 0xFF, 0x01, 0x05};
  return runCommand(sam, sizeof(sam), 200) &&
         runCommand(retries, sizeof(retries), 200);
}

void setup() {
  Serial.begin(115200);
  Serial.println(F("PN532 two tag test"));
  Wire.begin();
  while (!startReader()) {
    Serial.println(F("Reader not found. Check wiring, and the I2C switch."));
    delay(1000);
  }
  Serial.println(F("Ready. Place the tags, then send t to run 20 trials."));
}

void loop() {
  if (Serial.available() && Serial.read() == 't') runTrials();
}
