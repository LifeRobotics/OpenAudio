#include <SleepTimer.h>
#include <unity.h>

using openaudio::SleepTimer;

static const uint32_t SECOND = 1000;
static const uint32_t MINUTE = 60 * SECOND;

// FR-011
void test_first_press_sets_45_minutes() {
  SleepTimer timer;
  TEST_ASSERT_FALSE(timer.isRunning());
  timer.press(1000);
  TEST_ASSERT_TRUE(timer.isRunning());
  TEST_ASSERT_FALSE(timer.update(1000 + 45 * MINUTE - 1));
  TEST_ASSERT_TRUE(timer.update(1000 + 45 * MINUTE));
}

// FR-035, VT-006
void test_second_press_gives_60_minutes_from_the_first() {
  SleepTimer timer;
  timer.press(0);
  timer.press(10 * MINUTE);
  TEST_ASSERT_FALSE(timer.update(60 * MINUTE - 1));
  TEST_ASSERT_TRUE(timer.update(60 * MINUTE));
}

// FR-035
void test_total_is_limited_to_2_hours() {
  SleepTimer timer;
  for (int i = 0; i < 20; i++) timer.press(0);
  TEST_ASSERT_EQUAL_UINT32(120 * MINUTE, timer.remainingMs(0));
}

void test_ends_only_once_and_can_start_again() {
  SleepTimer timer;
  timer.press(0);
  TEST_ASSERT_TRUE(timer.update(45 * MINUTE));
  TEST_ASSERT_FALSE(timer.update(45 * MINUTE));
  TEST_ASSERT_FALSE(timer.isRunning());
  timer.press(50 * MINUTE);
  TEST_ASSERT_EQUAL_UINT32(45 * MINUTE, timer.remainingMs(50 * MINUTE));
}

// FR-041
void test_fades_over_the_last_30_seconds() {
  SleepTimer timer;
  TEST_ASSERT_EQUAL_UINT8(100, timer.volumePercent(0));
  timer.press(0);
  uint32_t end = 45 * MINUTE;
  TEST_ASSERT_EQUAL_UINT8(100, timer.volumePercent(end - 30 * SECOND));
  TEST_ASSERT_EQUAL_UINT8(50, timer.volumePercent(end - 15 * SECOND));
  TEST_ASSERT_EQUAL_UINT8(10, timer.volumePercent(end - 3 * SECOND));
  TEST_ASSERT_EQUAL_UINT8(0, timer.volumePercent(end));
}

void test_press_during_fade_restores_the_volume() {
  SleepTimer timer;
  timer.press(0);
  uint32_t fading = 45 * MINUTE - 10 * SECOND;
  timer.press(fading);
  TEST_ASSERT_EQUAL_UINT8(100, timer.volumePercent(fading));
  TEST_ASSERT_TRUE(timer.update(60 * MINUTE));
}

// FR-072
void test_cancel() {
  SleepTimer timer;
  timer.press(0);
  timer.cancel();
  TEST_ASSERT_FALSE(timer.update(45 * MINUTE));
  TEST_ASSERT_EQUAL_UINT8(100, timer.volumePercent(45 * MINUTE));
}

// millis() goes back to zero after about 49 days.
void test_clock_wrapping_round() {
  SleepTimer timer;
  uint32_t start = 0xFFFFFFFFUL - 10 * MINUTE;
  timer.press(start);
  TEST_ASSERT_FALSE(timer.update(start + 45 * MINUTE - 1));
  TEST_ASSERT_TRUE(timer.update(start + 45 * MINUTE));
}

static void runTests() {
  RUN_TEST(test_first_press_sets_45_minutes);
  RUN_TEST(test_second_press_gives_60_minutes_from_the_first);
  RUN_TEST(test_total_is_limited_to_2_hours);
  RUN_TEST(test_ends_only_once_and_can_start_again);
  RUN_TEST(test_fades_over_the_last_30_seconds);
  RUN_TEST(test_press_during_fade_restores_the_volume);
  RUN_TEST(test_cancel);
  RUN_TEST(test_clock_wrapping_round);
}

#include "../run_tests.h"
