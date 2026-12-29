#include "SleepTimer.h"

namespace openaudio {

void SleepTimer::press(uint32_t nowMs) {
  if (!running_ || remainingMs(nowMs) == 0) {
    running_ = true;
    startMs_ = nowMs;
    lengthMs_ = FIRST_PRESS_MS;
    return;
  }
  lengthMs_ += EXTEND_MS;
  if (lengthMs_ > MAX_MS) lengthMs_ = MAX_MS;
}

bool SleepTimer::update(uint32_t nowMs) {
  if (!running_ || remainingMs(nowMs) > 0) return false;
  running_ = false;
  return true;
}

uint32_t SleepTimer::remainingMs(uint32_t nowMs) const {
  if (!running_) return 0;
  // Unsigned subtraction stays correct when the clock wraps round to zero.
  uint32_t elapsed = nowMs - startMs_;
  return elapsed >= lengthMs_ ? 0 : lengthMs_ - elapsed;
}

uint8_t SleepTimer::volumePercent(uint32_t nowMs) const {
  if (!running_) return 100;
  uint32_t remaining = remainingMs(nowMs);
  if (remaining >= FADE_MS) return 100;
  return (uint8_t)(remaining * 100 / FADE_MS);
}

}  // namespace openaudio
