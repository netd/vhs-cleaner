// ---------------------------------------------------------------------------
//  Tape transport control
//
//  The "puller" is the reel winding tape in, the "feeder" the reel paying out.
//  Forward: puller = take-up, feeder = supply.  Rewind: the other way round.
//
//  * The puller runs at the speed that gives the wanted tape speed, using an
//    estimate of its pack radius.
//  * The feeder's speed is the puller's speed times the radius ratio k
//    (feed-forward), corrected by a PI loop on the tension-arm deflection.
//  * k is learned continuously from the two motors' actual speeds; together
//    with "tape area is constant" (r_s^2 + r_t^2 = C) it gives both radii.
// ---------------------------------------------------------------------------
#include "transport.h"
#include "config.h"
#include "settings.h"
#include "motion.h"
#include "sensors.h"
#include "wind.h"

TransportInfo TR;

static uint32_t tStart = 0, tLast = 0, tStopped = 0, tTensionOk = 0, tLightOk = 0;
static float integ = 0;
static bool  endArmed = false;     // feeding-side sensor has seen dark tape this run
static bool  rewindNext = false;
static float pullHzCmd = 0, feedHzCmd = 0;

const char *stateName(TState s) {
    switch (s) {
        case TState::IDLE: return "idle";
        case TState::TENSIONING: return "tensioning";
        case TState::RUNNING: return "running";
        case TState::STOPPING: return "stopping";
        case TState::FAULT: return "FAULT";
    }
    return "?";
}

static int puller() { return TR.dir == TDir::FORWARD ? M_TAKEUP : M_SUPPLY; }
static int feeder() { return TR.dir == TDir::FORWARD ? M_SUPPLY : M_TAKEUP; }
static float sgn()  { return TR.dir == TDir::FORWARD ? 1.0f : -1.0f; }
static bool feedingSideClear() { return TR.dir == TDir::FORWARD ? endLeft() : endRight(); }

// Room light pulls a sensor's lamp-off reading towards 0. Too low, and the lamp can't add
// enough on top to reach end_mV, so clear leader would look like dark tape.
static bool feedingSideSwamped() {
    float amb = TR.dir == TDir::FORWARD ? SNS.ambient_l_mV : SNS.ambient_r_mV;
    return amb < max(LIGHT_MIN_MV, S.end_mV + 400);
}
static const char *swampedText() {
    return TR.dir == TDir::FORWARD ? "too much light on the left end sensor: shade it"
                                   : "too much light on the right end sensor: shade it";
}

static float packC() { return S.hub_r_mm * S.hub_r_mm + S.full_r_mm * S.full_r_mm; }

static float targetCounts() {
    if (S.counts_per_N > 0) return S.tension_N * S.counts_per_N;
    return S.deflect_deg * COUNTS_PER_DEG;
}

static float hzForSpeed(float v_mps, float r_mm) {
    return v_mps * 1000.0f / (TWO_PI * r_mm) * STEPS_PER_REV;
}

bool transportBusy() {
    return TR.state == TState::TENSIONING || TR.state == TState::RUNNING || TR.state == TState::STOPPING;
}

// The pulling reel needs more torque as it fills, as in wind.cpp: same pull on the tape, bigger reel.
static int      pullMA = 0;
static uint32_t tCurrent = 0;
static void updatePullCurrent(uint32_t now) {
    if (now - tCurrent < 1000) return;
    tCurrent = now;
    int mA = max(S.current_mA, (int)min((float)WIND_CURRENT_MAX, WIND_CURRENT_MA * TR.r_pull_mm / S.hub_r_mm));
    if (abs(mA - pullMA) < 25) return;
    pullMA = mA;
    motionCurrent(puller(), mA);
}

void transportStart(TDir dir) {
    if (transportBusy()) return;
    rewindNext = false;
    if (!motionDriversOk()) { TR.state = TState::FAULT; TR.message = "a motor driver isn't answering: is the 24 V on?"; return; }
    TR.dir = dir;
    if (!feedingSideClear() && feedingSideSwamped()) { TR.state = TState::FAULT; TR.message = swampedText(); return; }
    if (!armCalibrated()) { TR.state = TState::FAULT; TR.message = "arm not calibrated: run 'cal slack' and 'cal push'"; return; }
    if (!SNS.arm_ok)      { TR.state = TState::FAULT; TR.message = "tension sensor not reading"; return; }
    if (feedingSideClear()) {
        TR.state = TState::IDLE;
        TR.message = (dir == TDir::FORWARD) ? "already at end of tape" : "already at start of tape";
        return;
    }
    TR.target_counts = targetCounts();
    TR.k = 1.0f;
    TR.r_pull_mm = sqrtf(packC() / 2);
    TR.v_mps = START_SPEED_MPS;
    TR.tape_m = 0;
    integ = 0;
    endArmed = true;                 // feeding side is dark, so a clear reading means the end
    motionApplyCurrent();
    pullMA = S.current_mA;
    tCurrent = millis();
    motionEnable(true);
    tStart = tLast = millis();
    TR.state = TState::TENSIONING;
    TR.message = "taking up slack";
}

void transportStop(const char *why) {
    rewindNext = false;              // so STOP also cancels an automatic rewind about to start
    if (!transportBusy()) return;
    TR.state = TState::STOPPING;
    TR.message = why;
}

void transportFault(const char *why) {
    rewindNext = false;
    motionHalt();
    TR.state = TState::FAULT;
    TR.message = why;
    tStopped = millis();
}

