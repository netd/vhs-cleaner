#pragma once
#include <Arduino.h>

enum class TState { IDLE, TENSIONING, RUNNING, STOPPING, FAULT };
enum class TDir { FORWARD = 1, REWIND = -1 };

struct TransportInfo {
    TState state = TState::IDLE;
    TDir   dir = TDir::FORWARD;
    float  v_mps = 0;          // commanded tape speed
    float  k = 1;              // reel radius ratio puller/feeder estimate
    float  r_pull_mm = 0;      // estimated radius of the winding reel
    float  target_counts = 0;  // arm deflection set-point
    float  tape_m = 0;         // tape moved this run (estimate)
    const char *message = "ready";
};

extern TransportInfo TR;

void transportStart(TDir dir);
void transportStop(const char *why = "stopped");    // controlled stop
void transportFault(const char *why);               // immediate stop
void transportUpdate();                             // call every loop()
bool transportBusy();
const char *stateName(TState s);
