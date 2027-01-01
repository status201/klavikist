#pragma once

namespace klavikist {

/// Positions of the controls that are moved while playing.
struct PerformanceControls {
  float pitchBendSemitones = 0.0f;
  float modulation = 0.0f;  // 0..1
  float aftertouch = 0.0f;  // 0..1
  float expression = 1.0f;  // 0..1
};

}  // namespace klavikist
