// Host-side tests for include/button_edges.h.  Run: pio test -e native
#include <unity.h>
#include "button_edges.h"

static const int LOW_ = 0, HIGH_ = 1;

// Mirrors ezButton's edge logic in its default INTERNAL_PULLUP mode
// (pressedState = LOW): isPressed() = HIGH->LOW, isReleased() = LOW->HIGH,
// both based on the last two debounced levels.
struct FakeEzButton {
  int previousSteadyState;
  int lastSteadyState;
  explicit FakeEzButton(int restLevel) : previousSteadyState(restLevel), lastSteadyState(restLevel) {}
  void loopWithLevel(int level) { previousSteadyState = lastSteadyState; lastSteadyState = level; }
  bool isPressed() { return previousSteadyState == HIGH_ && lastSteadyState == LOW_; }
  bool isReleased() { return previousSteadyState == LOW_ && lastSteadyState == HIGH_; }
};

// Pin level a button produces when physically pressed / at rest.
static int levelFor(bool activeHigh, bool pressed) { return (pressed == activeHigh) ? HIGH_ : LOW_; }

static void runPressReleaseCycle(bool activeHigh) {
  FakeEzButton b(levelFor(activeHigh, false));

  b.loopWithLevel(levelFor(activeHigh, false));            // idle
  TEST_ASSERT_FALSE(btnPressEdge(b, activeHigh));
  TEST_ASSERT_FALSE(btnReleaseEdge(b, activeHigh));

  b.loopWithLevel(levelFor(activeHigh, true));             // finger down
  TEST_ASSERT_TRUE(btnPressEdge(b, activeHigh));
  TEST_ASSERT_FALSE(btnReleaseEdge(b, activeHigh));
  TEST_ASSERT_TRUE(btnPressEdge(b, activeHigh));           // repeat call: same answer this pass

  b.loopWithLevel(levelFor(activeHigh, true));             // held
  TEST_ASSERT_FALSE(btnPressEdge(b, activeHigh));
  TEST_ASSERT_FALSE(btnReleaseEdge(b, activeHigh));

  b.loopWithLevel(levelFor(activeHigh, false));            // finger up
  TEST_ASSERT_FALSE(btnPressEdge(b, activeHigh));
  TEST_ASSERT_TRUE(btnReleaseEdge(b, activeHigh));
}

void test_active_low_button_to_gnd(void) { runPressReleaseCycle(false); }
void test_active_high_button_to_3v3(void) { runPressReleaseCycle(true); }

// The S3 build passes activeHigh=1 for UP/DOWN/MODE and 0 for START. The helpers
// must then return exactly what the old direct calls returned, so its behaviour
// is unchanged: press = isReleased() for active-high, isPressed() for active-low.
void test_matches_legacy_direct_calls(void) {
  const int levels[] = {LOW_, HIGH_};
  for (int prev : levels) {
    for (int now : levels) {
      FakeEzButton b(prev);
      b.loopWithLevel(now);
      TEST_ASSERT_EQUAL(b.isReleased(), btnPressEdge(b, true));
      TEST_ASSERT_EQUAL(b.isPressed(), btnReleaseEdge(b, true));
      TEST_ASSERT_EQUAL(b.isPressed(), btnPressEdge(b, false));
      TEST_ASSERT_EQUAL(b.isReleased(), btnReleaseEdge(b, false));
    }
  }
}

void setUp(void) {}
void tearDown(void) {}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_active_low_button_to_gnd);
  RUN_TEST(test_active_high_button_to_3v3);
  RUN_TEST(test_matches_legacy_direct_calls);
  return UNITY_END();
}
