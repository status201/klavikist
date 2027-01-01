#pragma once

#include <ScreenSelector.h>

#include "OledDisplay.h"
#include "Screen.h"

namespace klavikist {

/// Keeps the display showing the screen that the selector asks for.
class UserInterface {
 public:
  UserInterface(const ScreenSelector &selector, const Screen &home, const Screen &parameter, const Screen &eventLog)
      : selector_(selector), home_(home), parameter_(parameter), eventLog_(eventLog) {}

  bool begin() { return display_.begin(); }
  void update(uint32_t nowMs);

 private:
  const Screen &currentScreen(uint32_t nowMs) const;

  const ScreenSelector &selector_;
  const Screen &home_;
  const Screen &parameter_;
  const Screen &eventLog_;
  OledDisplay display_;
};

}  // namespace klavikist
