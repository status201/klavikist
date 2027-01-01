#include "MidiInput.h"

#include <MIDI.h>

namespace klavikist::midi_input {

namespace {
MIDI_CREATE_INSTANCE(HardwareSerial, Serial1, midiPort);
MidiListener *target = nullptr;
}  // namespace

void begin(MidiListener &listener) {
  target = &listener;

  midiPort.setHandleNoteOn([](byte channel, byte note, byte velocity) { target->onNoteOn(channel, note, velocity); });
  midiPort.setHandleNoteOff([](byte channel, byte note, byte) { target->onNoteOff(channel, note); });
  midiPort.setHandleControlChange([](byte channel, byte controlChange, byte value) { target->onControlChange(channel, controlChange, value); });
  midiPort.setHandlePitchBend([](byte channel, int value) { target->onPitchBend(channel, value); });
  midiPort.setHandleAfterTouchChannel([](byte channel, byte pressure) { target->onAftertouch(channel, pressure); });
  midiPort.setHandleAfterTouchPoly([](byte channel, byte, byte pressure) { target->onAftertouch(channel, pressure); });
  midiPort.setHandleProgramChange([](byte channel, byte program) { target->onProgramChange(channel, program); });
  midiPort.setHandleStart([] { target->onStart(); });
  midiPort.setHandleContinue([] { target->onContinue(); });
  midiPort.setHandleStop([] { target->onStop(); });
  midiPort.setHandleClock([] { target->onClock(); });

  midiPort.begin(MIDI_CHANNEL_OMNI);
  midiPort.turnThruOff();
}

void poll() { midiPort.read(); }

}  // namespace klavikist::midi_input
