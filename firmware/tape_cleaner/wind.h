#pragma once
#include <Arduino.h>

// Winds a tape that is NOT threaded (it stays inside the cassette): one reel
// pulls gently, the other turns freely. No tension control. Stops at the clear
// leader, or when an end sensor can't be trusted.
// maxTurns: stop after this many (0 = go to the end). startTurns: turns already on the pulling reel, if it isn't empty.
void windStart(int pullMotor, float rpm, float startTurns = 0, float maxTurns = 0);
void windStop(const char *why);     // slows down, then stops
void windAbort();                   // stops at once
bool windActive();
float windTurns();
float windRpm();
int  windMotor();                    // reel being wound onto, -1 = none
void windUpdate();
