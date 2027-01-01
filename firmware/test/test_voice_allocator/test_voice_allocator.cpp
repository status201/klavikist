#include <unity.h>

#include "VoiceAllocator.h"

using namespace klavikist;

namespace {
constexpr uint8_t CHANNEL = 1;
constexpr uint8_t OTHER_CHANNEL = 2;

void fillAllVoices(VoiceAllocator &allocator) {
  for (uint8_t i = 0; i < VOICE_COUNT; i++) allocator.press(CHANNEL, 60 + i);
}
}  // namespace

void setUp() {}
void tearDown() {}

void test_each_note_gets_its_own_voice() {
  VoiceAllocator allocator;
  VoiceMask used;
  for (uint8_t i = 0; i < VOICE_COUNT; i++) used.set(allocator.press(CHANNEL, 60 + i));
  TEST_ASSERT_TRUE(used.all());
}

void test_repeated_note_reuses_its_voice() {
  VoiceAllocator allocator;
  const size_t first = allocator.press(CHANNEL, 60);
  allocator.press(CHANNEL, 64);
  TEST_ASSERT_EQUAL(first, allocator.press(CHANNEL, 60));
}

void test_same_note_on_another_channel_gets_another_voice() {
  VoiceAllocator allocator;
  const size_t first = allocator.press(CHANNEL, 60);
  TEST_ASSERT_NOT_EQUAL(first, allocator.press(OTHER_CHANNEL, 60));
}

void test_ninth_note_steals_the_oldest_voice() {
  VoiceAllocator allocator;
  const size_t oldest = allocator.press(CHANNEL, 40);
  for (uint8_t i = 1; i < VOICE_COUNT; i++) allocator.press(CHANNEL, 40 + i);
  TEST_ASSERT_EQUAL(oldest, allocator.press(CHANNEL, 80));
}

void test_free_voice_is_preferred_over_stealing() {
  VoiceAllocator allocator;
  fillAllVoices(allocator);
  const VoiceMask released = allocator.release(CHANNEL, 65);
  TEST_ASSERT_TRUE(released.test(allocator.press(CHANNEL, 80)));
}

void test_release_silences_only_that_note() {
  VoiceAllocator allocator;
  const size_t index = allocator.press(CHANNEL, 60);
  allocator.press(CHANNEL, 64);
  const VoiceMask silenced = allocator.release(CHANNEL, 60);
  TEST_ASSERT_EQUAL(1, silenced.count());
  TEST_ASSERT_TRUE(silenced.test(index));
}

void test_sustain_holds_notes_until_the_pedal_is_up() {
  VoiceAllocator allocator;
  allocator.press(CHANNEL, 60);
  const size_t stillHeld = allocator.press(CHANNEL, 64);
  allocator.setSustain(true);
  TEST_ASSERT_TRUE(allocator.release(CHANNEL, 60).none());

  const VoiceMask silenced = allocator.setSustain(false);
  TEST_ASSERT_EQUAL(1, silenced.count());
  TEST_ASSERT_FALSE(silenced.test(stillHeld));
}

void test_release_all_overrides_the_sustain_pedal() {
  VoiceAllocator allocator;
  fillAllVoices(allocator);
  allocator.setSustain(true);
  TEST_ASSERT_TRUE(allocator.releaseAll().all());
}

void test_held_voices_are_in_playing_order() {
  VoiceAllocator allocator;
  fillAllVoices(allocator);
  allocator.releaseAll();
  const uint8_t played[] = {63, 60, 67};
  for (uint8_t note : played) allocator.press(CHANNEL, note);

  const auto held = allocator.heldVoices();
  TEST_ASSERT_EQUAL(3, held.count);
  for (size_t i = 0; i < held.count; i++) {
    TEST_ASSERT_EQUAL_UINT8(played[i], allocator.voice(held.indices[i]).note);
  }
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_each_note_gets_its_own_voice);
  RUN_TEST(test_repeated_note_reuses_its_voice);
  RUN_TEST(test_same_note_on_another_channel_gets_another_voice);
  RUN_TEST(test_ninth_note_steals_the_oldest_voice);
  RUN_TEST(test_free_voice_is_preferred_over_stealing);
  RUN_TEST(test_release_silences_only_that_note);
  RUN_TEST(test_sustain_holds_notes_until_the_pedal_is_up);
  RUN_TEST(test_release_all_overrides_the_sustain_pedal);
  RUN_TEST(test_held_voices_are_in_playing_order);
  return UNITY_END();
}
