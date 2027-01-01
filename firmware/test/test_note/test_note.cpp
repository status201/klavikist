#include <unity.h>

#include "Note.h"

using namespace klavikist;

void setUp() {}
void tearDown() {}

void test_a_above_middle_c_is_440_hz() { TEST_ASSERT_FLOAT_WITHIN(0.01f, 440.0f, noteToFrequency(69)); }

void test_an_octave_doubles_the_frequency() {
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.0f * noteToFrequency(60), noteToFrequency(72));
}

void expectName(uint8_t note, const char *expected) {
  char name[8];
  formatNoteName(note, name, sizeof(name));
  TEST_ASSERT_EQUAL_STRING(expected, name);
}

void test_note_names_follow_the_keystep_octaves() {
  expectName(0, "C-2");
  expectName(60, "C3");
  expectName(66, "F#3");
  expectName(127, "G8");
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_a_above_middle_c_is_440_hz);
  RUN_TEST(test_an_octave_doubles_the_frequency);
  RUN_TEST(test_note_names_follow_the_keystep_octaves);
  return UNITY_END();
}
