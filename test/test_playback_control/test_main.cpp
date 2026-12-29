#include <PlaybackControl.h>
#include <unity.h>

#include <map>
#include <string>

using namespace openaudio;

static TagId tag(const char *hex) {
  TagId id;
  TagId::fromHex(hex, id);
  return id;
}

static const TagId TOKEN_A = tag("AAAAAAAA");
static const TagId TOKEN_B = tag("BBBBBBBB");
static const TagId ALBUM = tag("CCCCCCCC");
static const TagId NO_FILES = tag("DDDDDDDD");
static const TagId UNKNOWN = tag("EEEEEEEE");

// Stands in for the hardware, and writes down each command it is given.
struct FakeOutput : PlaybackOutput {
  std::string log;
  std::map<int, int> folders;
  int folder = 0;
  int track = 0;

  void playTrack(uint8_t f, uint8_t t) override {
    folder = f;
    track = t;
    log += "play " + number(f) + "/" + number(t) + ";";
  }
  void playOops() override { log += "oops;"; }
  void pauseSound() override { log += "pause;"; }
  void resumeSound() override { log += "resume;"; }
  void stopSound() override { log += "stop;"; }
  uint8_t trackCount(uint8_t f) override { return (uint8_t)folders[f]; }
  void changeToken() override { log += "change;"; }
  void showCardLight(CardLight light) override {
    log += light == CardLight::Good ? "green;"
           : light == CardLight::Bad ? "red;"
                                     : "";
  }
  void cancelSleepTimer() override { log += "cancel timer;"; }

  static std::string number(int n) {
    std::string text;
    do {
      text = (char)('0' + n % 10) + text;
      n /= 10;
    } while (n > 0);
    return text;
  }
};

struct Player {
  FakeOutput out;
  TagList tags;
  PlaybackControl control;

  explicit Player(Mode mode = Mode::Tokens) : control(out, tags, mode, 42) {
    std::vector<TagListError> errors;
    TEST_ASSERT_TRUE(tags.load("token, AAAAAAAA, 01, 001\n"
                               "token, BBBBBBBB, 01, 002\n"
                               "card, CCCCCCCC, 02\n"
                               "card, DDDDDDDD, 03\n",
                               errors));
    out.folders[1] = 2;
    out.folders[2] = 3;
    out.folders[99] = 3;
  }

  // Checks the commands since the last check, and the state.
  void expect(const char *log, PlaybackState state) {
    TEST_ASSERT_EQUAL_STRING(log, out.log.c_str());
    TEST_ASSERT_TRUE_MESSAGE(state == control.state(), log);
    out.log.clear();
  }

  void playTokenA() {
    control.onPlayPause();
    control.onTokenRead(TOKEN_A);
    expect("change;play 1/1;", PlaybackState::Playing);
  }

  void insertAlbum() {
    control.onCardInserted();
    control.onCardRead(ALBUM);
    out.log.clear();
  }
};

static const PlaybackState WAITING = PlaybackState::Waiting;
static const PlaybackState LOADING = PlaybackState::Loading;
static const PlaybackState PLAYING = PlaybackState::Playing;
static const PlaybackState PAUSED = PlaybackState::Paused;

// ---- Cue

// FR-039, FR-064, VT-003, VT-012
void test_cue_plays_in_turn_until_empty() {
  Player p;
  p.playTokenA();
  p.control.onSoundEnded();
  p.expect("change;", LOADING);
  p.control.onTokenRead(TOKEN_B);
  p.expect("play 1/2;", PLAYING);
  p.control.onSoundEnded();
  p.control.onCueEmpty();
  p.expect("change;", WAITING);
}

// FR-054, VT-013
void test_unlinked_token_gives_oops_then_moves_on() {
  Player p;
  p.playTokenA();
  p.control.onSoundEnded();
  p.control.onTokenRead(UNKNOWN);
  p.expect("change;oops;", LOADING);
  p.control.onSoundEnded();
  p.expect("change;", LOADING);
  p.control.onTokenRead(TOKEN_B);
  p.expect("play 1/2;", PLAYING);
}

void test_album_tag_in_the_cue_counts_as_unlinked() {
  Player p;
  p.control.onPlayPause();
  p.control.onTokenRead(ALBUM);
  p.expect("change;oops;", LOADING);
}

// FR-084, VT-036
void test_token_with_missing_file_counts_as_unlinked() {
  Player p;
  p.playTokenA();
  p.control.onTrackMissing();
  p.expect("oops;", LOADING);
  p.control.onSoundEnded();
  p.expect("change;", LOADING);
}

