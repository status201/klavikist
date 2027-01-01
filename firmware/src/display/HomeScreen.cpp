#include "HomeScreen.h"

#include <Arduino.h>
#include <Note.h>

#include <cmath>
#include <cstdio>

#include "Canvas.h"

namespace klavikist {

void HomeScreen::draw(U8G2 &canvas) const {
  drawHeader(canvas);
  drawHeldNotes(canvas);
  canvas.setFont(u8g2_font_5x7_tf);
  drawVoices(canvas);
  drawControls(canvas);
}

void HomeScreen::drawHeader(U8G2 &canvas) const {
  canvas.setFont(u8g2_font_helvB10_tf);
  canvas.drawStr(0, 12, waveformName(parameters_.waveform()));

  char tempo[16] = "no clock";
  const float beatsPerMinute = tempo_.beatsPerMinute(micros());
  if (beatsPerMinute > 0.0f) snprintf(tempo, sizeof(tempo), "%ld BPM", std::lround(beatsPerMinute));
  canvas.setFont(u8g2_font_6x10_tf);
  canvas::drawTextRight(canvas, canvas::WIDTH, 10, tempo);
  canvas.drawHLine(0, 16, canvas::WIDTH);
}

void HomeScreen::drawHeldNotes(U8G2 &canvas) const {
  constexpr int SPACING = 6;
  const VoiceAllocator::HeldVoices held = voices_.heldVoices();
  if (held.count == 0) {
    canvas.setFont(u8g2_font_6x10_tf);
    canvas.drawStr(0, 34, "play something...");
    return;
  }

  canvas.setFont(u8g2_font_helvB12_tf);
  int x = 0;
  for (size_t i = 0; i < held.count; i++) {
    char name[8];
    formatNoteName(voices_.voice(held.indices[i]).note, name, sizeof(name));
    const int width = canvas.getStrWidth(name);
    if (x + width > canvas::WIDTH) break;
    canvas.drawStr(x, 36, name);
    x += width + SPACING;
  }
}

void HomeScreen::drawVoices(U8G2 &canvas) const {
  constexpr int SIZE = 6;
  constexpr int PITCH = 8;
  for (size_t i = 0; i < VOICE_COUNT; i++) {
    canvas::drawMeter(canvas, i * PITCH, 46, SIZE, SIZE, voices_.voice(i).sounding ? 1.0f : 0.0f);
  }
  canvas.drawStr(0, 63, "VOICES");
}

void HomeScreen::drawControls(U8G2 &canvas) const {
  const auto drawControl = [&canvas](const char *label, int baseline, float amount) {
    canvas.drawStr(72, baseline, label);
    canvas::drawMeter(canvas, 90, baseline - 6, 38, 6, amount);
  };
  drawControl("MOD", 52, controls_.modulation);
  drawControl("AFT", 63, controls_.aftertouch);
}

}  // namespace klavikist
