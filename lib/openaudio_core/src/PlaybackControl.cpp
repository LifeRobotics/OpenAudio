#include "PlaybackControl.h"

namespace openaudio {

PlaybackControl::PlaybackControl(PlaybackOutput &output, const TagList &tags,
                                 Mode mode, uint32_t shuffleSeed)
    : output_(output), tags_(tags), mode_(mode), radio_(shuffleSeed) {}

PlaybackSource PlaybackControl::source() const {
  if (card_ != CardStatus::Absent) return PlaybackSource::Card;
  return mode_ == Mode::Radio ? PlaybackSource::Radio : PlaybackSource::Cue;
}

// ---- Buttons

void PlaybackControl::onPlayPause() {
  switch (state_) {
    case PlaybackState::Playing:
      state_ = PlaybackState::Paused;
      output_.pauseSound();
      break;
    case PlaybackState::Paused:
      state_ = PlaybackState::Playing;
      output_.resumeSound();
      break;
    case PlaybackState::Loading:
      break;  // Already on its way
    case PlaybackState::Waiting:
      startCurrent();
      break;
  }
}

void PlaybackControl::onStop() {
  stopSound();
  state_ = PlaybackState::Waiting;
  playWhenRead_ = false;
  loop1_ = false;  // FR-083
  loop_ = false;
  output_.cancelSleepTimer();  // FR-072
}

void PlaybackControl::onNext() {
  loop1_ = false;  // FR-083
  if (source() == PlaybackSource::Cue) {
    stopSound();
    state_ = PlaybackState::Loading;
    // If a token is already moving, wait for it instead of skipping it.
    if (!tokenMoving_) changeToken();
    return;
  }
  moveOn();
}

void PlaybackControl::onPrevious() {
  switch (source()) {
    case PlaybackSource::Cue:
      return;  // FR-082
    case PlaybackSource::Card:
      if (card_ == CardStatus::Good && albumTrack_ > 1) albumTrack_--;
      break;
    case PlaybackSource::Radio:
      radio_.previous();
      break;
  }
  startCurrent();
}

void PlaybackControl::onLoop1() { loop1_ = !loop1_; }

void PlaybackControl::onLoop() {
  if (source() != PlaybackSource::Cue) loop_ = !loop_;  // FR-082
}

void PlaybackControl::onModeChanged(Mode mode) {
  if (mode == mode_) return;
  mode_ = mode;
  if (source() == PlaybackSource::Card) return;  // FR-079
  stopSound();
  state_ = PlaybackState::Waiting;
}

// ---- Tags

void PlaybackControl::onTokenRead(const TagId &id) {
  tokenMoving_ = false;
  tokenAtReader_ = true;
  token_ = id;
  // Otherwise it was interrupted while moving, and waits at the reader.
  if (state_ == PlaybackState::Loading) startToken();
}

void PlaybackControl::onCueEmpty() {
  tokenMoving_ = false;
  tokenAtReader_ = false;
  if (state_ == PlaybackState::Loading) state_ = PlaybackState::Waiting;
}

void PlaybackControl::onCardInserted() {
  stopSound();
  state_ = PlaybackState::Waiting;
  card_ = CardStatus::Reading;
  playWhenRead_ = false;
  output_.showCardLight(CardLight::Off);
}

void PlaybackControl::onCardRead(const TagId &id) {
  if (card_ != CardStatus::Reading) return;
  const TagEntry *entry = tags_.find(id);
  uint8_t tracks = 0;
  if (entry != nullptr && entry->type == TagType::Card) {
    tracks = output_.trackCount(entry->folder);
  }
  if (tracks == 0) {  // Not linked, or its files are missing (FR-084)
    rejectCard();
    return;
  }
  card_ = CardStatus::Good;
  albumFolder_ = entry->folder;
  albumTracks_ = tracks;
  albumTrack_ = 1;
  output_.showCardLight(CardLight::Good);
  if (playWhenRead_) startCurrent();
}

void PlaybackControl::onCardUnreadable() {
  if (card_ == CardStatus::Reading) rejectCard();
}

void PlaybackControl::onCardRemoved() {
  stopSound();
  state_ = PlaybackState::Waiting;
  card_ = CardStatus::Absent;
  playWhenRead_ = false;
  output_.showCardLight(CardLight::Off);
}

// ---- Sound

void PlaybackControl::onSoundEnded() {
  soundOn_ = false;
  if (oopsPlaying_) {
    oopsPlaying_ = false;
    // Only a token that is not linked leaves the state at Loading (FR-054).
    if (state_ == PlaybackState::Loading) changeToken();
    return;
  }
  if (state_ != PlaybackState::Playing) return;
  radioMissing_ = 0;
  if (loop1_) {
    startCurrent();
  } else if (source() == PlaybackSource::Cue) {
    state_ = PlaybackState::Loading;
    changeToken();
  } else {
    moveOn();
  }
}

void PlaybackControl::onTrackMissing() {
  if (oopsPlaying_) {  // Even the "oops" sound is missing, so carry on
    onSoundEnded();
    return;
  }
  soundOn_ = false;
  if (state_ != PlaybackState::Playing) return;
  switch (source()) {
    case PlaybackSource::Cue:
      state_ = PlaybackState::Loading;
      startOops();
      break;
    case PlaybackSource::Card:
      rejectCard();
      break;
    case PlaybackSource::Radio:
      // Skip a gap in the numbering, but stop if nothing can be played.
      if (++radioMissing_ >= radio_.count()) {
        radioMissing_ = 0;
        radioStarted_ = false;
        state_ = PlaybackState::Waiting;
        startOops();
      } else {
        moveOn();
      }
      break;
  }
}

void PlaybackControl::onSleepTimerEnded() {
  stopSound();
  state_ = PlaybackState::Waiting;
  playWhenRead_ = false;
}

// ---- Helpers

void PlaybackControl::stopSound() {
  if (soundOn_) output_.stopSound();
  soundOn_ = false;
  oopsPlaying_ = false;
}

void PlaybackControl::changeToken() {
  tokenAtReader_ = false;
  tokenMoving_ = true;
  output_.changeToken();
}

void PlaybackControl::startToken() {
  const TagEntry *entry = tags_.find(token_);
  if (entry != nullptr && entry->type == TagType::Token) {
    startTrack(entry->folder, entry->track);
  } else {
    state_ = PlaybackState::Loading;
    startOops();
  }
}

// Plays the current track of the current source, from its beginning.
void PlaybackControl::startCurrent() {
  switch (source()) {
    case PlaybackSource::Cue:
      if (tokenAtReader_) {
        startToken();
      } else {
        state_ = PlaybackState::Loading;
        if (!tokenMoving_) changeToken();
      }
      break;
    case PlaybackSource::Card:
      if (card_ == CardStatus::Good) {
        startTrack(albumFolder_, albumTrack_);
      } else if (card_ == CardStatus::Reading) {
        playWhenRead_ = true;
      } else {
        startOops();
      }
      break;
    case PlaybackSource::Radio:
      if (!radioStarted_) {
        radio_.start(output_.trackCount(RADIO_FOLDER));
        radioStarted_ = radio_.count() > 0;
      }
      if (radioStarted_) {
        startTrack(RADIO_FOLDER, radio_.current());
      } else {
        startOops();  // FR-056
      }
      break;
  }
}

void PlaybackControl::startTrack(uint8_t folder, uint8_t track) {
  state_ = PlaybackState::Playing;
  soundOn_ = true;
  oopsPlaying_ = false;
  output_.playTrack(folder, track);
}

void PlaybackControl::startOops() {
  soundOn_ = true;
  oopsPlaying_ = true;
  output_.playOops();
}

// Goes to the next track of an album or the radio set, and plays it (FR-081).
void PlaybackControl::moveOn() {
  if (source() == PlaybackSource::Card) {
    if (card_ == CardStatus::Good) {
      if (albumTrack_ < albumTracks_) {
        albumTrack_++;
      } else {
        albumTrack_ = 1;
        if (!loop_) {
          finishSet();
          return;
        }
      }
    }
  } else if (radioStarted_ && !radio_.next()) {
    radioStarted_ = false;  // The next start makes a new order
    if (!loop_) {
      finishSet();
      return;
    }
  }
  startCurrent();
}

void PlaybackControl::finishSet() {
  stopSound();
  state_ = PlaybackState::Waiting;
}

void PlaybackControl::rejectCard() {
  card_ = CardStatus::Bad;
  state_ = PlaybackState::Waiting;
  playWhenRead_ = false;
  output_.showCardLight(CardLight::Bad);
  startOops();
}

}  // namespace openaudio