void test_missing_oops_sound_does_not_block_the_cue() {
  Player p;
  p.control.onPlayPause();
  p.control.onTokenRead(UNKNOWN);
  p.control.onTrackMissing();
  p.expect("change;oops;change;", LOADING);
}

// FR-049, FR-080, VT-011, VT-034
void test_next_in_the_cue() {
  Player p;
  p.playTokenA();
  p.control.onNext();
  p.expect("stop;change;", LOADING);
  p.control.onNext();  // Already moving, so the next token is not skipped
  p.expect("", LOADING);
  p.control.onTokenRead(TOKEN_B);
  p.control.onPlayPause();
  p.expect("play 1/2;pause;", PAUSED);
  p.control.onNext();
  p.expect("stop;change;", LOADING);
  p.control.onStop();
  p.control.onTokenRead(TOKEN_A);
  p.expect("cancel timer;", WAITING);
  p.control.onNext();
  p.expect("change;", LOADING);
}

// FR-082, VT-035
void test_previous_and_loop_do_nothing_in_the_cue() {
  Player p;
  p.playTokenA();
  p.control.onPrevious();
  p.control.onLoop();
  p.expect("", PLAYING);
  TEST_ASSERT_FALSE(p.control.isLoopOn());
}

// ---- Play, pause and stop

// FR-076, FR-077, VT-032
void test_pause_resume_stop_and_restart() {
  Player p;
  p.playTokenA();
  p.control.onPlayPause();
  p.expect("pause;", PAUSED);
  p.control.onPlayPause();
  p.expect("resume;", PLAYING);
  p.control.onStop();
  p.expect("stop;cancel timer;", WAITING);
  p.control.onPlayPause();
  p.expect("play 1/1;", PLAYING);
}

void test_restart_keeps_the_album_and_radio_track() {
  Player p;
  p.insertAlbum();
  p.control.onPlayPause();
  p.control.onNext();
  p.control.onStop();
  p.control.onPlayPause();
  p.expect("play 2/1;play 2/2;stop;cancel timer;play 2/2;", PLAYING);

  Player radio(Mode::Radio);
  radio.control.onPlayPause();
  radio.control.onNext();
  int track = radio.out.track;
  radio.control.onStop();
  radio.control.onPlayPause();
  TEST_ASSERT_EQUAL(track, radio.out.track);
}

void test_stop_while_loading_leaves_the_token_ready() {
  Player p;
  p.control.onPlayPause();
  p.control.onStop();
  p.control.onTokenRead(TOKEN_A);
  p.expect("change;cancel timer;", WAITING);
  p.control.onPlayPause();
  p.expect("play 1/1;", PLAYING);
}

void test_sleep_timer_ends_playback() {
  Player p;
  p.playTokenA();
  p.control.onPlayPause();
  p.control.onSleepTimerEnded();
  p.expect("pause;stop;", WAITING);
  p.control.onPlayPause();
  p.expect("play 1/1;", PLAYING);
}

// ---- Loop

// FR-050, FR-083, VT-019, VT-035
void test_loop1_repeats_until_turned_off() {
  Player p;
  p.playTokenA();
  p.control.onLoop1();
  for (int i = 0; i < 3; i++) p.control.onSoundEnded();
  p.expect("play 1/1;play 1/1;play 1/1;", PLAYING);
  p.control.onLoop1();
  p.control.onSoundEnded();
  p.expect("change;", LOADING);
}

// FR-083, VT-035
void test_next_turns_loop1_off_but_not_loop() {
  Player p;
  p.playTokenA();
  p.control.onLoop1();
  p.control.onNext();
  TEST_ASSERT_FALSE(p.control.isLoop1On());
  p.control.onTokenRead(TOKEN_B);
  p.control.onSoundEnded();
  p.expect("stop;change;play 1/2;change;", LOADING);

  p.insertAlbum();
  p.control.onPlayPause();
  p.control.onLoop();
  p.control.onLoop1();
  p.control.onNext();
  TEST_ASSERT_FALSE(p.control.isLoop1On());
  TEST_ASSERT_TRUE(p.control.isLoopOn());
  p.control.onSoundEnded();
  p.expect("play 2/1;play 2/2;play 2/3;", PLAYING);
}

// FR-083
void test_stop_turns_both_loops_off() {
  Player p;
  p.insertAlbum();
  p.control.onLoop1();
  p.control.onLoop();
  TEST_ASSERT_TRUE(p.control.isLoop1On() && p.control.isLoopOn());
  p.control.onStop();
  TEST_ASSERT_FALSE(p.control.isLoop1On() || p.control.isLoopOn());
}

