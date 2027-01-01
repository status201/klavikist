#pragma once

#include <EventLog.h>

#include "Screen.h"

namespace klavikist {

/// The most recent events, for finding out what the keyboard sends.
class EventLogScreen final : public Screen {
 public:
  explicit EventLogScreen(const EventLog &log) : log_(log) {}

  void draw(U8G2 &canvas) const override;

 private:
  const EventLog &log_;
};

}  // namespace klavikist
