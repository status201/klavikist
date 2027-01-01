#pragma once

#include <cstdint>

namespace klavikist {

/// Derives the tempo from MIDI clock, which ticks 24 times per quarter note.
class TempoTracker {
 public:
  void tick(uint32_t nowMicros);

  /// Tempo in beats per minute, or 0 when no clock has arrived recently.
  float beatsPerMinute(uint32_t nowMicros) const;

 private:
  uint32_t lastTickMicros_ = 0;
  float averageIntervalMicros_ = 0.0f;
  bool running_ = false;
};

}  // namespace klavikist
