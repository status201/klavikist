#pragma once

#include <EventLog.h>
#include <Parameter.h>

#include <cstdint>

namespace klavikist {

/// Describes events as text, for the event log and the serial monitor alike.
class EventReporter {
 public:
  explicit EventReporter(EventLog &log) : log_(log) {}

  void note(uint8_t channel, uint8_t note, uint8_t velocity);
  void parameter(uint8_t channel, const ParameterSpec &spec, const ParameterSet &parameters);
  void control(uint8_t channel, uint8_t controlChange, uint8_t value, const char *name);
  void value(uint8_t channel, const char *name, int value);
  void message(const char *text);

 private:
  void report(const char *format, ...) __attribute__((format(printf, 2, 3)));

  EventLog &log_;
};

}  // namespace klavikist
