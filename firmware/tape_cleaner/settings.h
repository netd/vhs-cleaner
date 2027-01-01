#pragma once
#include <Arduino.h>

// Everything here can be changed from the serial console ("set ...") and
// is kept in flash by "save".
struct Settings {
    uint32_t version      = 4;
    float speed_mps       = 0.5f;    // cleaning speed
    float tension_N       = 0.5f;    // target tape tension (needs "cal weight")
    float deflect_deg     = 15.0f;   // target arm deflection if no weight calibration
    int   current_mA      = 700;     // motor RMS current
    int   arm_slack       = -1;      // AS5600 raw count with no tape (-1 = not set)
    int   arm_sign        = 0;       // +1/-1: which way the count moves with tension
    float counts_per_N    = 0;       // arm counts per newton of tape tension (0 = not set)
    float hub_r_mm        = 13.0f;   // VERIFY empty reel hub radius
    // Speed is estimated from hub_r^2 + full_r^2. A full radius at the top of the
    // VHS range means any error makes the tape run slower than set, never faster.
    float full_r_mm       = 45.0f;   // largest full-pack radius on a VHS reel
    int   end_mV          = 220;     // end-sensor light difference that means "clear leader"
    bool  inv_s           = false;   // reverse supply motor
    bool  inv_t           = false;   // reverse take-up motor
    bool  auto_rewind     = false;   // rewind automatically after a cleaning pass
    float kp              = 6.0f;    // tension loop: feeder steps/s per count of error
    float ki              = 3.0f;    //               per count-second
    float slack_limit_deg = 25.0f;   // stop if arm swings this far towards slack while running
    float tight_limit_deg = 40.0f;   // stop if arm deflects this far (tape snagged / at end)
};

extern Settings S;
bool settingsLoad();   // false = nothing usable stored, settings unchanged
bool settingsSave();   // false = not stored
void settingsReset();
void settingsPrint(Stream &out);
