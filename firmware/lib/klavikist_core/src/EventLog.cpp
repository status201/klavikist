#include "EventLog.h"

#include <algorithm>
#include <cstring>

namespace klavikist {

void EventLog::add(const char *text) {
  auto &line = lines_[next_];
  line.fill('\0');
  std::memcpy(line.data(), text, std::min(std::strlen(text), LINE_LENGTH));
  next_ = (next_ + 1) % LINE_COUNT;
}

}  // namespace klavikist
