#include "sensors.h"
#include "config.h"
#include "settings.h"
#include <Wire.h>

SensorState SNS;

// ---------------------------------------------------------------- AS5600
// STATUS (0x0B) and RAW ANGLE (0x0C/0x0D) are consecutive registers.
static bool readAS5600(uint16_t &raw, uint8_t &status) {
    Wire.beginTransmission(AS5600_ADDR);
    Wire.write(0x0B);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom((int)AS5600_ADDR, 3) != 3) return false;
    status = Wire.read();
    uint8_t hi = Wire.read(), lo = Wire.read();
    raw = ((hi & 0x0F) << 8) | lo;
    return true;
}

const char *magnetStatusText() {
    if (!SNS.arm_present) return "no sensor (check I2C wiring)";
    if (!(SNS.arm_status & 0x20)) return "no magnet";
    if (SNS.arm_status & 0x10) return "magnet too weak/far";
    if (SNS.arm_status & 0x08) return "magnet too strong/close";
    return "ok";
}

float armDeflection() {
    if (S.arm_slack < 0) return 0;
    int d = (int)SNS.arm_raw - S.arm_slack;
    if (d > 2048) d -= 4096;
    if (d < -2048) d += 4096;
    return (S.arm_sign < 0 ? -d : d);
}

bool armCalibrated() { return S.arm_slack >= 0 && S.arm_sign != 0; }

float tapeTension() {
    if (!armCalibrated() || S.counts_per_N <= 0) return NAN;
    return armDeflection() / S.counts_per_N;
}

// --------------------------------------------------------- end sensors
// The IR LED is switched on and off; the difference cancels room light.
static uint8_t  phPhase = 0;
static uint32_t phT0 = 0;
static float    offL = 0, offR = 0;
constexpr uint32_t PH_SETTLE_US = 1500;   // phototransistor + 47k pull-up settle time
// The motors put noise of a few hundred mV on these wires, equally up and down, so average it
// out: several readings each time, then slow smoothing (about 30 ms).
constexpr float    PH_SMOOTH = 0.1f;
constexpr int      PH_READS  = 4;

static void updatePhoto() {
    uint32_t now = micros();
    if (now - phT0 < PH_SETTLE_US) return;
    phT0 = now;
    float l = 0, r = 0;
    for (int i = 0; i < PH_READS; i++) {
        l += analogReadMilliVolts(PIN_PH_L);
        r += analogReadMilliVolts(PIN_PH_R);
    }
    l /= PH_READS;
    r /= PH_READS;
    if (phPhase == 0) {                // just read with LED off
        offL = l; offR = r;
        SNS.ambient_l_mV = l; SNS.ambient_r_mV = r;
        digitalWrite(PIN_IR_LED, HIGH);
        phPhase = 1;
    } else {                           // just read with LED on (light pulls the voltage down)
        SNS.light_l_mV += PH_SMOOTH * ((offL - l) - SNS.light_l_mV);
        SNS.light_r_mV += PH_SMOOTH * ((offR - r) - SNS.light_r_mV);
        digitalWrite(PIN_IR_LED, LOW);
        phPhase = 0;
    }
}

bool endLeft()  { return SNS.light_l_mV > S.end_mV; }
bool endRight() { return SNS.light_r_mV > S.end_mV; }

// ------------------------------------------------------------------ api
void sensorsBegin() {
    Wire.begin(PIN_SDA, PIN_SCL, 400000);
    pinMode(PIN_IR_LED, OUTPUT);
    digitalWrite(PIN_IR_LED, LOW);
    analogReadResolution(12);
    analogSetPinAttenuation(PIN_PH_L, ADC_11db);
    analogSetPinAttenuation(PIN_PH_R, ADC_11db);
}

void sensorsUpdate() {
    static uint32_t lastArm = 0;
    uint32_t now = millis();
    if (now - lastArm >= 2) {
        lastArm = now;
        uint16_t raw; uint8_t st;
        SNS.arm_present = readAS5600(raw, st);
        if (SNS.arm_present) {
            SNS.arm_raw = raw;
            SNS.arm_status = st;
            SNS.arm_ok = (st & 0x20) != 0;
        } else {
            SNS.arm_ok = false;
            SNS.arm_status = 0;
        }
    }
    updatePhoto();
}
