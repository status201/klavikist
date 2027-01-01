#pragma once

#include <cstdint>

namespace klavikist {

/// Receives decoded MIDI messages. Channels are 1..16, data bytes 0..127.
class MidiListener {
 public:
  virtual void onNoteOn(uint8_t channel, uint8_t note, uint8_t velocity) = 0;
  virtual void onNoteOff(uint8_t channel, uint8_t note) = 0;
  virtual void onControlChange(uint8_t channel, uint8_t controlChange, uint8_t value) = 0;
  virtual void onPitchBend(uint8_t channel, int value) = 0;  // -8192..8191
  virtual void onAftertouch(uint8_t channel, uint8_t pressure) = 0;
  virtual void onProgramChange(uint8_t channel, uint8_t program) = 0;
  virtual void onStart() = 0;
  virtual void onContinue() = 0;
  virtual void onStop() = 0;
  virtual void onClock() = 0;

 protected:
  ~MidiListener() = default;
};

}  // namespace klavikist
