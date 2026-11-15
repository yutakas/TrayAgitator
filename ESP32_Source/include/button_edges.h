#pragma once
// Physical press / release edges, independent of how a button is wired.
//
// ezButton (default INTERNAL_PULLUP mode) reports isPressed() on a HIGH->LOW
// transition and isReleased() on LOW->HIGH. That is a physical press/release only
// for a button wired to GND (active LOW). For a button wired to 3V3 with a
// pull-down (active HIGH) the two edges are swapped.
//
// Both read the edge flags computed by the button's last loop() call, so they can
// be called any number of times per pass. Templated so host tests can use a fake.

template <typename Button>
inline bool btnPressEdge(Button& b, bool activeHigh) {
  return activeHigh ? b.isReleased() : b.isPressed();
}

template <typename Button>
inline bool btnReleaseEdge(Button& b, bool activeHigh) {
  return activeHigh ? b.isPressed() : b.isReleased();
}
