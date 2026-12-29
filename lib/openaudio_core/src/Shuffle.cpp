#include "Shuffle.h"

namespace openaudio {

// The generator below stops working if its state is ever zero.
Shuffle::Shuffle(uint32_t seed) : state_(seed == 0 ? 1 : seed) {}

void Shuffle::start(uint8_t count) {
  uint8_t last = current();
  count_ = count;
  position_ = 0;
  for (uint16_t i = 0; i < count; i++) order_[i] = (uint8_t)(i + 1);

  // Fisher-Yates shuffle: every order is equally likely.
  for (uint8_t i = count; i > 1; i--) {
    uint8_t j = randomBelow(i);
    uint8_t swap = order_[i - 1];
    order_[i - 1] = order_[j];
    order_[j] = swap;
  }

  if (count > 1 && order_[0] == last) {
    uint8_t j = (uint8_t)(1 + randomBelow((uint8_t)(count - 1)));
    order_[0] = order_[j];
    order_[j] = last;
  }
}

bool Shuffle::next() {
  if (position_ + 1 >= count_) return false;
  position_++;
  return true;
}

bool Shuffle::previous() {
  if (position_ == 0) return false;
  position_--;
  return true;
}

// Marsaglia's xorshift32.
uint32_t Shuffle::random() {
  state_ ^= state_ << 13;
  state_ ^= state_ >> 17;
  state_ ^= state_ << 5;
  return state_;
}

uint8_t Shuffle::randomBelow(uint8_t limit) {
  return (uint8_t)((random() >> 8) % limit);
}

}  // namespace openaudio
