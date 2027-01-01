// Klavikist firmware: creates the parts and connects them to each other.
// What the parts do is described in specs/architecture.md.

#include <Arduino.h>
#include <Audio.h>
#include <EventLog.h>
#include <Parameter.h>
#include <ScreenSelector.h>
#include <TempoTracker.h>

#include "BoardConfig.h"
#include "app/EventReporter.h"
#include "app/StartupBeep.h"
#include "app/SynthController.h"
#include "audio/SynthEngine.h"
#include "display/EventLogScreen.h"
#include "display/HomeScreen.h"
#include "display/ParameterScreen.h"
#include "display/UserInterface.h"
#include "midi/MidiInput.h"

using namespace klavikist;

namespace {

constexpr int AUDIO_MEMORY_BLOCKS = 260;  // mostly used by the delay
constexpr uint32_t SERIAL_WAIT_MS = 3000;
constexpr uint32_t CODEC_RETRY_MS = 1000;
constexpr char TOGGLE_LOG_COMMAND = 'd';

ParameterSet parameters;
TempoTracker tempo;
EventLog eventLog;
ScreenSelector screenSelector;

SynthEngine engine(parameters);
EventReporter reporter(eventLog);
SynthController controller(parameters, engine, tempo, screenSelector, reporter);
StartupBeep startupBeep(engine);

const HomeScreen homeScreen(parameters, engine.voiceStates(), engine.controls(), tempo);
const ParameterScreen parameterScreen(parameters, screenSelector);
const EventLogScreen eventLogScreen(eventLog);
UserInterface userInterface(screenSelector, homeScreen, parameterScreen, eventLogScreen);

void waitForSerialMonitor() {
  while (!Serial && millis() < SERIAL_WAIT_MS) {
  }
}

void startEngine() {
  AudioMemory(AUDIO_MEMORY_BLOCKS);
  while (!engine.begin()) {
    Serial.println("Audio Shield not found. Unplug the power and check that it is seated properly.");
    digitalToggle(board::STATUS_LED_PIN);
    delay(CODEC_RETRY_MS);
  }
}

void handleSerialCommand() {
  if (Serial.available() && Serial.read() == TOGGLE_LOG_COMMAND) screenSelector.toggleEventLog();
}

void showActivity() { digitalWrite(board::STATUS_LED_PIN, engine.voiceStates().heldVoices().count > 0); }

}  // namespace

void setup() {
  pinMode(board::STATUS_LED_PIN, OUTPUT);
  Serial.begin(board::SERIAL_BAUD);
  waitForSerialMonitor();

  startEngine();
  Serial.println(userInterface.begin() ? "Display found." : "No display found, continuing without it.");
  midi_input::begin(controller);
  Serial.println("Klavikist is ready.");
}

void loop() {
  const uint32_t nowMs = millis();
  midi_input::poll();
  engine.update(nowMs);
  startupBeep.update(nowMs, !controller.hasReceivedNote());
  userInterface.update(nowMs);
  showActivity();
  handleSerialCommand();
}
