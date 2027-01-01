#pragma once
#include <Arduino.h>

// Rotary encoder + push button, and the board's RGB status LED.
//   turn         change cleaning speed
//   press        stop, or confirm what was chosen on the phone page
void uiBegin();
void uiUpdate();
