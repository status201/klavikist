#include "ParameterScreen.h"

#include "Canvas.h"

namespace klavikist {

void ParameterScreen::draw(U8G2 &canvas) const {
  const ParameterId active = selector_.activeParameter();
  const size_t bank = bankOf(active);
  drawHeader(canvas, bank);
  drawActiveParameter(canvas, active);
  canvas.setFont(u8g2_font_5x7_tf);
  for (size_t column = 0; column < PARAMETERS_PER_BANK; column++) {
    const ParameterId id = parameterAt(bank, column);
    drawColumn(canvas, column, id, id == active);
  }
}

void ParameterScreen::drawHeader(U8G2 &canvas, size_t bank) const {
  const char letter[] = {static_cast<char>('A' + bank), '\0'};
  canvas.setFont(u8g2_font_6x10_tf);
  canvas::drawInverted(canvas, 0, 0, canvas::WIDTH, 12, [&] {
    canvas.drawStr(3, 9, letter);
    canvas.drawStr(14, 9, bankName(bank));
  });
}

void ParameterScreen::drawActiveParameter(U8G2 &canvas, ParameterId active) const {
  char value[16];
  parameters_.format(active, value, sizeof(value));
  const char *name = specOf(active).name;

  if (bankOf(active) == bankOf(ParameterId::Attack)) {
    drawEnvelope(canvas, 2, 16, 66, 22);
    canvas.drawStr(74, 24, name);
    canvas.drawStr(74, 37, value);
  } else {
    canvas.drawStr(2, 23, name);
    canvas.setFont(u8g2_font_helvB12_tf);
    canvas::drawTextRight(canvas, canvas::WIDTH - 2, 38, value);
  }
}

void ParameterScreen::drawEnvelope(U8G2 &canvas, int x, int y, int width, int height) const {
  constexpr int MINIMUM_WIDTH = 2;  // keeps very short stages visible
  const int stageWidth = width / 4;
  const auto widthOf = [&](ParameterId id) {
    return MINIMUM_WIDTH + static_cast<int>(amount(id) * (stageWidth - MINIMUM_WIDTH));
  };

  const int bottom = y + height;
  const int sustainY = bottom - static_cast<int>(amount(ParameterId::Sustain) * height);
  const int peakX = x + widthOf(ParameterId::Attack);
  const int sustainX = peakX + widthOf(ParameterId::Decay);
  const int releaseX = sustainX + stageWidth;
  const int endX = releaseX + widthOf(ParameterId::Release);

  canvas.drawLine(x, bottom, peakX, y);
  canvas.drawLine(peakX, y, sustainX, sustainY);
  canvas.drawLine(sustainX, sustainY, releaseX, sustainY);
  canvas.drawLine(releaseX, sustainY, endX, bottom);
}

void ParameterScreen::drawColumn(U8G2 &canvas, size_t column, ParameterId id, bool active) const {
  constexpr int COLUMN_WIDTH = canvas::WIDTH / PARAMETERS_PER_BANK;
  const int x = column * COLUMN_WIDTH;
  const auto drawLabel = [&] {
    canvas::drawTextCentered(canvas, x + COLUMN_WIDTH / 2, 62, specOf(id).shortName);
  };

  canvas::drawMeter(canvas, x + 2, 43, COLUMN_WIDTH - 4, 6, amount(id));
  if (active) {
    canvas::drawInverted(canvas, x + 1, 53, COLUMN_WIDTH - 2, 11, drawLabel);
  } else {
    drawLabel();
  }
}

float ParameterScreen::amount(ParameterId id) const {
  return static_cast<float>(parameters_.position(id)) / MIDI_VALUE_MAX;
}

}  // namespace klavikist
