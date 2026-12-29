#include <Shuffle.h>
#include <string.h>
#include <unity.h>

using openaudio::Shuffle;

// Plays the whole set. Checks that every track is heard exactly once.
static void checkFullSet(Shuffle &shuffle, uint8_t count, uint8_t *order) {
  bool heard[256] = {};
  for (int i = 0; i < count; i++) {
    uint8_t track = shuffle.current();
    TEST_ASSERT_TRUE(track >= 1 && track <= count);
    TEST_ASSERT_FALSE(heard[track]);
    heard[track] = true;
    order[i] = track;
    TEST_ASSERT_EQUAL(i + 1 < count, shuffle.next());
  }
}

// FR-008
void test_no_repeats_for_any_number_of_songs() {
  Shuffle shuffle(12345);
  uint8_t order[255];
  for (int count = 1; count <= 255; count++) {
    shuffle.start((uint8_t)count);
    checkFullSet(shuffle, (uint8_t)count, order);
  }
}

// VT-027
void test_order_differs_between_runs() {
  Shuffle shuffle(1);
  uint8_t first[10], second[10];
  shuffle.start(10);
  checkFullSet(shuffle, 10, first);
  shuffle.start(10);
  checkFullSet(shuffle, 10, second);
  TEST_ASSERT_TRUE(memcmp(first, second, sizeof(first)) != 0);
}

void test_order_depends_on_the_seed() {
  Shuffle a(1), b(2);
  uint8_t orderA[10], orderB[10];
  a.start(10);
  b.start(10);
  checkFullSet(a, 10, orderA);
  checkFullSet(b, 10, orderB);
  TEST_ASSERT_TRUE(memcmp(orderA, orderB, sizeof(orderA)) != 0);
}

void test_last_song_is_not_first_in_the_next_run() {
  Shuffle shuffle(99);
  shuffle.start(3);
  for (int run = 0; run < 1000; run++) {
    while (shuffle.next()) {}
    uint8_t last = shuffle.current();
    shuffle.start(3);
    TEST_ASSERT_TRUE(shuffle.current() != last);
  }
}

// Each of 5 songs should be first about 1000 times in 5000.
void test_every_song_is_equally_likely_to_be_first() {
  int firsts[6] = {};
  for (uint32_t seed = 1; seed <= 5000; seed++) {
    Shuffle shuffle(seed * 2654435761UL);
    shuffle.start(5);
    firsts[shuffle.current()]++;
  }
  for (int track = 1; track <= 5; track++) {
    TEST_ASSERT_INT_WITHIN(150, 1000, firsts[track]);
  }
}

void test_previous_goes_back_and_stops_at_the_first() {
  Shuffle shuffle(7);
  shuffle.start(4);
  uint8_t first = shuffle.current();
  TEST_ASSERT_FALSE(shuffle.previous());
  TEST_ASSERT_TRUE(shuffle.next());
  TEST_ASSERT_TRUE(shuffle.previous());
  TEST_ASSERT_EQUAL_UINT8(first, shuffle.current());
}

void test_empty_and_zero_seed() {
  Shuffle shuffle(0);
  TEST_ASSERT_EQUAL_UINT8(0, shuffle.current());
  shuffle.start(0);
  TEST_ASSERT_EQUAL_UINT8(0, shuffle.current());
  TEST_ASSERT_FALSE(shuffle.next());
  TEST_ASSERT_FALSE(shuffle.previous());
  uint8_t order[20];
  shuffle.start(20);
  checkFullSet(shuffle, 20, order);
}

static void runTests() {
  RUN_TEST(test_no_repeats_for_any_number_of_songs);
  RUN_TEST(test_order_differs_between_runs);
  RUN_TEST(test_order_depends_on_the_seed);
  RUN_TEST(test_last_song_is_not_first_in_the_next_run);
  RUN_TEST(test_every_song_is_equally_likely_to_be_first);
  RUN_TEST(test_previous_goes_back_and_stops_at_the_first);
  RUN_TEST(test_empty_and_zero_seed);
}

#include "../run_tests.h"
