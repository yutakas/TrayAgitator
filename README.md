# TrayAgitator

A timer-controlled **tray agitator** driven by an ESP32 (classic ESP32 or ESP32-S3)
and a stepper motor.
It runs the motor in an intermittent **2 s on / 8 s off** cycle for a set
duration, with adjustable agitation strength, a countdown timer, an OLED UI, and
buzzer feedback — handy for tasks like film/print development, PCB etching, or
staining where a tray needs gentle, periodic agitation.

## Features

- **Countdown timer** settable in 10-second, minute, and hour steps (up to 5 h).
- **Adjustable strength** (0–4) — controls the stepper's step rate.
- **Intermittent agitation**: the motor rotates ~2 s, then rests ~8 s, repeating
  for the whole run.
- **OLED UI** (SSD1306 128×64) showing mode, time, strength, and chip temperature
  (S3 only).
- **DONE screen**: when the timer finishes it shows `DONE!` and counts up the
  time elapsed since it finished; press START to reset.
- **Cancel gesture**: hold MODE + START together to stop a running timer.
- **Persistent settings**: timer and strength are saved to NVS and restored on boot.
- **Boot diagnostics**: shows the last reset reason (and whether a run was active)
  on the OLED and serial, to help track down power/reboot issues. WiFi is disabled
  to reduce power spikes.

## Hardware

Two controller boards are supported; the rest of the hardware is the same.

- **MCU**, one of:
  - **ELEGOO ESP32 dev board** (ESP-WROOM-32, 30-pin, CP2102 USB-serial), powered
    from USB; its 3V3 pin feeds the OLED and driver logic. PlatformIO env `esp32dev`.
  - **Waveshare ESP32-S3 Zero** (the original build), powered from USB-C, 5 V; 3V3
    taken from its 3V3 pad. PlatformIO env `esp32-s3-devkitc-1`.
- **Stepper driver:** **A4988** (motor supply `VMOT` = 8–35 V, e.g. 12 V, with a
  100 µF cap across VMOT–GND).
- **Motor:** bipolar 4-wire NEMA-style stepper.
- **Display:** SSD1306 OLED, 128×64, I²C @ `0x3C`.
- **Buzzer:** passive buzzer.
- **Input:** 4 push buttons (50 ms debounce).

### Pin map

Defined per board in
[ESP32_Source/include/board_config.h](ESP32_Source/include/board_config.h).

| Function        | ESP32 (`esp32dev`) | ESP32-S3 (`esp32-s3-devkitc-1`) | Connects to          |
|-----------------|--------------------|---------------------------------|----------------------|
| UP button       | 32                 | 3                               | push button          |
| DOWN button     | 33                 | 4                               | push button          |
| MODE button     | 25                 | 5                               | push button          |
| START button    | 26                 | 6                               | push button          |
| Buzzer          | 27                 | 7                               | passive buzzer + GND |
| I²C SDA         | 21                 | 8                               | OLED SDA             |
| I²C SCL         | 22                 | 9                               | OLED SCL             |
| Stepper STEP    | 18                 | 10                              | A4988 STEP           |
| Stepper DIR     | 19                 | 11                              | A4988 DIR            |
| Stepper ENABLE  | 23                 | 12                              | A4988 EN (see notes) |

**Wiring notes (both boards)**

- All grounds must be common: ESP32 GND, A4988 logic GND, motor-supply (−), OLED,
  buzzer, and button returns.

**ESP32 board** — full KiCad project and PDF in
[Documents/TrayAgitator-ESP32/](Documents/TrayAgitator-ESP32/):

- All four buttons switch to GND (internal pull-ups, no resistors).
- A4988 `EN` is active-LOW: the firmware drives it LOW to run, and a 10 kΩ pull-up
  to 3V3 keeps the driver off while the ESP32 boots or is being flashed.
- A4988 `RESET` and `SLEEP` tied to 3V3; `MS1/MS2/MS3` open (full step).
- Check the 30-pin header order against your board's silkscreen before wiring.

**ESP32-S3 board** — diagrams, KiCad source and build doc in
[Documents/TrayAgitator-ESP32-S3/](Documents/TrayAgitator-ESP32-S3/)
([wiring](Documents/TrayAgitator-ESP32-S3/TrayAgitator-wiring.svg),
[schematic](Documents/TrayAgitator-ESP32-S3/TrayAgitator-schematic.svg),
`TrayAgitator.kicad_sch`, `TrayAgitator Build Doc.docx`):

- The firmware drives EN **HIGH to run** / LOW to idle on this board, but the
  A4988 `EN` pin is active-LOW — verify your physical EN wiring/logic matches.
- Tie A4988 `RESET` to `SLEEP`; set `MS1/MS2/MS3` for the desired microstep mode.
- The firmware treats UP/DOWN/MODE as idling LOW and START as idling HIGH —
  confirm the switches' wiring matches.

## Controls

- **MODE** cycles the setting screen: `Set 10 sec` → `Set Min` → `Set Hours` →
  `Strength`.
- **UP / DOWN** adjust the current setting (only while the timer is stopped):
  time by 10 s / 1 min / 1 h, or strength 0–4.
- **START**:
  - stopped → start the run (if a time is set)
  - running → pause
  - paused → resume
  - done → acknowledge and return to the setting screen
- **MODE + START (held together)** → cancel a running/paused timer.

## Build & flash

The firmware lives in [ESP32_Source/](ESP32_Source/) and builds with
[PlatformIO](https://platformio.org/).

```bash
cd ESP32_Source
pio run                          # build both boards
pio run -e esp32dev -t upload    # flash the ESP32 board (-e esp32-s3-devkitc-1 for the S3)
pio device monitor -e esp32dev   # serial monitor @ 115200
pio test -e native               # host-side unit tests, no board needed
```

- **Environments:** `esp32dev` (classic ESP32) and `esp32-s3-devkitc-1` (S3),
  both Arduino framework; `native` runs the unit tests in
  [ESP32_Source/test/](ESP32_Source/test/) on your computer.
- **Key dependencies** (auto-installed by PlatformIO): Adafruit SSD1306,
  ezButton, AccelStepper. See [ESP32_Source/platformio.ini](ESP32_Source/platformio.ini).
- On the ESP32 board the serial monitor doesn't reset the board when it opens;
  press the board's EN button to see the boot log.

> On macOS, prefer serial upload (`-t upload`) over JTAG programming on the S3 —
> its built-in USB-JTAG can be unreliable for flashing.

## Project structure

```
TrayAgitator/
├── ESP32_Source/                  # PlatformIO firmware project
│   ├── src/main.cpp               # firmware logic
│   ├── include/board_config.h     # per-board pin map and wiring polarity
│   ├── include/button_edges.h     # press/release detection for either wiring
│   ├── test/                      # host-side unit tests (pio test -e native)
│   └── platformio.ini             # board / build config
├── Documents/
│   ├── TrayAgitator-ESP32/        # KiCad project + PDF for the ESP32 board
│   └── TrayAgitator-ESP32-S3/     # KiCad, wiring/schematic SVGs, build doc (S3)
└── README.md
```

## Notes

- The current build **pauses at boot** on the reset-reason screen until a button
  is pressed — this is a debugging aid and can be removed for normal use.
- Some warmth on the chip-temperature readout is normal (it reads the silicon die
  temperature, above ambient). The classic ESP32 shows `n/a`: its undocumented
  sensor reads a constant 53.3 °C with WiFi off.
