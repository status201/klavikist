#include "SynthEngine.h"

#include <Note.h>

#include <algorithm>
#include <cmath>

namespace klavikist {

namespace {
constexpr float GROUP_LEVEL = 0.45f;  // headroom for eight voices
constexpr float SOFTEST_NOTE_LEVEL = 0.15f;
constexpr float VELOCITY_RANGE = 0.55f;
constexpr float MODULATION_TO_CUTOFF = 0.35f;  // share of the cutoff range
constexpr float AFTERTOUCH_TO_CUTOFF = 0.25f;
constexpr uint32_t PITCH_UPDATE_INTERVAL_MS = 2;
}  // namespace

SynthEngine::SynthEngine(const ParameterSet &parameters) : parameters_(parameters) {
  connectVoices();
  effects_.connectInput(level_);
  output_.connectInput(effects_.output());
}

bool SynthEngine::begin() {
  for (size_t i = 0; i < PARAMETER_COUNT; i++) applyParameter(static_cast<ParameterId>(i));
  return output_.begin();
}

void SynthEngine::update(uint32_t nowMs) {
  const uint32_t elapsedMs = nowMs - lastPitchUpdateMs_;
  if (elapsedMs < PITCH_UPDATE_INTERVAL_MS) return;
  lastPitchUpdateMs_ = nowMs;

  vibratoPhase_ += parameters_.value(ParameterId::VibratoRate) * elapsedMs / 1000.0f;
  vibratoPhase_ -= std::floor(vibratoPhase_);
  updatePitches();
}

void SynthEngine::startNote(uint8_t channel, uint8_t note, uint8_t velocity) {
  const float level = SOFTEST_NOTE_LEVEL + VELOCITY_RANGE * velocity / MIDI_VALUE_MAX;
  const size_t index = allocator_.press(channel, note);
  voices_[index].start(noteToFrequency(note + controls_.pitchBendSemitones + vibratoSemitones()), level);
}

void SynthEngine::stopNote(uint8_t channel, uint8_t note) { stopVoices(allocator_.release(channel, note)); }

void SynthEngine::stopAllNotes() { stopVoices(allocator_.releaseAll()); }

void SynthEngine::setSustain(bool down) { stopVoices(allocator_.setSustain(down)); }

void SynthEngine::setModulation(float amount) {
  controls_.modulation = amount;
  updateBrightness();
}

void SynthEngine::setAftertouch(float amount) {
  controls_.aftertouch = amount;
  updateBrightness();
}

void SynthEngine::setExpression(float amount) {
  controls_.expression = amount;
  updateLevel();
}

void SynthEngine::applyParameter(ParameterId id) {
  const float value = parameters_.value(id);
  switch (id) {
    case ParameterId::ReverbMix: effects_.setReverbMix(value); break;
    case ParameterId::ReverbSize: effects_.setReverbSize(value); break;
    case ParameterId::DelayMix: effects_.setDelayMix(value); break;
    case ParameterId::DelayTime: effects_.setDelayTime(value); break;
    case ParameterId::DelayFeedback: effects_.setDelayFeedback(value); break;
    case ParameterId::Cutoff: updateBrightness(); break;
    case ParameterId::Resonance: forEachVoice([value](SynthVoice &v) { v.filter().resonance(value); }); break;
    case ParameterId::Attack: forEachVoice([value](SynthVoice &v) { v.envelope().attack(value); }); break;
    case ParameterId::Decay: forEachVoice([value](SynthVoice &v) { v.envelope().decay(value); }); break;
    case ParameterId::Sustain: forEachVoice([value](SynthVoice &v) { v.envelope().sustain(value); }); break;
    case ParameterId::Release: forEachVoice([value](SynthVoice &v) { v.envelope().release(value); }); break;
    case ParameterId::Waveform: forEachVoice([this](SynthVoice &v) { v.setWaveform(parameters_.waveform()); }); break;
    case ParameterId::SubLevel: forEachVoice([value](SynthVoice &v) { v.setSubLevel(value); }); break;
    case ParameterId::Volume: updateLevel(); break;
    case ParameterId::VibratoRate:
    case ParameterId::VibratoDepth:
    case ParameterId::Count: break;  // vibrato is read on every pitch update
  }
}

void SynthEngine::connectVoices() {
  for (size_t i = 0; i < VOICE_COUNT; i++) {
    AudioMixer4 &group = groups_[i / GROUP_SIZE];
    group.gain(i % GROUP_SIZE, GROUP_LEVEL);
    voiceToGroup_[i].connect(voices_[i].output(), 0, group, i % GROUP_SIZE);
  }
  for (size_t i = 0; i < GROUP_COUNT; i++) groupToLevel_[i].connect(groups_[i], 0, level_, i);
}

void SynthEngine::updateBrightness() {
  const ParameterSpec &cutoff = specOf(ParameterId::Cutoff);
  const float extra = MODULATION_TO_CUTOFF * controls_.modulation + AFTERTOUCH_TO_CUTOFF * controls_.aftertouch;
  const float opened = parameters_.value(ParameterId::Cutoff) * std::pow(cutoff.maximum / cutoff.minimum, extra);
  const float frequency = std::min(opened, cutoff.maximum);
  forEachVoice([frequency](SynthVoice &voice) { voice.filter().frequency(frequency); });
}

void SynthEngine::updateLevel() {
  const float level = parameters_.value(ParameterId::Volume) * controls_.expression;
  for (size_t i = 0; i < GROUP_COUNT; i++) level_.gain(i, level);
}

void SynthEngine::updatePitches() {
  const float offset = controls_.pitchBendSemitones + vibratoSemitones();
  for (size_t i = 0; i < VOICE_COUNT; i++) {
    voices_[i].setFrequency(noteToFrequency(allocator_.voice(i).note + offset));
  }
}

float SynthEngine::vibratoSemitones() const {
  constexpr float FULL_CIRCLE = 6.2831853f;
  return parameters_.value(ParameterId::VibratoDepth) * std::sin(FULL_CIRCLE * vibratoPhase_);
}

void SynthEngine::stopVoices(const VoiceMask &voices) {
  for (size_t i = 0; i < VOICE_COUNT; i++) {
    if (voices.test(i)) voices_[i].stop();
  }
}

}  // namespace klavikist
