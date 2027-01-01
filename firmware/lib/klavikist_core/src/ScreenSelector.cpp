#include "ScreenSelector.h"

namespace klavikist {

void ScreenSelector::showParameter(ParameterId id, uint32_t nowMs) {
  activeParameter_ = id;
  parameterShownAtMs_ = nowMs;
  parameterShown_ = true;
}

ScreenId ScreenSelector::current(uint32_t nowMs) const {
  if (eventLogOpen_) return ScreenId::EventLog;
  const bool recent = parameterShown_ && nowMs - parameterShownAtMs_ < PARAMETER_VISIBLE_MS;
  return recent ? ScreenId::Parameter : ScreenId::Home;
}

}  // namespace klavikist
