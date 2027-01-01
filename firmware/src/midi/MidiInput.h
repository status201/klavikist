#pragma once

#include "MidiListener.h"

/// The MIDI socket. Hides the MIDI library, which only accepts plain functions
/// as handlers, so there is one socket and one listener.
namespace klavikist::midi_input {

void begin(MidiListener &listener);

/// Reads at most one message. Call this from every pass of the main loop.
void poll();

}  // namespace klavikist::midi_input
