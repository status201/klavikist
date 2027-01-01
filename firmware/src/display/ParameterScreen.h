#pragma once

#include <Parameter.h>
#include <ScreenSelector.h>

#include "Screen.h"

namespace klavikist {

/// The four parameters of one bank, one column per knob, with the active one large.
class ParameterScreen final : public Screen {
 public:
  ParameterScreen(const ParameterSet &parameters, const ScreenSelector &selector)
      : parameters_(parameters), selector_(selector) {}

  void draw(U8G2 &canvas) const override;

 private:
  void drawHeader(U8G2 &canvas, size_t bank) const;
  void drawActiveParameter(U8G2 &canvas, ParameterId active) const;
  void drawEnvelope(U8G2 &canvas, int x, int y, int width, int height) const;
  void drawColumn(U8G2 &canvas, size_t column, ParameterId id, bool active) const;
  float amount(ParameterId id) const;

  const ParameterSet &parameters_;
  const ScreenSelector &selector_;
};

}  // namespace klavikist
