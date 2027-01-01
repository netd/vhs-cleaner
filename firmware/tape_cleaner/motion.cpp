#include "motion.h"
#include "config.h"
#include "settings.h"
#include <FastAccelStepper.h>
#include <TMCStepper.h>

static FastAccelStepperEngine engine;
static FastAccelStepper *stp[2] = {nullptr, nullptr};
static TMC2209Stepper drv[2] = {
    TMC2209Stepper(&Serial1, R_SENSE, ADDR_SUPPLY),
    TMC2209Stepper(&Serial1, R_SENSE, ADDR_TAKEUP),
};
static bool enabled = false;

static void configureDriver(TMC2209Stepper &d) {
    d.begin();                    // UART control, microsteps from register
    d.pdn_disable(true);
    d.mstep_reg_select(true);
    d.I_scale_analog(false);      // ignore the trimmer, use rms_current()
    d.internal_Rsense(false);
    d.toff(4);
    d.blank_time(24);
    d.rms_current(S.current_mA, 0.5f);   // hold current 50 % when stopped
    d.microsteps(MICROSTEPS);
    d.en_spreadCycle(false);      // StealthChop: quiet
    d.pwm_autoscale(true);
    d.pwm_autograd(true);
    d.TPOWERDOWN(20);
    d.GSTAT(0x07);                // clear the "has restarted" flag, so motionPoll() can spot a power dip
}

void motionBegin() {
    pinMode(PIN_DRV_EN, OUTPUT);
    digitalWrite(PIN_DRV_EN, HIGH);          // disabled
    Serial1.begin(115200, SERIAL_8N1, PIN_UART_RX, PIN_UART_TX);
    delay(10);
    for (auto &d : drv) configureDriver(d);

    engine.init();
    const int stepPins[2] = {PIN_STEP_S, PIN_STEP_T};
    const int dirPins[2]  = {PIN_DIR_S, PIN_DIR_T};
    for (int i = 0; i < 2; i++) {
        stp[i] = engine.stepperConnectToPin(stepPins[i]);
        if (stp[i]) {
            stp[i]->setDirectionPin(dirPins[i]);
            stp[i]->setAcceleration(MOTOR_ACCEL);
        }
    }
}

bool motionCheckDrivers(Stream &out) {
    bool ok = true;
    const char *name[2] = {"supply ", "take-up"};
    const int addr[2] = {ADDR_SUPPLY, ADDR_TAKEUP};
    for (int i = 0; i < 2; i++) {
        uint8_t r = drv[i].test_connection();   // 0 = ok, 1/2 = no reply / bad reply
        uint8_t v = drv[i].version();           // TMC2209 reports 0x21
        out.printf("driver %s (addr %d): %s, version 0x%02X\n", name[i], addr[i],
                   r == 0 ? "ok" : (r == 1 ? "no reply" : "bad reply"), v);
        if (r != 0 || v != 0x21) ok = false;
    }
    if (!stp[0] || !stp[1]) { out.println("step generator: FAILED to attach pins"); ok = false; }
    if (ok) for (auto &d : drv) configureDriver(d);   // re-send in case they were powered late
    return ok;
}

void motionApplyCurrent() {
    for (auto &d : drv) d.rms_current(S.current_mA, 0.5f);
}

void motionCurrent(int m, int mA) { drv[m].rms_current(mA, 0.5f); }

DriverHealth DRV[2];

bool motionDriversOk() {
    bool ok = true;
    for (int i = 0; i < 2; i++) {
        bool a = drv[i].version() == 0x21;
        if (a && (!DRV[i].answering || (drv[i].GSTAT() & 0x01))) configureDriver(drv[i]);   // it has lost power since: set it up again
        DRV[i].answering = a;
        ok &= a;
    }
    return ok;
}

// One driver every 500 ms: takes about 12 ms.
void motionPoll() {
    static uint32_t last = 0;
    static int i = 0;
    static uint8_t missed[2] = {0, 0};
    bool turning = !motionStopped();
    if (!turning) DRV[0].lost = DRV[1].lost = false;
    if (millis() - last < 500) return;
    last = millis();
    i ^= 1;
    TMC2209Stepper &d = drv[i];
    DriverHealth &h = DRV[i];
    uint32_t st = d.DRV_STATUS();
    // The library also calls a good reply an error if its checksum happens to be 0, which is
    // exactly what a healthy driver at about 450 mA sends. So ask something else before believing it.
    if (d.CRCerror && d.version() == 0x21) st = 0x40000000;      // answering, no warnings
    if (d.CRCerror || st == 0xFFFFFFFF || !(st & 0xC0000000 || st & 0x001F0000)) {
        if (missed[i] < 255) missed[i]++;
        if (missed[i] >= 3) { h.answering = false; h.hot = h.failed = false; h.load = 0; h.lost = turning; }
        return;
    }
    missed[i] = 0;
    uint8_t g = d.GSTAT();
    bool restarted = !d.CRCerror && (g & 0x01);      // its settings are gone
    if (restarted && turning) h.lost = true;
    if (restarted && !turning) configureDriver(d);
    h.answering = true;
    h.hot = st & 0x01;
    h.failed = st & 0x3E;                 // ot, s2ga, s2gb, s2vsa, s2vsb
    h.load = (stp[i] && stp[i]->isRunning()) ? d.SG_RESULT() : 0;
}

int motionLoad(int m) { return drv[m].SG_RESULT(); }

// SpreadCycle holds its torque better under a heavy load than the quiet StealthChop, but is
// louder, and SG_RESULT (load) means nothing in it. Only switch while the motor is still.
void motionStrong(int m, bool on) { drv[m].en_spreadCycle(on); }

void motionFree(int m, bool free) { drv[m].toff(free ? 0 : 4); }

void motionEnable(bool on) {
    enabled = on;
    digitalWrite(PIN_DRV_EN, on ? LOW : HIGH);
}
bool motionEnabled() { return enabled; }

static bool inverted(int m) { return m == M_SUPPLY ? S.inv_s : S.inv_t; }

void motionSet(int m, float tapeHz) {
    FastAccelStepper *s = stp[m];
    if (!s) return;
    float hz = inverted(m) ? -tapeHz : tapeHz;
    float a = fabsf(hz);
    if (a > MAX_STEP_HZ) a = MAX_STEP_HZ;
    if (a < 5.0f) {                       // effectively zero
        if (s->isRunning()) s->stopMove();
        return;
    }
    s->setSpeedInMilliHz((uint32_t)(a * 1000.0f));
    if (hz > 0) s->runForward(); else s->runBackward();
}

float motionActual(int m) {
    FastAccelStepper *s = stp[m];
    if (!s) return 0;
    float hz = s->getCurrentSpeedInMilliHz() / 1000.0f;
    return inverted(m) ? -hz : hz;
}

void motionHalt() {
    for (auto *s : stp) if (s) s->stopMove();
}

bool motionStopped() {
    for (auto *s : stp) if (s && s->isRunning()) return false;
    return true;
}