void transportUpdate() {
    uint32_t now = millis();

    // Release the drivers a while after stopping so the reels turn freely.
    if (!transportBusy()) {
        if (windActive()) return;          // "wind" is using the motors
        if (motionEnabled() && motionStopped() && now - tStopped > IDLE_RELEASE_MS) motionEnable(false);
        if (rewindNext && TR.state == TState::IDLE && motionStopped()) { rewindNext = false; transportStart(TDir::REWIND); }
        return;
    }
    if (now - tLast < CONTROL_PERIOD_MS) return;
    float dt = (now - tLast) / 1000.0f;
    tLast = now;

    if (!SNS.arm_ok) { transportFault("tension sensor lost"); return; }
    float defl = armDeflection();
    float err = defl - TR.target_counts;              // + = too tight

    // ---- safety limits ----
    if (TR.state != TState::TENSIONING && defl > S.tight_limit_deg * COUNTS_PER_DEG) {
        transportFault("tension too high (snag or end of tape)"); return;
    }
    // With no tape the arm rests near where "cal slack" set zero. The spring can go slack before
    // the end stop, so it settles up to about 3 deg either side (measured). The limit must stay
    // above that or a broken tape goes unnoticed.
    float slackAt = fmaxf(TR.target_counts - S.slack_limit_deg * COUNTS_PER_DEG,
                          SLACK_FRACTION * TR.target_counts);
    // Not judged while starting: until the reel sizes are learned (~1 s) the feeder can give out
    // too much tape, which lets the arm drop for a moment on a perfectly good tape.
    bool starting = now - tStart < START_SETTLE_MS;
    if (TR.state != TState::RUNNING || starting || defl >= slackAt) tTensionOk = now;
    else if (now - tTensionOk > SLACK_TIME_MS) {
        transportFault("tape went slack (broken or slipped off a roller?)"); return;
    }

    // ---- end of tape ----
    static uint32_t tNotClear = 0;
    if (TR.state != TState::RUNNING || !feedingSideClear()) tNotClear = now;
    if (TR.state == TState::RUNNING && endArmed && now - tNotClear >= CLEAR_TIME_MS) {
        transportStop(TR.dir == TDir::FORWARD ? "end of tape" : "rewound");
        if (TR.dir == TDir::FORWARD && S.auto_rewind) rewindNext = true;
    }

    // ---- end sensor swamped by light: it can't see the end, so stop gently ----
    if (TR.state != TState::RUNNING || !feedingSideSwamped()) tLightOk = now;
    else if (now - tLightOk > LIGHT_TIME_MS) transportStop(swampedText());

    // ---- take up slack: pull slowly, hold the feeder ----
    if (TR.state == TState::TENSIONING) {
        motionSet(puller(), sgn() * hzForSpeed(START_SPEED_MPS, TR.r_pull_mm));
        motionSet(feeder(), 0);
        if (defl >= 0.8f * TR.target_counts) {
            TR.state = TState::RUNNING;
            TR.message = "running";
            tStart = now;
        } else if (now - tStart > TENSION_TIMEOUT_MS) {
            transportFault("could not take up slack (is the tape threaded?)");
        }
        return;
    }

    // ---- speed profile ----
    float want = (TR.state == TState::STOPPING) ? 0.0f
               : (now - tStart < START_SETTLE_MS ? START_SPEED_MPS : S.speed_mps);
    if (TR.k > LATE_K) want = fminf(want, LATE_SPEED_MPS);
    float rate = (TR.state == TState::STOPPING) ? STOP_MPS_PER_S : RAMP_MPS_PER_S;
    float dv = want - TR.v_mps;
    float maxdv = rate * dt;
    TR.v_mps += constrain(dv, -maxdv, maxdv);

    // ---- learn radius ratio from actual motor speeds ----
    float pa = fabsf(motionActual(puller()));
    float fa = fabsf(motionActual(feeder()));
    float kmin = S.hub_r_mm / S.full_r_mm, kmax = 1.0f / kmin;
    if (pa > 200 && fa > 50) {
        float kmeas = constrain(fa / pa, kmin, kmax);
        TR.k += (kmeas - TR.k) * constrain(dt / 1.0f, 0.0f, 1.0f);   // ~1 s filter
    }
    // r_pull / r_feed = k and r_pull^2 + r_feed^2 = C
    TR.r_pull_mm = constrain(sqrtf(packC() * TR.k * TR.k / (1 + TR.k * TR.k)), S.hub_r_mm, S.full_r_mm);
    TR.tape_m += TR.v_mps * dt;

    if (TR.state == TState::RUNNING) updatePullCurrent(now);

    // ---- commands ----
    pullHzCmd = hzForSpeed(TR.v_mps, TR.r_pull_mm);
    integ = constrain(integ + err * dt, -4000.0f, 4000.0f);
    feedHzCmd = pullHzCmd * TR.k + S.kp * err + S.ki * integ;
    if (TR.state == TState::STOPPING && TR.v_mps <= 0.0f) feedHzCmd = S.kp * err;   // just hold tension

    motionSet(puller(), sgn() * pullHzCmd);
    motionSet(feeder(), sgn() * feedHzCmd);

    static uint32_t tZero = 0;
    if (TR.v_mps > 0.0f) tZero = now;
    bool settled = fabsf(err) < 0.3f * TR.target_counts + 20;
    if (TR.state == TState::STOPPING && TR.v_mps <= 0.0f && (settled || now - tZero > 1000)) {
        motionSet(puller(), 0);
        motionSet(feeder(), 0);
        TR.state = TState::IDLE;
        tStopped = now;
    }
}
