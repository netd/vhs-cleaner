// ===========================================================================
//  VHS mould cleaner — controller firmware (ESP32-S3-DevKitC-1)
//
//  Libraries (Arduino Library Manager):
//    FastAccelStepper (gin66), TMCStepper (teemuatlut), ESP32Encoder (madhephaestus)
//  Board: "ESP32S3 Dev Module", USB CDC On Boot: Enabled
//
//  Serial console at 115200 baud — type "help".
// ===========================================================================
#include "config.h"
#include "settings.h"
#include "sensors.h"
#include "motion.h"
#include "transport.h"
#include "ui.h"
#include "wind.h"
#include "note.h"
#include "remote.h"
#include "web.h"

// ------------------------------------------------------------- jog test
static int      jogMotor = -1;
static uint32_t jogUntil = 0;

bool motionJogStop() {
    if (jogMotor < 0) return false;
    jogUntil = 0;
    return true;
}

static void jogUpdate() {
    if (jogMotor >= 0 && millis() > jogUntil) {
        motionSet(jogMotor, 0);
        jogMotor = -1;
        Serial.println("jog done");
    }
}

// ---------------------------------------------------------------- status
static void printStatus() {
    float T = tapeTension();
    Serial.printf("[%s] %s | v %.2f m/s  k %.2f  r_pull %.1f mm  tape %.1f m\n",
                  stateName(TR.state), TR.message, TR.v_mps, TR.k, TR.r_pull_mm, TR.tape_m);
    Serial.printf("  arm raw %4u  defl %+6.0f (target %.0f)  %s", SNS.arm_raw, armDeflection(),
                  TR.target_counts, magnetStatusText());
    if (!isnan(T)) Serial.printf("  tension %.2f N", T);
    Serial.printf("\n  end L %4.0f mV%s  R %4.0f mV%s  (ambient %4.0f / %4.0f)  motors S %+7.0f T %+7.0f Hz %s\n",
                  SNS.light_l_mV, endLeft() ? " CLEAR" : "", SNS.light_r_mV, endRight() ? " CLEAR" : "",
                  SNS.ambient_l_mV, SNS.ambient_r_mV, motionActual(M_SUPPLY), motionActual(M_TAKEUP),
                  motionEnabled() ? "(enabled)" : "(off)");
}

static void printHelp() {
    Serial.println(F(
        "\nRunning\n"
        "  run | rewind | stop        cleaning pass / rewind / controlled stop\n"
        "  wind s|t [rpm]             tape NOT threaded: wind onto supply (rewind) / take-up\n"
        "  status | watch             print state once / toggle live readout\n"
        "Testing\n"
        "  wifi                       how to reach the phone page\n"
        "  drivers                    check both TMC2209s answer over UART\n"
        "  jog s|t <rpm> [sec]        spin one motor (+ = tape forward)\n"
        "  enable | disable           motor drivers on/off\n"
        "Calibration (no cassette needed for the first two)\n"
        "  cal slack                  record arm position with no tape tension\n"
        "  cal push                   hold the tension roller pushed inwards (as tape would), then send\n"
        "  cal weight <grams>         optional: weight hung on the roller by a thread, see firmware/README\n"
        "Settings\n"
        "  settings                   show all\n"
        "  set <name> <value>         speed tension deflect current hub full endmv invs invt\n"
        "                             autorewind kp ki slacklim tightlim\n"
        "  save | load | defaults     flash storage\n"));
}

// --------------------------------------------------------------- console
static bool setValue(const String &name, float v) {
    if      (name == "speed")      S.speed_mps = constrain(v, SPEED_MIN_MPS, SPEED_MAX_MPS);
    else if (name == "tension")    S.tension_N = v;
    else if (name == "deflect")    S.deflect_deg = v;
    else if (name == "current")    { S.current_mA = constrain((int)v, 100, 1500); motionApplyCurrent(); }
    else if (name == "hub")        S.hub_r_mm = v;
    else if (name == "full")       S.full_r_mm = v;
    else if (name == "endmv")      S.end_mV = (int)v;
    else if (name == "invs")       S.inv_s = v != 0;
    else if (name == "invt")       S.inv_t = v != 0;
    else if (name == "autorewind") S.auto_rewind = v != 0;
    else if (name == "kp")         S.kp = v;
    else if (name == "ki")         S.ki = v;
    else if (name == "slacklim")   S.slack_limit_deg = v;
    else if (name == "tightlim")   S.tight_limit_deg = v;
    else return false;
    return true;
}

