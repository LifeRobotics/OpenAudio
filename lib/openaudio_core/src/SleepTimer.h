// Sleep timer: FR-011, FR-035, FR-041, FR-072, FR-078.
// Times are in milliseconds, from any clock that counts up, such as millis().
#pragma once

#include <stdint.h>

namespace openaudio {

class SleepTimer {
 public:
  static const uint32_t FIRST_PRESS_MS = 45UL * 60 * 1000;
  static const uint32_t EXTEND_MS = 15UL * 60 * 1000;
  static const uint32_t MAX_MS = 120UL * 60 * 1000;
  static const uint32_t FADE_MS = 30UL * 1000;

  // The first press starts the timer. Further presses extend it. The maximum
  // is counted from the first press.
  void press(uint32_t nowMs);

  void cancel() { running_ = false; }

  bool isRunning() const { return running_; }

  // Call often. Returns true once, when the timer runs out.
  bool update(uint32_t nowMs);

  uint32_t remainingMs(uint32_t nowMs) const;

  // 100 normally, falling to 0 over the fade. Multiply the volume by this.
  uint8_t volumePercent(uint32_t nowMs) const;

 private:
  bool running_ = false;
  uint32_t startMs_ = 0;
  uint32_t lengthMs_ = 0;
};

}  // namespace openaudio
