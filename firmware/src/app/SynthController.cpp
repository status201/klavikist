#include "SynthController.h"

#include <Arduino.h>

namespace klavikist {

namespace {
constexpr float PITCH_BEND_RANGE_SEMITONES = 2.0f;
constexpr float PITCH_BEND_MAX = 8192.0f;
constexpr uint8_t PEDAL_DOWN_FROM = 64;

// Control numbers fixed by the MIDI standard.
constexpr uint8_t CC_MODULATION = 1;
constexpr uint8_t CC_EXPRESSION = 11;
constexpr uint8_t CC_SUSTAIN = 64;
constexpr uint8_t CC_ALL_SOUND_OFF = 120;
constexpr uint8_t CC_ALL_NOTES_OFF = 123;

float toAmount(uint8_t value) { return static_cast<float>(value) / MIDI_VALUE_MAX; }
}  // namespace

void SynthController::onNoteOn(uint8_t channel, uint8_t note, uint8_t velocity) {
  hasReceivedNote_ = true;
  engine_.startNote(channel, note, velocity);
  reporter_.note(channel, note, velocity);
}

void SynthController::onNoteOff(uint8_t channel, uint8_t note) { engine_.stopNote(channel, note); }

void SynthController::onControlChange(uint8_t channel, uint8_t controlChange, uint8_t value) {
  if (const ParameterSpec *spec = findByControlChange(controlChange)) {
    changeParameter(channel, *spec, value);
    return;
  }
  const char *name = applyPerformanceControl(controlChange, value);
  reporter_.control(channel, controlChange, value, name ? name : "not mapped");
}

void SynthController::onPitchBend(uint8_t channel, int value) {
  engine_.setPitchBend(PITCH_BEND_RANGE_SEMITONES * value / PITCH_BEND_MAX);
  reporter_.value(channel, "PITCH", value);
}

void SynthController::onAftertouch(uint8_t channel, uint8_t pressure) {
  engine_.setAftertouch(toAmount(pressure));
  reporter_.value(channel, "AFTERTOUCH", pressure);
}

void SynthController::onProgramChange(uint8_t channel, uint8_t program) {
  reporter_.value(channel, "PROGRAM", program + 1);  // players count from 1
}

void SynthController::onStart() { reporter_.message("START"); }

void SynthController::onContinue() { reporter_.message("CONTINUE"); }

void SynthController::onStop() {
  reporter_.message("STOP");
  screens_.toggleEventLog();
}

void SynthController::onClock() { tempo_.tick(micros()); }

void SynthController::changeParameter(uint8_t channel, const ParameterSpec &spec, uint8_t value) {
  parameters_.setPosition(spec.id, value);
  engine_.applyParameter(spec.id);
  screens_.showParameter(spec.id, millis());
  reporter_.parameter(channel, spec, parameters_);
}

const char *SynthController::applyPerformanceControl(uint8_t controlChange, uint8_t value) {
  switch (controlChange) {
    case CC_MODULATION:
      engine_.setModulation(toAmount(value));
      return "Mod strip";
    case CC_EXPRESSION:
      engine_.setExpression(toAmount(value));
      return "Expression";
    case CC_SUSTAIN:
      engine_.setSustain(value >= PEDAL_DOWN_FROM);
      return "Sustain";
    case CC_ALL_SOUND_OFF:
    case CC_ALL_NOTES_OFF:
      engine_.stopAllNotes();
      return "Notes off";
    default:
      return nullptr;
  }
}

}  // namespace klavikist
