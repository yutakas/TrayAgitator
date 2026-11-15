#pragma once
// Per-board pin map and wiring polarity, selected by the ESP-IDF target macro
// (CONFIG_IDF_TARGET_*). Requires HIGH/LOW (Arduino.h) to be defined first.
//
// BTN_*_ACTIVE_HIGH: 1 = button wired to 3V3 with a pull-down (pin rests LOW),
//                    0 = button wired to GND with the internal pull-up (rests HIGH).
// STEPPER_EN_ON/OFF: level written to the driver's enable pin to run / stop.

#if defined(CONFIG_IDF_TARGET_ESP32S3)
  // ESP32-S3 build: wiring and enable logic exactly as this firmware has always
  // assumed them (see Documents/TrayAgitator-ESP32-S3/). Left unchanged on purpose.
  #define PIN_BTN_UP       3
  #define PIN_BTN_DOWN     4
  #define PIN_BTN_MODE     5
  #define PIN_BTN_START    6
  #define PIN_BEEP         7
  #define PIN_I2C_SDA      8
  #define PIN_I2C_SCL      9
  #define PIN_STEPPER_STEP 10
  #define PIN_STEPPER_DIR  11
  #define PIN_STEPPER_EN   12
  #define BTN_UP_ACTIVE_HIGH    1
  #define BTN_DOWN_ACTIVE_HIGH  1
  #define BTN_MODE_ACTIVE_HIGH  1
  #define BTN_START_ACTIVE_HIGH 0
  #define STEPPER_EN_ON  HIGH
  #define STEPPER_EN_OFF LOW
  #define HAS_CHIP_TEMP_SENSOR 1
#elif defined(CONFIG_IDF_TARGET_ESP32)
  // Classic ESP32 / ESP-WROOM-32 (ELEGOO 30-pin dev board).
  // Schematic: Documents/TrayAgitator-ESP32/TrayAgitator-ESP32.kicad_sch
  // Avoids GPIO 6-11 (internal SPI flash), strapping pins 0/2/5/12/15 (boot mode),
  // 1/3 (UART0 = USB serial) and 34-39 (input only, no internal pull-ups).
  #define PIN_BTN_UP       32
  #define PIN_BTN_DOWN     33
  #define PIN_BTN_MODE     25
  #define PIN_BTN_START    26
  #define PIN_BEEP         27
  #define PIN_I2C_SDA      21
  #define PIN_I2C_SCL      22
  #define PIN_STEPPER_STEP 18
  #define PIN_STEPPER_DIR  19
  #define PIN_STEPPER_EN   23
  // All buttons switch to GND (internal pull-ups).
  #define BTN_UP_ACTIVE_HIGH    0
  #define BTN_DOWN_ACTIVE_HIGH  0
  #define BTN_MODE_ACTIVE_HIGH  0
  #define BTN_START_ACTIVE_HIGH 0
  // A4988 ~ENABLE is active LOW; a 10k pull-up (R1) keeps the driver off while
  // the ESP32 boots or is being flashed.
  #define STEPPER_EN_ON  LOW
  #define STEPPER_EN_OFF HIGH
  // The classic ESP32's undocumented die sensor reads a constant 53.3C with WiFi
  // off (which this firmware does), so don't display it.
  #define HAS_CHIP_TEMP_SENSOR 0
#else
  #error "No pin map for this chip. Add one to include/board_config.h."
#endif
