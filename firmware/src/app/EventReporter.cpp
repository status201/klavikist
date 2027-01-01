#include "EventReporter.h"

#include <Arduino.h>
#include <Note.h>

#include <cstdarg>
#include <cstdio>

namespace klavikist {

void EventReporter::note(uint8_t channel, uint8_t note, uint8_t velocity) {
  char name[8];
  formatNoteName(note, name, sizeof(name));
  report("%2d NOTE %-4s vel %d", channel, name, velocity);
}

void EventReporter::parameter(uint8_t channel, const ParameterSpec &spec, const ParameterSet &parameters) {
  char text[16];
  parameters.format(spec.id, text, sizeof(text));
  report("%2d %s %s", channel, spec.name, text);
}

void EventReporter::control(uint8_t channel, uint8_t controlChange, uint8_t value, const char *name) {
  report("%2d CC%-3d %3d %s", channel, controlChange, value, name);
}

void EventReporter::value(uint8_t channel, const char *name, int value) { report("%2d %s %d", channel, name, value); }

void EventReporter::message(const char *text) { report("-- %s", text); }

void EventReporter::report(const char *format, ...) {
  char line[64];
  va_list arguments;
  va_start(arguments, format);
  vsnprintf(line, sizeof(line), format, arguments);
  va_end(arguments);
  log_.add(line);
  Serial.println(line);
}

}  // namespace klavikist
