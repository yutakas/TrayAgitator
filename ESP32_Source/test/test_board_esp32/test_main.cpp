// Host-side checks of the classic ESP32 pin map in include/board_config.h.
// Run: pio test -e native
#include <unity.h>
#define HIGH 1
#define LOW 0
#define CONFIG_IDF_TARGET_ESP32 1
#include "board_config.h"

static const int kPins[] = {PIN_BTN_UP, PIN_BTN_DOWN, PIN_BTN_MODE, PIN_BTN_START, PIN_BEEP,
                            PIN_I2C_SDA, PIN_I2C_SCL, PIN_STEPPER_STEP, PIN_STEPPER_DIR, PIN_STEPPER_EN};
static const int kOutputs[] = {PIN_BEEP, PIN_I2C_SDA, PIN_I2C_SCL, PIN_STEPPER_STEP, PIN_STEPPER_DIR, PIN_STEPPER_EN};
static const int kButtons[] = {PIN_BTN_UP, PIN_BTN_DOWN, PIN_BTN_MODE, PIN_BTN_START};

static bool isEsp32Gpio(int p) { return (p >= 0 && p <= 19) || (p >= 21 && p <= 23) || (p >= 25 && p <= 27) || (p >= 32 && p <= 39); }

void test_pins_exist_and_are_unique(void) {
  for (int i = 0; i < 10; i++) {
    TEST_ASSERT_TRUE_MESSAGE(isEsp32Gpio(kPins[i]), "not a GPIO on ESP32");
    for (int j = i + 1; j < 10; j++) TEST_ASSERT_NOT_EQUAL(kPins[i], kPins[j]);
  }
}

void test_avoids_flash_strapping_and_uart0(void) {
  for (int p : kPins) {
    TEST_ASSERT_FALSE_MESSAGE(p >= 6 && p <= 11, "GPIO 6-11 are wired to the SPI flash");
    TEST_ASSERT_FALSE_MESSAGE(p == 0 || p == 2 || p == 5 || p == 12 || p == 15, "strapping pin");
    TEST_ASSERT_FALSE_MESSAGE(p == 1 || p == 3, "UART0 (USB serial)");
  }
}

void test_input_only_pins_not_used(void) {
  for (int p : kOutputs) TEST_ASSERT_FALSE_MESSAGE(p >= 34, "GPIO 34-39 cannot drive outputs");
  for (int p : kButtons) TEST_ASSERT_FALSE_MESSAGE(p >= 34, "GPIO 34-39 have no internal pull-up");
}

void test_polarity_matches_schematic(void) {
  // TrayAgitator-ESP32.kicad_sch: every button switches to GND; A4988 ~ENABLE is active LOW.
  TEST_ASSERT_EQUAL(0, BTN_UP_ACTIVE_HIGH);
  TEST_ASSERT_EQUAL(0, BTN_DOWN_ACTIVE_HIGH);
  TEST_ASSERT_EQUAL(0, BTN_MODE_ACTIVE_HIGH);
  TEST_ASSERT_EQUAL(0, BTN_START_ACTIVE_HIGH);
  TEST_ASSERT_EQUAL(LOW, STEPPER_EN_ON);
  TEST_ASSERT_EQUAL(HIGH, STEPPER_EN_OFF);
  TEST_ASSERT_EQUAL(0, HAS_CHIP_TEMP_SENSOR);
}

void setUp(void) {}
void tearDown(void) {}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_pins_exist_and_are_unique);
  RUN_TEST(test_avoids_flash_strapping_and_uart0);
  RUN_TEST(test_input_only_pins_not_used);
  RUN_TEST(test_polarity_matches_schematic);
  return UNITY_END();
}
