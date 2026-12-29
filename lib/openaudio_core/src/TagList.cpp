#include "TagList.h"

#include <string.h>

namespace openaudio {

namespace {

std::string trim(const std::string &text) {
  const char *SPACES = " \t\r";
  size_t first = text.find_first_not_of(SPACES);
  if (first == std::string::npos) return "";
  size_t last = text.find_last_not_of(SPACES);
  return text.substr(first, last - first + 1);
}

int hexValue(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  return -1;
}

// Reads a whole number from 1 to max. Returns 0 if it is anything else.
uint8_t parseNumber(const std::string &text, uint8_t max) {
  if (text.empty() || text.size() > 3) return 0;
  uint16_t value = 0;
  for (size_t i = 0; i < text.size(); i++) {
    if (text[i] < '0' || text[i] > '9') return 0;
    value = (uint16_t)(value * 10 + (text[i] - '0'));
  }
  return value <= max ? (uint8_t)value : 0;
}

// Splits at the first 4 commas, so that the note may contain commas.
std::vector<std::string> splitFields(const std::string &line) {
  std::vector<std::string> fields;
  size_t start = 0;
  while (fields.size() < 4) {
    size_t comma = line.find(',', start);
    if (comma == std::string::npos) break;
    fields.push_back(trim(line.substr(start, comma - start)));
    start = comma + 1;
  }
  fields.push_back(trim(line.substr(start)));
  return fields;
}

// Returns an empty string if the line is good, or else what is wrong with it.
std::string parseLine(const std::string &line, TagEntry &entry) {
  std::vector<std::string> fields = splitFields(line);
  if (fields[0] == "token") {
    entry.type = TagType::Token;
  } else if (fields[0] == "card") {
    entry.type = TagType::Card;
  } else {
    return "the line must start with \"token\" or \"card\"";
  }

  if (fields.size() < 3) return "a tag ID and a folder are needed";
  if (!TagId::fromHex(fields[1], entry.id)) {
    return "the tag ID must be 8, 14 or 20 hex digits";
  }
  entry.folder = parseNumber(fields[2], TagList::MAX_MEDIA_FOLDER);
  if (entry.folder == 0) return "the folder must be 01 to 97";

  std::string track = fields.size() > 3 ? fields[3] : "";
  if (entry.type == TagType::Token) {
    entry.track = parseNumber(track, 255);
    if (entry.track == 0) return "a token needs a track, 001 to 255";
  } else if (!track.empty()) {
    return "a card plays a whole folder, so its track must be empty";
  }
  if (fields.size() > 4) entry.note = fields[4];
  return "";
}

}  // namespace

bool TagId::fromHex(const std::string &text, TagId &id) {
  size_t length = text.size() / 2;
  if (text.size() % 2 != 0) return false;
  if (length != 4 && length != 7 && length != 10) return false;
  TagId result;
  result.length = (uint8_t)length;
  for (size_t i = 0; i < length; i++) {
    int high = hexValue(text[2 * i]);
    int low = hexValue(text[2 * i + 1]);
    if (high < 0 || low < 0) return false;
    result.bytes[i] = (uint8_t)(high * 16 + low);
  }
  id = result;
  return true;
}

std::string TagId::toHex() const {
  const char *DIGITS = "0123456789ABCDEF";
  std::string text;
  for (uint8_t i = 0; i < length; i++) {
    text += DIGITS[bytes[i] >> 4];
    text += DIGITS[bytes[i] & 0x0F];
  }
  return text;
}

bool TagId::operator==(const TagId &other) const {
  return length == other.length && memcmp(bytes, other.bytes, length) == 0;
}

bool TagList::load(const std::string &text, std::vector<TagListError> &errors) {
  errors.clear();
  TagList loaded;
  // Some Windows editors put these three marker bytes at the start of a file.
  size_t start = text.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0;
  uint16_t lineNumber = 0;

  while (start < text.size()) {
    size_t end = text.find('\n', start);
    if (end == std::string::npos) end = text.size();
    std::string line = trim(text.substr(start, end - start));
    start = end + 1;
    lineNumber++;
    if (line.empty() || line[0] == '#') continue;

    TagEntry entry;
    std::string problem = parseLine(line, entry);
    if (problem.empty() && loaded.find(entry.id) != nullptr) {
      problem = "this tag is already in the list";
    }
    if (problem.empty()) {
      loaded.entries_.push_back(entry);
    } else {
      TagListError error = {lineNumber, problem};
      errors.push_back(error);
    }
  }

  if (!errors.empty()) return false;
  entries_.swap(loaded.entries_);
  return true;
}

const TagEntry *TagList::find(const TagId &id) const {
  for (size_t i = 0; i < entries_.size(); i++) {
    if (entries_[i].id == id) return &entries_[i];
  }
  return nullptr;
}

}  // namespace openaudio
