#include <unity.h>

#include "ScreenSelector.h"

using namespace klavikist;

namespace {
constexpr uint32_t NOW = 10000;

void expectScreen(ScreenId expected, const ScreenSelector &selector, uint32_t nowMs) {
  TEST_ASSERT_TRUE(selector.current(nowMs) == expected);
}
}  // namespace

void setUp() {}
void tearDown() {}

void test_starts_on_the_home_screen() {
  const ScreenSelector selector;
  expectScreen(ScreenId::Home, selector, 0);
}

void test_turning_a_knob_shows_its_parameter() {
  ScreenSelector selector;
  selector.showParameter(ParameterId::Cutoff, NOW);
  expectScreen(ScreenId::Parameter, selector, NOW);
  TEST_ASSERT_TRUE(selector.activeParameter() == ParameterId::Cutoff);
}

void test_parameter_screen_disappears_by_itself() {
  ScreenSelector selector;
  selector.showParameter(ParameterId::Cutoff, NOW);
  expectScreen(ScreenId::Parameter, selector, NOW + ScreenSelector::PARAMETER_VISIBLE_MS - 1);
  expectScreen(ScreenId::Home, selector, NOW + ScreenSelector::PARAMETER_VISIBLE_MS);
}

void test_event_log_stays_open_while_knobs_turn() {
  ScreenSelector selector;
  selector.toggleEventLog();
  selector.showParameter(ParameterId::Cutoff, NOW);
  expectScreen(ScreenId::EventLog, selector, NOW);
  selector.toggleEventLog();
  expectScreen(ScreenId::Parameter, selector, NOW);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_starts_on_the_home_screen);
  RUN_TEST(test_turning_a_knob_shows_its_parameter);
  RUN_TEST(test_parameter_screen_disappears_by_itself);
  RUN_TEST(test_event_log_stays_open_while_knobs_turn);
  return UNITY_END();
}
