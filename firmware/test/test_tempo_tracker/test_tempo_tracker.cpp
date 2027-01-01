#include <unity.h>

#include "TempoTracker.h"

using namespace klavikist;

namespace {
constexpr uint32_t TICK_MICROS_AT_120_BPM = 20833;

uint32_t sendTicks(TempoTracker &tempo, uint32_t startMicros, int count) {
  uint32_t now = startMicros;
  for (int i = 0; i < count; i++) {
    tempo.tick(now);
    now += TICK_MICROS_AT_120_BPM;
  }
  return now;
}
}  // namespace

void setUp() {}
void tearDown() {}

void test_no_clock_means_no_tempo() {
  const TempoTracker tempo;
  TEST_ASSERT_EQUAL_FLOAT(0.0f, tempo.beatsPerMinute(5000));
}

void test_steady_clock_gives_the_tempo() {
  TempoTracker tempo;
  const uint32_t now = sendTicks(tempo, 1000, 48);
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 120.0f, tempo.beatsPerMinute(now));
}

void test_tempo_disappears_when_the_clock_stops() {
  TempoTracker tempo;
  const uint32_t now = sendTicks(tempo, 1000, 48);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, tempo.beatsPerMinute(now + 2000000));
}

void test_pause_does_not_influence_the_new_tempo() {
  TempoTracker tempo;
  const uint32_t stoppedAt = sendTicks(tempo, 1000, 48);
  const uint32_t now = sendTicks(tempo, stoppedAt + 5000000, 3);
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 120.0f, tempo.beatsPerMinute(now));
}

void test_counter_overflow_is_harmless() {
  TempoTracker tempo;
  const uint32_t now = sendTicks(tempo, UINT32_MAX - 3 * TICK_MICROS_AT_120_BPM, 12);
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 120.0f, tempo.beatsPerMinute(now));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_no_clock_means_no_tempo);
  RUN_TEST(test_steady_clock_gives_the_tempo);
  RUN_TEST(test_tempo_disappears_when_the_clock_stops);
  RUN_TEST(test_pause_does_not_influence_the_new_tempo);
  RUN_TEST(test_counter_overflow_is_harmless);
  return UNITY_END();
}
