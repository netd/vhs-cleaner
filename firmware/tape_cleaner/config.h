#pragma once
// ---------------------------------------------------------------------------
//  Fixed hardware configuration.  Pins match electronics/WIRING.md.
//  Tunable values (speed, tension, current, calibration) live in settings.h
//  and are changed from the serial console, then saved to flash.
// ---------------------------------------------------------------------------
#include <Arduino.h>

// ---- pins ----
// Chosen so the stripboard's strips join most of them straight to the drivers.
constexpr int PIN_ENC_CLK = 37;
constexpr int PIN_ENC_DT  = 36;
constexpr int PIN_ENC_SW  = 35;
constexpr int PIN_DRV_EN  = 18;   // both drivers, active LOW. GPIO14 is wired to this too: leave it an input
constexpr int PIN_STEP_S  = 5;    // supply reel
constexpr int PIN_DIR_S   = 4;
constexpr int PIN_STEP_T  = 13;   // take-up reel
constexpr int PIN_DIR_T   = 17;
constexpr int PIN_UART_TX = 8;    // via 1k to the driver bus
constexpr int PIN_UART_RX = 7;
constexpr int PIN_PH_L    = 1;    // supply-side end sensor (ADC1)
constexpr int PIN_PH_R    = 2;    // take-up-side end sensor (ADC1)
constexpr int PIN_IR_LED  = 42;
constexpr int PIN_SDA     = 41;
constexpr int PIN_SCL     = 40;

// ---- drivers / motors ----
constexpr float   R_SENSE      = 0.11f;   // typical TMC2209 StepStick sense resistor
constexpr uint8_t ADDR_SUPPLY  = 2;       // MS1 = GND, MS2 = 3V3
constexpr uint8_t ADDR_TAKEUP  = 0;       // MS1 = MS2 = GND
constexpr int     MICROSTEPS   = 16;
constexpr float   STEPS_PER_REV = 200.0f * MICROSTEPS;
// The control loop does its own ramping; the step generator only needs to be
// able to follow it (4 m/s^2 at a 13 mm hub is ~160k steps/s^2).
constexpr uint32_t MOTOR_ACCEL = 200000;  // steps/s^2
constexpr float   MAX_STEP_HZ  = 45000;   // ~840 rpm

// ---- sensors ----
constexpr uint8_t AS5600_ADDR  = 0x36;
constexpr float   COUNTS_PER_DEG = 4096.0f / 360.0f;
// Tape force on the tension roller per newton of tape tension, from the
// tape-path geometry in params.scad (wrap angle ~109 deg -> 2*sin(54.5)).
constexpr float   WRAP_FACTOR  = 1.16f;

// ---- user interface ----
constexpr int   ENC_COUNTS_PER_DETENT = 2;   // KY-040 in half-quad mode
constexpr float SPEED_STEP_MPS = 0.05f;
constexpr float SPEED_MIN_MPS  = 0.10f;
constexpr float SPEED_MAX_MPS  = 0.50f;  // 1.0 was tried: the tape ran out before it could stop

// ---- control ----
constexpr uint32_t CONTROL_PERIOD_MS = 10;     // 100 Hz
constexpr float    START_SPEED_MPS   = 0.08f;  // speed while the radius estimate settles
constexpr uint32_t START_SETTLE_MS   = 2500;
constexpr float    RAMP_MPS_PER_S    = 0.25f;  // normal speed changes
constexpr float    STOP_MPS_PER_S    = 4.0f;   // end-of-tape stop: 0.5 m/s stops in ~3 cm
// Past the middle of a tape the end could be close, so go no faster than the automatic stop can
// handle: at 1 m/s the tape ran out before it had stopped. k = pulling / feeding reel radius.
constexpr float    LATE_K            = 1.2f;
constexpr float    LATE_SPEED_MPS    = 0.5f;
constexpr uint32_t TENSION_TIMEOUT_MS = 8000;  // give up taking up slack after this
constexpr float    SLACK_FRACTION    = 0.40f;  // slack = arm below this share of its target ...
constexpr uint32_t SLACK_TIME_MS     = 500;    // ... for this long
constexpr uint32_t CLEAR_TIME_MS     = 30;     // clear leader has to be seen for this long, so noise can't stop a run
constexpr int      LIGHT_MIN_MV      = 1000;   // lamp-off reading below this = too much room light
constexpr uint32_t LIGHT_TIME_MS     = 300;    // ... for this long, while running
// ---- phone page ----
// The machine's own Wi-Fi, used until it knows yours or when it can't find it.
constexpr char AP_NAME[]     = "Tape Cleaner";
// Everyone can read this default, so set your own: make a file called secrets.h in this folder with
//   #define MY_AP_PASSWORD "your password"      (8 characters or more; git ignores the file)
#if __has_include("secrets.h")
#include "secrets.h"
#endif
#ifndef MY_AP_PASSWORD
#define MY_AP_PASSWORD "change-this-password"
#endif
constexpr char AP_PASSWORD[] = MY_AP_PASSWORD;
constexpr char HOST_NAME[]   = "tapecleaner";     // http://tapecleaner.local
constexpr uint32_t CONFIRM_MS       = 60000;      // time to press the knob after choosing on the phone
constexpr uint32_t UPDATE_WINDOW_MS = 300000;
constexpr float    WIND_RPM       = 150;
// Carrying on when the reel winding in is already part full: it needs more current than an empty
// reel, or the motor stalls. Slower too, so a full reel is easy to turn.
constexpr float    WIND_MORE_RPM  = 60;
constexpr float    WIND_MORE_TURNS = 1000;
constexpr float    WIND_BIT_RPM   = 60;
constexpr float    WIND_BIT_TURNS = 20;           // enough to get past the clear leader

// "wind": moving an unthreaded tape inside its cassette
// The pulling reel needs more torque as it fills, so the current rises with its estimated
// radius. The estimate assumes it started empty; if not, it reads low and pulls more gently.
constexpr int      WIND_CURRENT_MA   = 450;    // with an empty reel: limits the pull on the tape
constexpr int      WIND_CURRENT_MAX  = 1200;   // with a full one. Matches the 1.68 A peak motors (1.19 A rms). 800 stalled
constexpr float    WIND_MAX_MPS      = 0.5f;   // tape speed limit, so it slows as the reel fills
constexpr float    TAPE_THICK_MM     = 0.019f;
constexpr float    WIND_MAX_RPM      = 300;
constexpr float    WIND_RAMP         = 60;     // rpm per second
constexpr float    WIND_END_RAMP     = 600;    // rpm per second, at the clear leader
constexpr uint32_t IDLE_RELEASE_MS   = 5000;   // drivers off after this long stopped
