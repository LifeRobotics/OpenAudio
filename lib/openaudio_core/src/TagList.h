// The list that links tags to media: FR-004, FR-040, FR-045.
// The text format is described in docs/architecture.md section 6.2.
#pragma once

#include <stdint.h>

#include <string>
#include <vector>

namespace openaudio {

struct TagId {
  uint8_t length = 0;
  uint8_t bytes[10] = {};

  // Reads hex digits such as "04A1B2C3". Tag IDs are 4, 7 or 10 bytes long.
  static bool fromHex(const std::string &text, TagId &id);
  std::string toHex() const;
  bool operator==(const TagId &other) const;
};

enum class TagType { Token, Card };

struct TagEntry {
  TagType type = TagType::Token;
  TagId id;
  uint8_t folder = 0;
  uint8_t track = 0;  // Tokens only. A card plays its whole folder.
  std::string note;
};

struct TagListError {
  uint16_t line;  // Counted from 1
  std::string message;
};

class TagList {
 public:
  static const uint8_t MAX_MEDIA_FOLDER = 97;  // 98 and 99 are reserved, DD-021

  // Reads a whole list. If there are any errors, the old list is kept.
  bool load(const std::string &text, std::vector<TagListError> &errors);

  // Returns nullptr if the tag is not linked. The result is valid until the
  // next load().
  const TagEntry *find(const TagId &id) const;

  size_t size() const { return entries_.size(); }

 private:
  std::vector<TagEntry> entries_;
};

}  // namespace openaudio
