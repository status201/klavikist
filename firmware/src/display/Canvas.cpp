#include "Canvas.h"

namespace klavikist::canvas {

void drawTextRight(U8G2 &canvas, int right, int baseline, const char *text) {
  canvas.drawStr(right - canvas.getStrWidth(text), baseline, text);
}

void drawTextCentered(U8G2 &canvas, int center, int baseline, const char *text) {
  canvas.drawStr(center - canvas.getStrWidth(text) / 2, baseline, text);
}

void drawMeter(U8G2 &canvas, int x, int y, int width, int height, float amount) {
  canvas.drawFrame(x, y, width, height);
  const int filled = static_cast<int>(amount * width);
  if (filled > 0) canvas.drawBox(x, y, filled, height);
}

}  // namespace klavikist::canvas
