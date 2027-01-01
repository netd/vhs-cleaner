#include "remote.h"
#include "config.h"
#include "note.h"
#include "motion.h"
#include "sensors.h"
#include "transport.h"
#include "wind.h"

void consoleCommand(const String &line);      // tape_cleaner.ino

struct Msg { char s[64]; };
static QueueHandle_t q = nullptr;
static volatile bool stopWanted = false, updating = false, restartWanted = false;
static volatile Act      pending = Act::NONE;
static volatile uint32_t tPending = 0, tUpdateOk = 0;
static uint32_t tRestart = 0;

void remoteBegin() { q = xQueueCreate(24, sizeof(Msg)); }

const char *actName(Act a) {
    switch (a) {
        case Act::CLEAN:     return "Clean";
        case Act::REWIND:    return "Rewind";
        case Act::WIND_BACK: return "Wind back";
        case Act::WIND_MORE: return "Carry on winding back";
        case Act::WIND_ON_MORE: return "Carry on winding on";
        case Act::WIND_ON:   return "Wind on";
        case Act::WIND_BIT:  return "Wind on a little";
        case Act::UPDATE:    return "Update firmware";
        default:             return "";
    }
}

static bool moving() { return transportBusy() || windActive(); }

Act      remotePending()     { return pending; }
uint32_t remotePendingLeft() {
    if (pending == Act::NONE) return 0;
    uint32_t gone = millis() - tPending;
    return gone < CONFIRM_MS ? CONFIRM_MS - gone : 0;
}
bool updateAllowed() { return tUpdateOk && millis() - tUpdateOk < UPDATE_WINDOW_MS && !moving(); }
void updateRunning(bool on) { updating = on; if (!on) tUpdateOk = 0; }
bool updateBusy()  { return updating; }
void restartSoon() { restartWanted = true; }
void remoteStop()  { stopWanted = true; }

// Only these can come from the web. In particular not jog, enable or run.
bool remoteSend(const char *cmd) {
    static const char *const ok[] = {"ask ", "cancel", "set ", "save", "cal slack", "cal push", "cal weight ", "drivers"};
    if (!q || strlen(cmd) >= sizeof(Msg::s)) return false;
    for (const char *p = cmd; *p; p++) if ((uint8_t)*p < 32 || (uint8_t)*p > 126) return false;
    for (auto o : ok) {
        size_t n = strlen(o);
        bool prefix = o[n - 1] == ' ';
        if (prefix ? strncmp(cmd, o, n) == 0 : strcmp(cmd, o) == 0) {
            Msg m;
            strlcpy(m.s, cmd, sizeof(m.s));
            return xQueueSend(q, &m, 0) == pdTRUE;
        }
    }
    return false;
}

static void ask(const char *what) {
    Act a = !strcmp(what, "clean")    ? Act::CLEAN
          : !strcmp(what, "rewind")   ? Act::REWIND
          : !strcmp(what, "windback") ? Act::WIND_BACK
          : !strcmp(what, "windmore") ? Act::WIND_MORE
          : !strcmp(what, "windonmore") ? Act::WIND_ON_MORE
          : !strcmp(what, "windon")   ? Act::WIND_ON
          : !strcmp(what, "windbit")  ? Act::WIND_BIT
          : !strcmp(what, "update")   ? Act::UPDATE : Act::NONE;
    if (a == Act::NONE) return;
    if (moving() || updating) { note("Stop the machine first."); return; }
    tPending = millis();
    pending = a;
    note("%s: press the knob on the machine to confirm.", actName(a));
}

static void confirmed(Act a) {
    switch (a) {
        case Act::CLEAN:     transportStart(TDir::FORWARD); break;
        case Act::REWIND:    transportStart(TDir::REWIND); break;
        case Act::WIND_BACK: windStart(M_SUPPLY, WIND_RPM); break;
        case Act::WIND_MORE: windStart(M_SUPPLY, WIND_MORE_RPM, WIND_MORE_TURNS); break;
        case Act::WIND_ON_MORE: windStart(M_TAKEUP, WIND_MORE_RPM, WIND_MORE_TURNS); break;
        case Act::WIND_ON:   windStart(M_TAKEUP, WIND_RPM); break;
        case Act::WIND_BIT:  windStart(M_TAKEUP, WIND_BIT_RPM, 0, WIND_BIT_TURNS); break;
        case Act::UPDATE:    tUpdateOk = millis(); note("Update allowed for the next 5 minutes."); break;
        default: break;
    }
}

void remoteKnobPress() {
    Act a = pending;
    if (windActive() || transportBusy()) {
        pending = Act::NONE;
        windStop("stopped by button");
        transportStop("stopped by button");
        return;
    }
    transportStop();                     // cancels an automatic rewind about to start
    if (motionJogStop()) { pending = Act::NONE; return; }
    bool inTime = a != Act::NONE && remotePendingLeft() > 0;
    pending = Act::NONE;
    if (updating) return;
    if (inTime) confirmed(a);
    else note("Knob pressed: choose what to do on the phone page first.");
}

void remoteUpdate() {
    if (stopWanted) {
        stopWanted = false;
        pending = Act::NONE;
        transportStop("stopped from the phone");
        windStop("stopped from the phone");
        motionJogStop();
    }
    if (pending != Act::NONE && remotePendingLeft() == 0) {
        pending = Act::NONE;
        note("Not confirmed in time, so nothing was started.");
    }
    if (restartWanted) {
        if (!tRestart) tRestart = millis();
        if (millis() - tRestart > 1500) ESP.restart();
    }
    Msg m;
    while (q && xQueueReceive(q, &m, 0) == pdTRUE) {
        if (!strncmp(m.s, "ask ", 4)) ask(m.s + 4);
        else if (!strcmp(m.s, "cancel")) { if (pending != Act::NONE) { pending = Act::NONE; note("Cancelled."); } }
        else if (moving() && strncmp(m.s, "set speed ", 10)) note("Stop the machine first.");
        else consoleCommand(m.s);
    }
}
