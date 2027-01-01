#include "TempoTracker.h"

namespace klavikist {

namespace {
constexpr float TICKS_PER_BEAT = 24.0f;
constexpr float MICROS_PER_MINUTE = 60000000.0f;
constexpr uint32_t CLOCK_TIMEOUT_MICROS = 1000000;
constexpr float SMOOTHING = 0.05f;
}  // namespace

void TempoTracker::tick(uint32_t nowMicros) {
  const uint32_t interval = nowMicros - lastTickMicros_;
  const bool continues = running_ && interval < CLOCK_TIMEOUT_MICROS;
  lastTickMicros_ = nowMicros;
  running_ = true;

  if (!continues) {
    averageIntervalMicros_ = 0.0f;
  } else if (averageIntervalMicros_ == 0.0f) {
    averageIntervalMicros_ = static_cast<float>(interval);
  } else {
    averageIntervalMicros_ += SMOOTHING * (static_cast<float>(interval) - averageIntervalMicros_);
  }
}

float TempoTracker::beatsPerMinute(uint32_t nowMicros) const {
  const bool stale = nowMicros - lastTickMicros_ >= CLOCK_TIMEOUT_MICROS;
  if (!running_ || stale || averageIntervalMicros_ == 0.0f) return 0.0f;
  return MICROS_PER_MINUTE / (averageIntervalMicros_ * TICKS_PER_BEAT);
}

}  // namespace klavikist