// ---- Cards

// FR-007, FR-046, FR-047, VT-002, VT-010
void test_album_waits_for_play_then_plays_in_order() {
  Player p;
  p.control.onCardInserted();
  p.control.onCardRead(ALBUM);
  p.expect("green;", WAITING);
  p.control.onPlayPause();
  p.control.onSoundEnded();
  p.control.onSoundEnded();
  p.expect("play 2/1;play 2/2;play 2/3;", PLAYING);
  p.control.onSoundEnded();
  p.expect("", WAITING);
  p.control.onPlayPause();
  p.expect("play 2/1;", PLAYING);
  p.control.onCardRemoved();
  p.expect("stop;", WAITING);
}

// FR-052, FR-081, VT-034
void test_album_ends() {
  Player p;
  p.insertAlbum();
  p.control.onPlayPause();
  p.control.onPrevious();
  p.expect("play 2/1;play 2/1;", PLAYING);
  p.control.onNext();
  p.control.onNext();
  p.control.onNext();
  p.expect("play 2/2;play 2/3;stop;", WAITING);
  p.control.onPlayPause();
  p.control.onLoop();
  p.control.onNext();
  p.control.onNext();
  p.control.onNext();
  p.expect("play 2/1;play 2/2;play 2/3;play 2/1;", PLAYING);
  p.control.onNext();
  p.control.onPrevious();
  p.expect("play 2/2;play 2/1;", PLAYING);
}

// FR-080, VT-034
void test_next_on_a_card_while_waiting_and_paused() {
  Player p;
  p.insertAlbum();
  p.control.onNext();
  p.expect("play 2/2;", PLAYING);
  p.control.onPlayPause();
  p.control.onNext();
  p.expect("pause;play 2/3;", PLAYING);
}

// FR-047, FR-053, VT-004, VT-011
void test_card_interrupts_a_token_which_then_restarts() {
  Player p;
  p.playTokenA();
  p.control.onCardInserted();
  p.expect("stop;", WAITING);
  p.control.onCardRead(ALBUM);
  p.control.onCardRemoved();
  p.expect("green;", WAITING);
  p.control.onPlayPause();
  p.expect("play 1/1;", PLAYING);
}

void test_card_arrives_while_a_token_is_moving() {
  Player p;
  p.control.onPlayPause();
  p.control.onCardInserted();
  p.control.onCardRead(ALBUM);
  p.control.onTokenRead(TOKEN_A);  // Must not play
  p.expect("change;green;", WAITING);
  p.control.onCardRemoved();
  p.control.onPlayPause();
  p.expect("play 1/1;", PLAYING);
}

void test_card_removed_before_the_token_stops_moving() {
  Player p;
  p.control.onPlayPause();
  p.control.onCardInserted();
  p.control.onCardRemoved();
  p.control.onPlayPause();
  p.expect("change;", LOADING);  // Moved once only
  p.control.onTokenRead(TOKEN_A);
  p.expect("play 1/1;", PLAYING);
}

// FR-059, FR-084, VT-013, VT-036
void test_bad_cards_give_red_and_oops() {
  Player p;
  p.control.onCardInserted();
  p.control.onCardRead(UNKNOWN);
  p.expect("red;oops;", WAITING);
  p.control.onSoundEnded();
  p.expect("", WAITING);
  p.control.onPlayPause();
  p.expect("oops;", WAITING);
  p.control.onCardRemoved();

  p.control.onCardInserted();
  p.out.log.clear();
  p.control.onCardUnreadable();
  p.expect("red;oops;", WAITING);
  p.control.onCardRemoved();

  p.control.onCardInserted();
  p.out.log.clear();
  p.control.onCardRead(NO_FILES);
  p.expect("red;oops;", WAITING);
  p.control.onCardRemoved();

  p.control.onCardInserted();
  p.out.log.clear();
  p.control.onCardRead(TOKEN_A);  // A token's tag in the card slot
  p.expect("red;oops;", WAITING);
}

void test_play_pressed_before_the_card_is_read() {
  Player p;
  p.control.onCardInserted();
  p.control.onPlayPause();
  p.expect("", WAITING);
  p.control.onCardRead(ALBUM);
  p.expect("green;play 2/1;", PLAYING);
}

// ---- Radio

// FR-008, FR-061, FR-081, VT-005, VT-027
void test_radio_plays_each_song_once_then_stops() {
  Player p(Mode::Radio);
  bool heard[4] = {};
  p.control.onPlayPause();
  for (int i = 0; i < 3; i++) {
    TEST_ASSERT_EQUAL(99, p.out.folder);
    TEST_ASSERT_FALSE(heard[p.out.track]);
    heard[p.out.track] = true;
    p.control.onSoundEnded();
  }
  TEST_ASSERT_TRUE(p.control.state() == WAITING);
  TEST_ASSERT_TRUE(p.out.log.find("change") == std::string::npos);
}

