#pragma once

#include <array>
#include <bitset>
#include <cstddef>
#include <cstdint>

namespace klavikist {

constexpr size_t VOICE_COUNT = 8;

/// One bit per voice, used to say which voices must start their release.
using VoiceMask = std::bitset<VOICE_COUNT>;

/// Decides which voice plays which note. Knows nothing about audio.
class VoiceAllocator {
 public:
  struct Voice {
    uint8_t note = 60;
    uint8_t channel = 1;
    bool keyDown = false;
    bool sounding = false;   // key is down, or the pedal holds the note
    uint32_t startOrder = 0;  // higher means started later
  };

  /// Voices whose key is down, in the order they were played.
  struct HeldVoices {
    std::array<size_t, VOICE_COUNT> indices{};
    size_t count = 0;
  };

  /// Returns the voice to start: the same note, else a free voice, else the oldest one.
  size_t press(uint8_t channel, uint8_t note);

  VoiceMask release(uint8_t channel, uint8_t note);
  VoiceMask setSustain(bool down);
  VoiceMask releaseAll();

  const Voice &voice(size_t index) const { return voices_[index]; }
  HeldVoices heldVoices() const;

 private:
  size_t chooseVoice(uint8_t channel, uint8_t note) const;
  VoiceMask silenceReleasedKeys();

  std::array<Voice, VOICE_COUNT> voices_{};
  uint32_t nextOrder_ = 1;
  bool sustain_ = false;
};

}  // namespace klavikist
