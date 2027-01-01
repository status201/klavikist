#include "EventLogScreen.h"

#include "Canvas.h"

namespace klavikist {

void EventLogScreen::draw(U8G2 &canvas) const {
  constexpr int FIRST_BASELINE = 18;
  constexpr int LINE_HEIGHT = 9;
  canvas.setFont(u8g2_font_5x7_tf);
  canvas::drawInverted(canvas, 0, 0, canvas::WIDTH, LINE_HEIGHT, [&canvas] { canvas.drawStr(2, 7, "MIDI LOG"); });
  for (size_t i = 0; i < EventLog::LINE_COUNT; i++) {
    canvas.drawStr(0, FIRST_BASELINE + i * LINE_HEIGHT, log_.line(i));
  }
}

}  // namespace klavikist