static void calibrate(const String &what, float arg) {
    if (!SNS.arm_ok) { note("tension sensor: %s", magnetStatusText()); return; }
    if (what == "slack") {
        S.arm_slack = SNS.arm_raw;
        note("slack position = %d. Now hold the roller pushed in and send 'cal push'.", S.arm_slack);
    } else if (what == "push") {
        if (S.arm_slack < 0) { note("run 'cal slack' first"); return; }
        int d = (int)SNS.arm_raw - S.arm_slack;
        if (d > 2048) d -= 4096;
        if (d < -2048) d += 4096;
        if (abs(d) < 30) { note("arm only moved %d counts - push further", d); return; }
        S.arm_sign = d > 0 ? 1 : -1;
        note("direction set (%+d counts = %.1f deg). 'save' to keep.", d, d / COUNTS_PER_DEG);
    } else if (what == "weight") {
        if (!armCalibrated() || arg <= 0) { note("needs 'cal slack', 'cal push' and a weight in grams"); return; }
        float force = arg * 0.00981f;             // N on the roller
        float T = force / WRAP_FACTOR;            // equivalent tape tension
        float defl = armDeflection();
        if (defl < 10) { note("arm hardly moved - is the weight pulling the right way?"); return; }
        S.counts_per_N = defl / T;
        note("%.0f g = %.2f N tape tension -> %.0f counts (%.1f deg). %.1f counts/N. 'save' to keep.",
                      arg, T, defl, defl / COUNTS_PER_DEG, S.counts_per_N);
    } else {
        note("cal slack | cal push | cal weight <grams>");
    }
}

static bool watching = false;

