#include <unity.h>

#include <cstring>

#include "EventLog.h"

using namespace klavikist;

void setUp() {}
void tearDown() {}

void test_new_log_is_empty() {
  const EventLog log;
  for (size_t i = 0; i < EventLog::LINE_COUNT; i++) TEST_ASSERT_EQUAL_STRING("", log.line(i));
}

void test_oldest_line_disappears_first() {
  EventLog log;
  const char *const lines[] = {"1", "2", "3", "4", "5", "6", "7"};
  for (const char *line : lines) log.add(line);
  TEST_ASSERT_EQUAL_STRING("2", log.line(0));
  TEST_ASSERT_EQUAL_STRING("7", log.line(EventLog::LINE_COUNT - 1));
}

void test_long_line_is_cut_to_the_display_width() {
  EventLog log;
  log.add("this line is much longer than the display can show");
  TEST_ASSERT_EQUAL(EventLog::LINE_LENGTH, std::strlen(log.line(EventLog::LINE_COUNT - 1)));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_new_log_is_empty);
  RUN_TEST(test_oldest_line_disappears_first);
  RUN_TEST(test_long_line_is_cut_to_the_display_width);
  return UNITY_END();
}