// FR-052, FR-081
void test_radio_previous_and_loop() {
  Player p(Mode::Radio);
  p.control.onPlayPause();
  int first = p.out.track;
  p.control.onPrevious();
  TEST_ASSERT_EQUAL(first, p.out.track);
  p.control.onNext();
  p.control.onPrevious();
  TEST_ASSERT_EQUAL(first, p.out.track);
  p.control.onLoop();
  for (int i = 0; i < 20; i++) p.control.onSoundEnded();
  TEST_ASSERT_TRUE(p.control.state() == PLAYING);
}

// FR-056, VT-014
void test_empty_radio_gives_oops() {
  Player p(Mode::Radio);
  p.out.folders[99] = 0;
  p.control.onPlayPause();
  p.expect("oops;", WAITING);
  p.control.onNext();
  p.expect("oops;", WAITING);
}

void test_radio_skips_missing_songs_but_gives_up_if_all_are() {
  Player p(Mode::Radio);
  p.control.onLoop();
  p.control.onPlayPause();
  p.control.onTrackMissing();
  TEST_ASSERT_TRUE(p.control.state() == PLAYING);
  p.control.onSoundEnded();
  p.control.onTrackMissing();
  p.control.onTrackMissing();
  TEST_ASSERT_TRUE(p.control.state() == PLAYING);
  p.out.log.clear();
  p.control.onTrackMissing();
  p.expect("oops;", WAITING);
}

// ---- Mode switch

// FR-079, VT-033
void test_mode_switch() {
  Player p;
  p.playTokenA();
  p.control.onModeChanged(Mode::Radio);
  p.expect("stop;", WAITING);
  p.control.onPlayPause();
  TEST_ASSERT_EQUAL(99, p.out.folder);
  p.control.onModeChanged(Mode::Tokens);
  p.out.log.clear();
  p.control.onPlayPause();
  p.expect("play 1/1;", PLAYING);

  p.control.onCardInserted();
  p.control.onCardRead(ALBUM);
  p.control.onPlayPause();
  p.out.log.clear();
  p.control.onModeChanged(Mode::Radio);
  p.expect("", PLAYING);
  p.control.onCardRemoved();
  p.expect("stop;", WAITING);
  p.control.onPlayPause();
  TEST_ASSERT_EQUAL(99, p.out.folder);
}

static void runTests() {
  RUN_TEST(test_cue_plays_in_turn_until_empty);
  RUN_TEST(test_unlinked_token_gives_oops_then_moves_on);
  RUN_TEST(test_album_tag_in_the_cue_counts_as_unlinked);
  RUN_TEST(test_token_with_missing_file_counts_as_unlinked);
  RUN_TEST(test_missing_oops_sound_does_not_block_the_cue);
  RUN_TEST(test_next_in_the_cue);
  RUN_TEST(test_previous_and_loop_do_nothing_in_the_cue);
  RUN_TEST(test_pause_resume_stop_and_restart);
  RUN_TEST(test_restart_keeps_the_album_and_radio_track);
  RUN_TEST(test_stop_while_loading_leaves_the_token_ready);
  RUN_TEST(test_sleep_timer_ends_playback);
  RUN_TEST(test_loop1_repeats_until_turned_off);
  RUN_TEST(test_next_turns_loop1_off_but_not_loop);
  RUN_TEST(test_stop_turns_both_loops_off);
  RUN_TEST(test_album_waits_for_play_then_plays_in_order);
  RUN_TEST(test_album_ends);
  RUN_TEST(test_next_on_a_card_while_waiting_and_paused);
  RUN_TEST(test_card_interrupts_a_token_which_then_restarts);
  RUN_TEST(test_card_arrives_while_a_token_is_moving);
  RUN_TEST(test_card_removed_before_the_token_stops_moving);
  RUN_TEST(test_bad_cards_give_red_and_oops);
  RUN_TEST(test_play_pressed_before_the_card_is_read);
  RUN_TEST(test_radio_plays_each_song_once_then_stops);
  RUN_TEST(test_radio_previous_and_loop);
  RUN_TEST(test_empty_radio_gives_oops);
  RUN_TEST(test_radio_skips_missing_songs_but_gives_up_if_all_are);
  RUN_TEST(test_mode_switch);
}

#include "../run_tests.h"
