#pragma once

#include <U8g2lib.h>

#include <cstdint>

#include "Screen.h"

namespace klavikist {

/// The SSD1309 display. Sends a frame in small pieces, so notes never wait for it.
class OledDisplay {
 public:
  /// Returns false when no display answers. The synth then works without one.
  bool begin();

  /// True when the previous frame is complete and it is time for a new one.
  bool isReadyForFrame(uint32_t nowMs) const;
  void startFrame(const Screen &screen, uint32_t nowMs);

  /// Sends the next row of the current frame, if there is one.
  void sendNextRow();

 private:
  static constexpr uint8_t ROW_COUNT = 8;      // rows of eight pixels high
  static constexpr uint8_t TILES_PER_ROW = 16;

  U8G2_SSD1309_128X64_NONAME0_F_HW_I2C canvas_{U8G2_R0, U8X8_PIN_NONE};
  uint8_t nextRow_ = ROW_COUNT;
  uint32_t lastFrameMs_ = 0;
  bool present_ = false;
};

}  // namespace klavikist
