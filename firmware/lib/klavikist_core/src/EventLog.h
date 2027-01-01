#pragma once

#include <array>
#include <cstddef>

namespace klavikist {

/// Remembers the most recent lines of text, oldest first.
class EventLog {
 public:
  static constexpr size_t LINE_COUNT = 6;
  static constexpr size_t LINE_LENGTH = 25;  // characters that fit the display

  /// Adds a line. Longer text is cut off.
  void add(const char *text);

  /// Line 0 is the oldest one. Lines that were never filled are empty.
  const char *line(size_t index) const { return lines_[(next_ + index) % LINE_COUNT].data(); }

 private:
  std::array<std::array<char, LINE_LENGTH + 1>, LINE_COUNT> lines_{};
  size_t next_ = 0;
};

}  // namespace klavikist
