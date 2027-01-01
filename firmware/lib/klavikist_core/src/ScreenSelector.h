#pragma once

#include <cstdint>

#include "Parameter.h"

namespace klavikist {

enum class ScreenId : uint8_t { Home, Parameter, EventLog };

/// Decides which screen is visible. Knows nothing about drawing.
class ScreenSelector {
 public:
  static constexpr uint32_t PARAMETER_VISIBLE_MS = 2000;

  void showParameter(ParameterId id, uint32_t nowMs);
  void toggleEventLog() { eventLogOpen_ = !eventLogOpen_; }

  ScreenId current(uint32_t nowMs) const;
  ParameterId activeParameter() const { return activeParameter_; }

 private:
  ParameterId activeParameter_ = ParameterId::ReverbMix;
  uint32_t parameterShownAtMs_ = 0;
  bool parameterShown_ = false;
  bool eventLogOpen_ = false;
};

}  // namespace klavikist
