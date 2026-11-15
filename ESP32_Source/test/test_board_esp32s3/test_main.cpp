// Regression guard: the ESP32-S3 build must keep its original pins and logic.
// Run: pio test -e native
#include <unity.h>
#define HIGH 1
#define LOW 0
#define CONFIG_IDF_TARGET_ESP32S3 1
#include "board_config.h"

void test_s3_pins_unchanged(void) {
  TEST_ASSERT_EQUAL(3, PIN_BTN_UP);
  TEST_ASSERT_EQUAL(4, PIN_BTN_DOWN);
  TEST_ASSERT_EQUAL(5, PIN_BTN_MODE);
  TEST_ASSERT_EQUAL(6, PIN_BTN_START);
  TEST_ASSERT_EQUAL(7, PIN_BEEP);
  TEST_ASSERT_EQUAL(8, PIN_I2C_SDA);
  TEST_ASSERT_EQUAL(9, PIN_I2C_SCL);
  TEST_ASSERT_EQUAL(10, PIN_STEPPER_STEP);
  TEST_ASSERT_EQUAL(11, PIN_STEPPER_DIR);
  TEST_ASSERT_EQUAL(12, PIN_STEPPER_EN);
}

void test_s3_logic_unchanged(void) {
  TEST_ASSERT_EQUAL(1, BTN_UP_ACTIVE_HIGH);
  TEST_ASSERT_EQUAL(1, BTN_DOWN_ACTIVE_HIGH);
  TEST_ASSERT_EQUAL(1, BTN_MODE_ACTIVE_HIGH);
  TEST_ASSERT_EQUAL(0, BTN_START_ACTIVE_HIGH);
  TEST_ASSERT_EQUAL(HIGH, STEPPER_EN_ON);
  TEST_ASSERT_EQUAL(LOW, STEPPER_EN_OFF);
  TEST_ASSERT_EQUAL(1, HAS_CHIP_TEMP_SENSOR);
}

void setUp(void) {}
void tearDown(void) {}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_s3_pins_unchanged);
  RUN_TEST(test_s3_logic_unchanged);
  return UNITY_END();
}
