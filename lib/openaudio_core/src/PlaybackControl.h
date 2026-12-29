// Decides what the player does next. See docs/architecture.md section 5.2.
// It touches no hardware: events come in as function calls, and commands go
// out through PlaybackOutput.
#pragma once

#include <stdint.h>

#include "Shuffle.h"
#include "TagList.h"

namespace openaudio {

enum class PlaybackState { Waiting, Loading, Playing, Paused };
enum class PlaybackSource { Cue, Card, Radio };
enum class Mode { Tokens, Radio };
enum class CardLight { Off, Good, Bad };

// Commands to the other modules. None of them may wait for the work to finish.
class PlaybackOutput {
 public:
  virtual ~PlaybackOutput() {}

  // Starting a sound replaces any other sound.
  virtual void playTrack(uint8_t folder, uint8_t track) = 0;
  virtual void playOops() = 0;
  virtual void pauseSound() = 0;
  virtual void resumeSound() = 0;
  virtual void stopSound() = 0;

  // The number of tracks in a folder, or 0 if it is missing or empty.
  virtual uint8_t trackCount(uint8_t folder) = 0;

  // Eject the token at the reader, if there is one, and load the next.
  // Answered later by onTokenRead() or onCueEmpty().
  virtual void changeToken() = 0;

  virtual void showCardLight(CardLight light) = 0;
  virtual void cancelSleepTimer() = 0;
};

class PlaybackControl {
 public:
  static const uint8_t RADIO_FOLDER = 99;  // DD-021

  PlaybackControl(PlaybackOutput &output, const TagList &tags, Mode mode,
                  uint32_t shuffleSeed);

  // Buttons
  void onPlayPause();
  void onStop();
  void onNext();
  void onPrevious();
  void onLoop1();
  void onLoop();
  void onModeChanged(Mode mode);

  // Tags. A card is first detected by its sensor, and then read.
  void onTokenRead(const TagId &id);
  void onCueEmpty();
  void onCardInserted();
  void onCardRead(const TagId &id);
  void onCardUnreadable();
  void onCardRemoved();

  // Sound. These must only be sent for the sound most recently started, and
  // never for one that was stopped or replaced.
  void onSoundEnded();
  void onTrackMissing();

  void onSleepTimerEnded();

  PlaybackState state() const { return state_; }
  PlaybackSource source() const;
  bool isLoop1On() const { return loop1_; }
  bool isLoopOn() const { return loop_; }

 private:
  enum class CardStatus { Absent, Reading, Good, Bad };

  void stopSound();
  void changeToken();
  void startToken();
  void startCurrent();
  void startTrack(uint8_t folder, uint8_t track);
  void startOops();
  void moveOn();
  void finishSet();
  void rejectCard();

  PlaybackOutput &output_;
  const TagList &tags_;
  Mode mode_;
  PlaybackState state_ = PlaybackState::Waiting;
  bool soundOn_ = false;
  bool oopsPlaying_ = false;
  bool loop1_ = false;
  bool loop_ = false;

  bool tokenAtReader_ = false;
  bool tokenMoving_ = false;
  TagId token_;

  CardStatus card_ = CardStatus::Absent;
  bool playWhenRead_ = false;
  uint8_t albumFolder_ = 0;
  uint8_t albumTrack_ = 1;
  uint8_t albumTracks_ = 0;

  Shuffle radio_;
  bool radioStarted_ = false;
  uint8_t radioMissing_ = 0;
};

}  // namespace openaudio
