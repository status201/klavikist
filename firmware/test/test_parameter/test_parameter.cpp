#include <unity.h>

#include <cstring>

#include "Parameter.h"

using namespace klavikist;

namespace {
template <typename Check>
void forEachParameter(Check check) {
  for (size_t i = 0; i < PARAMETER_COUNT; i++) check(static_cast<ParameterId>(i));
}

void expectText(ParameterId id, uint8_t position, const char *expected) {
  ParameterSet parameters;
  parameters.setPosition(id, position);
  char text[16];
  parameters.format(id, text, sizeof(text));
  TEST_ASSERT_EQUAL_STRING(expected, text);
}
}  // namespace

void setUp() {}
void tearDown() {}

void test_table_is_in_id_order() {
  forEachParameter([](ParameterId id) { TEST_ASSERT_TRUE(specOf(id).id == id); });
}

void test_every_control_change_finds_its_own_parameter() {
  forEachParameter([](ParameterId id) {
    const ParameterSpec *spec = findByControlChange(specOf(id).controlChange);
    TEST_ASSERT_NOT_NULL(spec);
    TEST_ASSERT_TRUE(spec->id == id);
  });
}

void test_unknown_control_change_finds_nothing() { TEST_ASSERT_NULL(findByControlChange(1)); }

void test_short_names_fit_a_display_column() {
  forEachParameter([](ParameterId id) { TEST_ASSERT_LESS_OR_EQUAL(5, std::strlen(specOf(id).shortName)); });
}

void test_new_set_has_the_default_sound() {
  const ParameterSet parameters;
  forEachParameter([&parameters](ParameterId id) {
    TEST_ASSERT_EQUAL_UINT8(specOf(id).defaultPosition, parameters.position(id));
  });
}

void test_values_cover_the_full_range() {
  forEachParameter([](ParameterId id) {
    ParameterSet parameters;
    parameters.setPosition(id, 0);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, specOf(id).minimum, parameters.value(id));
    parameters.setPosition(id, MIDI_VALUE_MAX);
    TEST_ASSERT_FLOAT_WITHIN(specOf(id).maximum * 0.001f, specOf(id).maximum, parameters.value(id));
  });
}

void test_position_is_limited_to_the_midi_range() {
  ParameterSet parameters;
  parameters.setPosition(ParameterId::Volume, 200);
  TEST_ASSERT_EQUAL_UINT8(MIDI_VALUE_MAX, parameters.position(ParameterId::Volume));
}

void test_waveform_knob_has_four_equal_steps() {
  expectText(ParameterId::Waveform, 0, "sawtooth");
  expectText(ParameterId::Waveform, 32, "square");
  expectText(ParameterId::Waveform, 64, "triangle");
  expectText(ParameterId::Waveform, 127, "sine");
}

void test_values_are_shown_in_readable_units() {
  expectText(ParameterId::ReverbMix, 127, "100 %");
  expectText(ParameterId::DelayTime, 0, "20 ms");
  expectText(ParameterId::Release, 127, "5.00 s");
  expectText(ParameterId::Cutoff, 0, "60 Hz");
  expectText(ParameterId::Cutoff, 127, "12.0 kHz");
  expectText(ParameterId::VibratoRate, 0, "0.3 Hz");
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_table_is_in_id_order);
  RUN_TEST(test_every_control_change_finds_its_own_parameter);
  RUN_TEST(test_unknown_control_change_finds_nothing);
  RUN_TEST(test_short_names_fit_a_display_column);
  RUN_TEST(test_new_set_has_the_default_sound);
  RUN_TEST(test_values_cover_the_full_range);
  RUN_TEST(test_position_is_limited_to_the_midi_range);
  RUN_TEST(test_waveform_knob_has_four_equal_steps);
  RUN_TEST(test_values_are_shown_in_readable_units);
  return UNITY_END();
}
