#include "settings.h"
#include <Preferences.h>

Settings S;
static Preferences prefs;

static bool readStored(Settings &out) {
    if (!prefs.begin("tapeclean", true)) return false;
    bool ok = prefs.getBytesLength("cfg") == sizeof(Settings) &&
              prefs.getBytes("cfg", &out, sizeof(out)) == sizeof(out) &&
              out.version == Settings().version;
    prefs.end();
    return ok;
}

bool settingsLoad() {
    Settings tmp;
    if (!readStored(tmp)) return false;
    S = tmp;
    return true;
}

// Reads the settings back afterwards, so "saved" means they really are in flash.
bool settingsSave() {
    if (!prefs.begin("tapeclean", false)) return false;
    size_t n = prefs.putBytes("cfg", &S, sizeof(S));
    prefs.end();
    Settings back;
    return n == sizeof(S) && readStored(back) && memcmp(&back, &S, sizeof(S)) == 0;
}

void settingsReset() { S = Settings(); }

void settingsPrint(Stream &o) {
    o.printf("speed        %.2f m/s\n", S.speed_mps);
    o.printf("tension      %.2f N   (used when weight-calibrated)\n", S.tension_N);
    o.printf("deflect      %.1f deg (used otherwise)\n", S.deflect_deg);
    o.printf("current      %d mA\n", S.current_mA);
    o.printf("arm slack    %d   sign %d   counts/N %.1f\n", S.arm_slack, S.arm_sign, S.counts_per_N);
    o.printf("hub/full r   %.1f / %.1f mm\n", S.hub_r_mm, S.full_r_mm);
    o.printf("end mV       %d\n", S.end_mV);
    o.printf("invs/invt    %d / %d\n", S.inv_s, S.inv_t);
    o.printf("autorewind   %d\n", S.auto_rewind);
    o.printf("kp / ki      %.2f / %.2f\n", S.kp, S.ki);
    o.printf("limits       slack %.0f deg, tight %.0f deg\n", S.slack_limit_deg, S.tight_limit_deg);
}
