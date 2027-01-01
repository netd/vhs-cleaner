#pragma once
#include <Arduino.h>

// Requests from the phone page. The web server runs on the other core and never touches the
// motors: it only leaves requests here, and the main loop carries them out.
//
// Anything that moves tape (or replaces the firmware) has to be confirmed by pressing the
// knob on the machine within CONFIRM_MS. Stop never needs confirming.
enum class Act : uint8_t { NONE, CLEAN, REWIND, WIND_BACK, WIND_MORE, WIND_ON_MORE, WIND_ON, WIND_BIT, UPDATE };

void remoteBegin();
void remoteUpdate();                     // main loop
bool remoteSend(const char *cmd);        // from the web server; false = not allowed or queue full
void remoteStop();                       // from the web server
void remoteKnobPress();                  // main loop: the knob was pressed

Act         remotePending();             // waiting for the knob, or NONE
const char *actName(Act a);
uint32_t    remotePendingLeft();         // ms left to confirm
bool        updateAllowed();             // a firmware upload has been confirmed and nothing is moving
void        updateRunning(bool on);      // blocks the knob and all commands while firmware is being written
bool        updateBusy();
void        restartSoon();
