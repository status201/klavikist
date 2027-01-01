#include "StartupBeep.h"

namespace klavikist {

namespace {
constexpr uint8_t CHANNEL = 16;  // unlikely to clash with the first note played
constexpr uint8_t NOTE = 72;
constexpr uint8_t VELOCITY = 90;
constexpr uint32_t LENGTH_MS = 120;
constexpr uint32_t INTERVAL_MS = 3000;
}  // namespace

void StartupBeep::update(uint32_t nowMs, bool wanted) {
  const uint32_t elapsedMs = nowMs - startedAtMs_;
  if (sounding_ && (!wanted || elapsedMs >= LENGTH_MS)) stop();
  if (wanted && !sounding_ && (!hasBeeped_ || elapsedMs >= INTERVAL_MS)) start(nowMs);
}

void StartupBeep::start(uint32_t nowMs) {
  startedAtMs_ = nowMs;
  sounding_ = true;
  hasBeeped_ = true;
  engine_.startNote(CHANNEL, NOTE, VELOCITY);
}

void StartupBeep::stop() {
  sounding_ = false;
  engine_.stopNote(CHANNEL, NOTE);
}

}  // namespace klavikist
