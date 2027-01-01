#pragma once

#include <cstddef>
#include <cstdint>

namespace klavikist {

/// Equal-tempered frequency in Hz. Fractional notes allow pitch bend and vibrato.
float noteToFrequency(float note);

/// Writes names such as "C3" or "F#-1", where MIDI note 60 is C3, as on the KeyStep.
void formatNoteName(uint8_t note, char *out, size_t size);

}  // namespace klavikist
