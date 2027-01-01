#pragma once
#include <Arduino.h>

// Motor index
enum { M_SUPPLY = 0, M_TAKEUP = 1 };

// All speeds here are in steps/s, signed in the "tape forward" sense:
//   supply  > 0  pays tape out
//   take-up > 0  winds tape in
// so in a forward (cleaning) pass both are positive, in rewind both negative.

void  motionBegin();
bool  motionCheckDrivers(Stream &out);   // talks to both TMC2209s over UART
void  motionApplyCurrent();              // re-send current setting
void  motionCurrent(int m, int mA);      // one motor, until motionApplyCurrent()
// Driver health, read a little at a time while the machine is on.
struct DriverHealth {
    bool answering = false;
    bool hot = false;        // over 120 C: warning
    bool failed = false;     // over-temperature shutdown or a short circuit
    bool lost = false;       // lost power or stopped answering while turning
    int  load = 0;           // StallGuard: lower = working harder. Only means something while turning.
};
extern DriverHealth DRV[2];
void  motionPoll();                      // main loop
bool  motionDriversOk();                 // asks both drivers now
bool  motionJogStop();                   // tape_cleaner.ino; true = there was a jog to stop
int   motionLoad(int m);                 // StallGuard reading: lower = working harder (logged only)
void  motionFree(int m, bool free);      // true = driver outputs off, so the reel turns freely
void motionStrong(int m, bool on);      // louder driver mode with more usable torque
void  motionEnable(bool on);
bool  motionEnabled();
void  motionSet(int m, float tapeHz);    // command a speed (0 = stop)
float motionActual(int m);               // actual speed, same sign convention
void  motionHalt();                      // stop both as fast as allowed
bool  motionStopped();
