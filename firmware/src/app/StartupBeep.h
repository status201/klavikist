#pragma once

#include <cstdint>

#include "../audio/SynthEngine.h"

namespace klavikist {

/// Beeps until the first note arrives, to show that the audio path works.
class StartupBeep {
 public:
  explicit StartupBeep(SynthEngine &engine) : engine_(engine) {}

  void update(uint32_t nowMs, bool wanted);

 private:
  void start(uint32_t nowMs);
  void stop();

  SynthEngine &engine_;
  uint32_t startedAtMs_ = 0;
  bool sounding_ = false;
  bool hasBeeped_ = false;
};

}  // namespace klavikist
