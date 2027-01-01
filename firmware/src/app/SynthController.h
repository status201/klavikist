#pragma once

#include <Parameter.h>
#include <ScreenSelector.h>
#include <TempoTracker.h>

#include "../audio/SynthEngine.h"
#include "../midi/MidiListener.h"
#include "EventReporter.h"

namespace klavikist {

/// Gives every MIDI message its meaning: which part of the synth it changes.
class SynthController final : public MidiListener {
 public:
  SynthController(ParameterSet &parameters, SynthEngine &engine, TempoTracker &tempo, ScreenSelector &screens,
                  EventReporter &reporter)
      : parameters_(parameters), engine_(engine), tempo_(tempo), screens_(screens), reporter_(reporter) {}

  void onNoteOn(uint8_t channel, uint8_t note, uint8_t velocity) override;
  void onNoteOff(uint8_t channel, uint8_t note) override;
  void onControlChange(uint8_t channel, uint8_t controlChange, uint8_t value) override;
  void onPitchBend(uint8_t channel, int value) override;
  void onAftertouch(uint8_t channel, uint8_t pressure) override;
  void onProgramChange(uint8_t channel, uint8_t program) override;
  void onStart() override;
  void onContinue() override;
  void onStop() override;
  void onClock() override;

  bool hasReceivedNote() const { return hasReceivedNote_; }

 private:
  void changeParameter(uint8_t channel, const ParameterSpec &spec, uint8_t value);

  /// Returns the name of the control, or nullptr if the synth ignores it.
  const char *applyPerformanceControl(uint8_t controlChange, uint8_t value);

  ParameterSet &parameters_;
  SynthEngine &engine_;
  TempoTracker &tempo_;
  ScreenSelector &screens_;
  EventReporter &reporter_;
  bool hasReceivedNote_ = false;
};

}  // namespace klavikist
