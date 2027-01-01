#include "OledDisplay.h"

#include "../BoardConfig.h"
#include "../I2cBus.h"

namespace klavikist {

namespace {
constexpr uint32_t FRAME_INTERVAL_MS = 50;
}

bool OledDisplay::begin() {
  present_ = isI2cDevicePresent(board::DISPLAY_ADDRESS);
  if (!present_) return false;
  canvas_.setBusClock(board::I2C_CLOCK_HZ);
  return canvas_.begin();
}

bool OledDisplay::isReadyForFrame(uint32_t nowMs) const {
  return present_ && nextRow_ == ROW_COUNT && nowMs - lastFrameMs_ >= FRAME_INTERVAL_MS;
}

void OledDisplay::startFrame(const Screen &screen, uint32_t nowMs) {
  lastFrameMs_ = nowMs;
  canvas_.clearBuffer();
  screen.draw(canvas_);
  nextRow_ = 0;
}

void OledDisplay::sendNextRow() {
  if (nextRow_ < ROW_COUNT) canvas_.updateDisplayArea(0, nextRow_++, TILES_PER_ROW, 1);
}

}  // namespace klavikist
