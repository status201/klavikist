#include "Note.h"

#include <cmath>
#include <cstdio>

namespace klavikist {

namespace {
constexpr float CONCERT_PITCH_HZ = 440.0f;
constexpr float CONCERT_PITCH_NOTE = 69.0f;
constexpr int NOTES_PER_OCTAVE = 12;
constexpr int LOWEST_OCTAVE = -2;
const char *const PITCH_CLASSES[NOTES_PER_OCTAVE] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
}  // namespace

float noteToFrequency(float note) {
  return CONCERT_PITCH_HZ * std::pow(2.0f, (note - CONCERT_PITCH_NOTE) / NOTES_PER_OCTAVE);
}

void formatNoteName(uint8_t note, char *out, size_t size) {
  std::snprintf(out, size, "%s%d", PITCH_CLASSES[note % NOTES_PER_OCTAVE],
                note / NOTES_PER_OCTAVE + LOWEST_OCTAVE);
}

}  // namespace klavikist
