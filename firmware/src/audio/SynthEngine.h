#pragma once

#include <Audio.h>
#include <Parameter.h>
#include <PerformanceControls.h>
#include <VoiceAllocator.h>

#include <array>

#include "AudioOutput.h"
#include "EffectsSection.h"
#include "SynthVoice.h"

namespace klavikist {

/// Turns notes, parameters and performance controls into sound.
class SynthEngine {
 public:
  explicit SynthEngine(const ParameterSet &parameters);

  /// Returns false when the audio hardware does not answer.
  bool begin();

  /// Keeps the pitch moving. Call this from every pass of the main loop.
  void update(uint32_t nowMs);

  void startNote(uint8_t channel, uint8_t note, uint8_t velocity);
  void stopNote(uint8_t channel, uint8_t note);
  void stopAllNotes();

  void setSustain(bool down);
  void setPitchBend(float semitones) { controls_.pitchBendSemitones = semitones; }
  void setModulation(float amount);
  void setAftertouch(float amount);
  void setExpression(float amount);

  /// Makes a changed parameter audible.
  void applyParameter(ParameterId id);

  const VoiceAllocator &voiceStates() const { return allocator_; }
  const PerformanceControls &controls() const { return controls_; }

 private:
  static constexpr size_t GROUP_SIZE = 4;  // inputs of one mixer
  static constexpr size_t GROUP_COUNT = VOICE_COUNT / GROUP_SIZE;

  void connectVoices();
  void updateBrightness();
  void updateLevel();
  void updatePitches();
  float vibratoSemitones() const;
  void stopVoices(const VoiceMask &voices);

  template <typename Action>
  void forEachVoice(Action action) {
    for (SynthVoice &voice : voices_) action(voice);
  }

  const ParameterSet &parameters_;
  VoiceAllocator allocator_;
  PerformanceControls controls_;
  float vibratoPhase_ = 0.0f;  // 0..1
  uint32_t lastPitchUpdateMs_ = 0;

  // Audio objects run in the order in which they are declared here.
  std::array<SynthVoice, VOICE_COUNT> voices_;
  std::array<AudioMixer4, GROUP_COUNT> groups_;
  AudioMixer4 level_;
  EffectsSection effects_;
  AudioOutput output_;
  std::array<AudioConnection, VOICE_COUNT> voiceToGroup_;
  std::array<AudioConnection, GROUP_COUNT> groupToLevel_;
};

}  // namespace klavikist
