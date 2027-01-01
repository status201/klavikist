#include "UserInterface.h"

namespace klavikist {

void UserInterface::update(uint32_t nowMs) {
  if (display_.isReadyForFrame(nowMs)) {
    display_.startFrame(currentScreen(nowMs), nowMs);
  } else {
    display_.sendNextRow();
  }
}

const Screen &UserInterface::currentScreen(uint32_t nowMs) const {
  switch (selector_.current(nowMs)) {
    case ScreenId::Parameter: return parameter_;
    case ScreenId::EventLog: return eventLog_;
    default: return home_;
  }
}

}  // namespace klavikist
