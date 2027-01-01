#include "wind.h"
#include "config.h"
#include "settings.h"
#include "motion.h"
#include "sensors.h"
#include "transport.h"
#include "note.h"

static int      pull = -1;          // motor winding tape in, -1 = not winding
static float    target = 0, rpmNow = 0, decel = 0;
static double   turns = 0;
static double   already = 0;         // turns on the pulling reel at the start
static int      currentNow = 0;
static float    maxTurns = 0;
static uint32_t tLast = 0, tLightOk = 0, tClear = 0, tPrint = 0;
static const char *reason = nullptr;   // set once stopping

bool  windActive() { return pull >= 0; }
float windTurns()  { return turns; }
float windRpm()    { return windActive() ? rpmNow : 0; }
int   windMotor()  { return pull; }

// The reel paying out is on the other side from the one pulling.
static bool  feedClear()   { return pull == M_SUPPLY ? endRight() : endLeft(); }
static bool  feedSwamped() {
    float amb = pull == M_SUPPLY ? SNS.ambient_r_mV : SNS.ambient_l_mV;
    return amb < max(LIGHT_MIN_MV, S.end_mV + 400);
}

static float reelRadius() {
    return min(S.full_r_mm, S.hub_r_mm + (float)(already + turns) * TAPE_THICK_MM);
}
static void updateCurrent() {
    int mA = min((float)WIND_CURRENT_MAX, WIND_CURRENT_MA * reelRadius() / S.hub_r_mm);
    if (abs(mA - currentNow) < 25) return;
    currentNow = mA;
    motionCurrent(pull, mA);
}

static void finish() {
    motionSet(pull, 0);
    motionEnable(false);
    motionFree(M_SUPPLY, false);
    motionFree(M_TAKEUP, false);
    motionStrong(pull, false);
    motionApplyCurrent();
    pull = -1;
    note("wind done: %s (%.1f turns)", reason ? reason : "stopped", turns);
}

void windStart(int m, float rpm, float startTurns, float stopAfter) {
    if (transportBusy() || windActive()) { note("busy"); return; }
    if (!motionDriversOk()) { note("a motor driver isn't answering: is the 24 V on?"); return; }
    pull = m;
    if (feedClear())   { pull = -1; note("already at that end of the tape"); return; }
    if (feedSwamped()) { pull = -1; note("too much light on the end sensor: shade it"); return; }
    target = constrain(rpm, 10.0f, WIND_MAX_RPM);
    rpmNow = 0; turns = 0; reason = nullptr;
    maxTurns = stopAfter;
    already = max(0.0f, startTurns); currentNow = 0;
    tLast = tLightOk = tPrint = millis(); tClear = 0;
    updateCurrent();
    motionStrong(m, true);
    motionFree(m == M_SUPPLY ? M_TAKEUP : M_SUPPLY, true);
    motionEnable(true);
    note("winding onto the %s reel at %.0f rpm", m == M_SUPPLY ? "supply" : "take-up", target);
}

void windStop(const char *why) {
    if (!windActive() || reason) return;
    reason = why;
    decel = WIND_RAMP;              // gentle, so the free reel doesn't overrun and spill tape
}

void windAbort() {
    if (!windActive()) return;
    reason = "aborted";
    finish();
}

void windUpdate() {
    if (!windActive()) return;
    uint32_t now = millis();
    if (now - tLast < CONTROL_PERIOD_MS) return;
    float dt = (now - tLast) / 1000.0f;
    tLast = now;

    if (!feedClear()) tClear = now;
    else if (!reason && now - tClear >= CLEAR_TIME_MS) { reason = "clear leader"; decel = WIND_END_RAMP; }
    if (maxTurns > 0 && turns >= maxTurns) windStop("wound on");
    if (!feedSwamped()) tLightOk = now;
    else if (now - tLightOk > LIGHT_TIME_MS) windStop("too much light on the end sensor");

    float limit = min(target, WIND_MAX_MPS * 60000.0f / (float)(TWO_PI * reelRadius()));
    if (reason) rpmNow = max(0.0f, rpmNow - decel * dt);
    else        rpmNow = min(limit, rpmNow + WIND_RAMP * dt);
    turns += rpmNow / 60.0f * dt;
    if (reason && rpmNow <= 0) { finish(); return; }

    float hz = rpmNow * STEPS_PER_REV / 60.0f;
    motionSet(pull, pull == M_SUPPLY ? -hz : hz);
    if (now - tPrint > 5000) {
        tPrint = now;
        updateCurrent();
        Serial.printf("winding: %.0f rpm, %.0f turns, end L %.0f R %.0f mV, %d mA, load %d\n",
                      rpmNow, turns, SNS.light_l_mV, SNS.light_r_mV, currentNow, motionLoad(pull));
    }
}
