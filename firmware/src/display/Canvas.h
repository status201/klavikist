#pragma once

#include <U8g2lib.h>

/// Small drawing helpers shared by the screens.
namespace klavikist::canvas {

constexpr int WIDTH = 128;

/// Filled bar with inverted text drawn on top of it by the given action.
template <typename DrawContent>
void drawInverted(U8G2 &canvas, int x, int y, int width, int height, DrawContent drawContent) {
  canvas.drawBox(x, y, width, height);
  canvas.setDrawColor(0);
  drawContent();
  canvas.setDrawColor(1);
}

void drawTextRight(U8G2 &canvas, int right, int baseline, const char *text);
void drawTextCentered(U8G2 &canvas, int center, int baseline, const char *text);

/// Horizontal bar that is filled for the given amount (0..1).
void drawMeter(U8G2 &canvas, int x, int y, int width, int height, float amount);

}  // namespace klavikist::canvas