static void handleLine(String line) {
    line.trim();
    if (!line.length()) return;
    int sp = line.indexOf(' ');
    String cmd = sp < 0 ? line : line.substring(0, sp);
    String rest = sp < 0 ? "" : line.substring(sp + 1);
    rest.trim();
    cmd.toLowerCase();
    if (updateBusy()) { Serial.println("updating the firmware: wait"); return; }

    if (windActive() && cmd != "stop" && cmd != "disable" && cmd != "status" && cmd != "watch") {
        Serial.println("winding: only stop, disable, status and watch work now");
        return;
    }
    if (cmd == "help" || cmd == "?") printHelp();
    else if (cmd == "status")   printStatus();
    else if (cmd == "watch")    watching = !watching;
    else if (cmd == "run")      { transportStart(TDir::FORWARD); Serial.println(TR.message); }
    else if (cmd == "rewind")   { transportStart(TDir::REWIND); Serial.println(TR.message); }
    else if (cmd == "stop")     { transportStop("stopped by command"); windStop("stopped by command"); if (jogMotor >= 0) jogUntil = 0; }
    else if (cmd == "drivers")  note("%s", motionCheckDrivers(Serial) ? "drivers OK" : "driver problem: is the 24 V on?");
    else if (cmd == "wifi")     webPrint(Serial);
    else if (cmd == "enable")   motionEnable(true);
    else if (cmd == "disable")  { windAbort(); motionHalt(); motionEnable(false); }
    else if (cmd == "jog") {
        if (transportBusy()) { Serial.println("busy"); return; }
        char m; float rpm = 0, sec = 2;
        int n = sscanf(rest.c_str(), "%c %f %f", &m, &rpm, &sec);
        if (n < 2 || (m != 's' && m != 't')) { Serial.println("jog s|t <rpm> [sec]"); return; }
        jogMotor = m == 's' ? M_SUPPLY : M_TAKEUP;
        jogUntil = millis() + (uint32_t)(sec * 1000);
        motionEnable(true);
        motionSet(jogMotor, rpm * STEPS_PER_REV / 60.0f);
        Serial.printf("jog %s at %.0f rpm for %.1f s\n", m == 's' ? "supply" : "take-up", rpm, sec);
    }
    else if (cmd == "wind") {
        char m; float rpm = 90, turnsOn = 0, most = 0;
        int n = sscanf(rest.c_str(), "%c %f %f %f", &m, &rpm, &turnsOn, &most);
        if (n < 1 || (m != 's' && m != 't')) { Serial.println("wind s|t [rpm] [turns already on that reel] [stop after turns]"); return; }
        if (jogMotor >= 0) { Serial.println("busy"); return; }
        windStart(m == 's' ? M_SUPPLY : M_TAKEUP, rpm, turnsOn, most);
    }
    else if (cmd == "cal") {
        int sp2 = rest.indexOf(' ');
        String what = sp2 < 0 ? rest : rest.substring(0, sp2);
        float arg = sp2 < 0 ? 0 : rest.substring(sp2 + 1).toFloat();
        calibrate(what, arg);
    }
    else if (cmd == "set") {
        int sp2 = rest.indexOf(' ');
        if (sp2 < 0) { Serial.println("set <name> <value>"); return; }
        String name = rest.substring(0, sp2);
        name.toLowerCase();
        if (setValue(name, rest.substring(sp2 + 1).toFloat())) note("%s set to %s ('save' to keep)", name.c_str(), rest.substring(sp2 + 1).c_str());
        else note("unknown setting");
    }
    else if (cmd == "settings") settingsPrint(Serial);
    else if (cmd == "save")     note("%s", settingsSave() ? "saved" : "SAVE FAILED: settings are not stored");
    else if (cmd == "load")     { bool ok = settingsLoad(); motionApplyCurrent(); Serial.println(ok ? "loaded" : "nothing stored to load"); }
    else if (cmd == "defaults") { settingsReset(); motionApplyCurrent(); Serial.println("defaults (not saved)"); }
    else Serial.println("unknown command - type 'help'");
}

void consoleCommand(const String &line) { handleLine(line); }     // for remote.cpp

static void consoleUpdate() {
    static String buf;
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n' || c == '\r') { handleLine(buf); buf = ""; }
        else if (buf.length() < 80) buf += c;
    }
    static uint32_t lastWatch = 0;
    if (watching && millis() - lastWatch > 250) { lastWatch = millis(); printStatus(); }
}

// ------------------------------------------------------------------ main
void setup() {
    Serial.setTxBufferSize(4096);
    Serial.begin(115200);
    Serial.setTxTimeoutMs(0);        // never wait for a PC that has stopped reading
    uint32_t t0 = millis();
    while (!Serial && millis() - t0 < 1500) delay(10);
    bool stored = settingsLoad();
    sensorsBegin();
    motionBegin();
    uiBegin();
    remoteBegin();
    Serial.println("\nVHS tape cleaner ready - type 'help'");
    Serial.println(stored ? "settings loaded" : "no stored settings: using defaults");
    motionCheckDrivers(Serial);
    webBegin();
    if (!armCalibrated()) Serial.println("tension arm not calibrated yet: see 'help' -> Calibration");
}

void loop() {
    static TState lastState = TState::IDLE;
    static const char *lastMsg = nullptr;
    sensorsUpdate();
    transportUpdate();
    uiUpdate();
    jogUpdate();
    windUpdate();
    remoteUpdate();
    motionPoll();
    for (int i = 0; i < 2; i++) if (DRV[i].failed || DRV[i].lost) {
        const char *why = DRV[i].failed ? "a motor driver overheated or has a short circuit" : "a motor driver lost power";
        if (transportBusy()) transportFault(why);
        if (windActive()) { windAbort(); note("winding stopped: %s", why); }
    }
    consoleUpdate();
    if (TR.state != lastState || TR.message != lastMsg) {
        lastState = TR.state;
        lastMsg = TR.message;
        Serial.printf("[%s] %s\n", stateName(TR.state), TR.message);
    }
}
