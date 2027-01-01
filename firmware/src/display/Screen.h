#pragma once

#include <U8g2lib.h>

namespace klavikist {

/// Something that can fill the whole display.
class Screen {
 public:
  virtual void draw(U8G2 &canvas) const = 0;

 protected:
  ~Screen() = default;
};

}  // namespace klavikist
