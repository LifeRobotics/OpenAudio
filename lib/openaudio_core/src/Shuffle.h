// Random order with no repeats, for the radio songs: FR-008.
// Tracks are numbered from 1.
#pragma once

#include <stdint.h>

namespace openaudio {

class Shuffle {
 public:
  // The seed should be different each time the player is turned on.
  explicit Shuffle(uint32_t seed);

  // Makes a new order of tracks 1 to count, and goes to its first track. The
  // last track played is not put first, so it is never heard twice in a row.
  void start(uint8_t count);

  uint8_t count() const { return count_; }

  // The current track, or 0 if there are none.
  uint8_t current() const { return count_ == 0 ? 0 : order_[position_]; }

  // Move by one track. They return false, and do not move, at either end.
  bool next();
  bool previous();

 private:
  uint32_t random();
  uint8_t randomBelow(uint8_t limit);

  uint8_t order_[255];
  uint8_t count_ = 0;
  uint8_t position_ = 0;
  uint32_t state_;
};

}  // namespace openaudio
