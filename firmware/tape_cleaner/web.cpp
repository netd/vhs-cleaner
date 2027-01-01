#include "web.h"
#include "config.h"
#include "settings.h"
#include "sensors.h"
#include "motion.h"
#include "transport.h"
#include "wind.h"
#include "note.h"
#include "remote.h"
#include "page.h"
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Update.h>
#include <Preferences.h>
#include <esp_task_wdt.h>

// Everything here runs in its own task on core 0. The main loop (core 1) controls the motors
// and never waits for Wi-Fi.
// Browsers open spare connections and send nothing on them. The stock server waits 5 s on each,
// which could hold up STOP, so drop them sooner.
class PageServer : public WebServer {
public:
    using WebServer::WebServer;
    void handleClient() override {
        if (_currentStatus == HC_WAIT_READ && !_currentClient.available() && millis() - _statusChange > 250) {
            _currentClient.stop();
            _currentStatus = HC_NONE;
        }
        WebServer::handleClient();
    }
};
static PageServer server(80);
static DNSServer dns;
static String    homeName, homePass;
static bool      apOn = false, mdnsOn = false;
static uint32_t  tTry = 0, tDown = 0;
static bool      reconnect = false;
static uint32_t  tReconnect = 0;
constexpr uint32_t JOIN_MS  = 15000;      // no home Wi-Fi for this long: turn on our own
constexpr uint32_t RETRY_MS = 60000;

static String esc(const String &s) {
    String o;
    for (char c : s) {
        if (c == '"' || c == '\\') { o += '\\'; o += c; }
        else if ((uint8_t)c < 32) o += ' ';
        else o += c;
    }
    return o;
}

// A web page from elsewhere can't add this header without permission, which is never given,
// so another site open on the same phone can't send requests to the machine.
static bool fromOurPage() {
    if (server.header("X-Tape-Cleaner") == "1") return true;
    server.send(403, "text/plain", "forbidden");
    return false;
}

static void sendStatus() {
    char n[160], b[1100];
    uint32_t num = noteGet(n, sizeof(n));
    bool wind = windActive();
    const char *doing = wind ? (windMotor() == M_SUPPLY ? "Winding back" : "Winding on")
                      : transportBusy() ? (TR.dir == TDir::FORWARD ? "Cleaning" : "Rewinding") : "";
    float T = tapeTension();
    char ten[16] = "null";
    if (!isnan(T)) snprintf(ten, sizeof(ten), "%.2f", T);
    snprintf(b, sizeof(b),
        "{\"state\":\"%s\",\"doing\":\"%s\",\"msg\":\"%s\",\"busy\":%d,\"v\":%.2f,\"set\":%.2f,\"m\":%.1f,"
        "\"turns\":%.0f,\"rpm\":%.0f,\"arm\":\"%s\",\"armok\":%d,\"cal\":%d,\"raw\":%u,\"defl\":%.1f,\"goal\":%.1f,"
        "\"max\":%.0f,\"tension\":%s,\"l\":%.0f,\"r\":%.0f,\"al\":%.0f,\"ar\":%.0f,\"end\":%d,\"lmin\":%d,"
        "\"drv\":[{\"ok\":%d,\"hot\":%d,\"bad\":%d,\"load\":%d},{\"ok\":%d,\"hot\":%d,\"bad\":%d,\"load\":%d}],"
        "\"ask\":\"%s\",\"left\":%lu,\"upd\":%d,\"note\":\"%s\",\"n\":%lu,\"rssi\":%d}",
        wind ? "winding" : stateName(TR.state), doing, esc(TR.message).c_str(), wind || transportBusy(),
        TR.v_mps, S.speed_mps, TR.tape_m, windTurns(), windRpm(), magnetStatusText(), SNS.arm_ok, armCalibrated(),
        SNS.arm_raw, armDeflection() / COUNTS_PER_DEG,
        (S.counts_per_N > 0 ? S.tension_N * S.counts_per_N / COUNTS_PER_DEG : S.deflect_deg), S.tight_limit_deg, ten,
        SNS.light_l_mV, SNS.light_r_mV, SNS.ambient_l_mV, SNS.ambient_r_mV, S.end_mV, max(LIGHT_MIN_MV, S.end_mV + 400),
        DRV[0].answering, DRV[0].hot, DRV[0].failed, DRV[0].load, DRV[1].answering, DRV[1].hot, DRV[1].failed, DRV[1].load,
        actName(remotePending()), (unsigned long)(remotePendingLeft() / 1000), updateAllowed(), esc(n).c_str(),
        (unsigned long)num, WiFi.status() == WL_CONNECTED ? WiFi.RSSI() : 0);
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", b);
}

static void sendSettings() {
    char b[420];
    snprintf(b, sizeof(b),
        "{\"speed\":%.2f,\"tension\":%.2f,\"deflect\":%.1f,\"current\":%d,\"hub\":%.1f,\"full\":%.1f,\"endmv\":%d,"
        "\"invs\":%d,\"invt\":%d,\"autorewind\":%d,\"kp\":%.2f,\"ki\":%.2f,\"slacklim\":%.0f,\"tightlim\":%.0f,\"weighed\":%d}",
        S.speed_mps, S.tension_N, S.deflect_deg, S.current_mA, S.hub_r_mm, S.full_r_mm, S.end_mV, S.inv_s, S.inv_t,
        S.auto_rewind, S.kp, S.ki, S.slack_limit_deg, S.tight_limit_deg, S.counts_per_N > 0);
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", b);
}

// The password is never sent back out.
static void sendWifi() {
    bool up = WiFi.status() == WL_CONNECTED;
    String j = "{\"home\":\"" + esc(homeName) + "\",\"up\":" + (up ? "1" : "0") + ",\"ip\":\"" +
               (up ? WiFi.localIP().toString() : String("")) + "\",\"ap\":" + (apOn ? "1" : "0") + "}";
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", j);
}

static void saveWifi() {
    if (!fromOurPage()) return;
    if (transportBusy() || windActive()) { server.send(409, "text/plain", "Stop the machine first."); return; }
    String name = server.arg("name"), pass = server.arg("pass");
    if (name.length() > 32 || pass.length() > 63 || (pass.length() && pass.length() < 8)) {
        server.send(400, "text/plain", "The name can be up to 32 characters, and the password 8 to 63.");
        return;
    }
    Preferences p;
    bool ok = p.begin("tapewifi", false);
    if (ok) { p.putString("name", name); p.putString("pass", pass); ok = p.getString("name") == name; p.end(); }
    if (!ok) { server.send(500, "text/plain", "Couldn't store it."); return; }
    homeName = name; homePass = pass;
    server.send(200, "text/plain", "ok");
    reconnect = true;
    tReconnect = millis();                // give the reply time to get out first
}

// ---- firmware upload: refused unless it was confirmed on the knob ----
static bool     upOk = false, upMine = false;
static String   upErr;
static void uploadChunk() {
    HTTPUpload &u = server.upload();
    if (u.status == UPLOAD_FILE_START) {
        upOk = false; upErr = ""; upMine = false;
        if (server.header("X-Tape-Cleaner") != "1") { upErr = "forbidden"; return; }
        if (!updateAllowed()) { upErr = "Not confirmed on the machine."; return; }
        updateRunning(true);
        upMine = true;
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) upErr = Update.errorString();
    } else if (u.status == UPLOAD_FILE_WRITE) {
        if (upMine && !upErr.length() && Update.write(u.buf, u.currentSize) != u.currentSize) upErr = Update.errorString();
    } else if (u.status == UPLOAD_FILE_END) {
        if (upMine && !upErr.length()) { if (Update.end(true)) upOk = true; else upErr = Update.errorString(); }
        if (upMine && !upOk) { Update.abort(); updateRunning(false); }
    } else if (u.status == UPLOAD_FILE_ABORTED) {
        if (upMine) { Update.abort(); updateRunning(false); }
        upOk = false;
        upErr = "Upload interrupted.";
    }
}
static void uploadDone() {
    if (upOk) { server.send(200, "text/plain", "ok"); note("Firmware updated: restarting."); restartSoon(); }
    else server.send(400, "text/plain", upErr.length() ? upErr : String("No file."));
    upOk = false;
}

// ---- Wi-Fi ----
static void apStart() {
    if (apOn) return;
    WiFi.mode(homeName.length() ? WIFI_AP_STA : WIFI_AP);
    apOn = WiFi.softAP(AP_NAME, AP_PASSWORD);
    dns.start(53, "*", WiFi.softAPIP());                 // any address opens the page
}
static void join() {
    tTry = millis();
    if (!homeName.length()) return;
    WiFi.mode(apOn ? WIFI_AP_STA : WIFI_STA);
    WiFi.begin(homeName.c_str(), homePass.length() ? homePass.c_str() : nullptr);
}

static void wifiUpdate() {
    uint32_t now = millis();
    if (reconnect && now - tReconnect > 700) {
        reconnect = false;
        WiFi.disconnect();
        if (!homeName.length()) apStart(); else join();
        tDown = now;
    }
    if (WiFi.status() == WL_CONNECTED) {
        tDown = now;
        if (!mdnsOn) mdnsOn = MDNS.begin(HOST_NAME);
        // Leave our own Wi-Fi up while someone is using it, so they can read the new address.
        if (apOn && WiFi.softAPgetStationNum() == 0) { dns.stop(); WiFi.softAPdisconnect(true); apOn = false; }
    } else {
        if (mdnsOn) { MDNS.end(); mdnsOn = false; }
        if (!apOn && now - tDown > JOIN_MS) apStart();
        // Searching for the home network interrupts our own, so not while someone is on it.
        if (homeName.length() && now - tTry > RETRY_MS && WiFi.softAPgetStationNum() == 0) join();
    }
    if (apOn) dns.processNextRequest();
}

static void webTask(void *) {
    static const char *keep[] = {"X-Tape-Cleaner"};
    WiFi.persistent(false);
    WiFi.setAutoReconnect(false);         // wifiUpdate() decides when to try again
    WiFi.setHostname(HOST_NAME);
    Preferences p;
    if (p.begin("tapewifi", true)) { homeName = p.getString("name", ""); homePass = p.getString("pass", ""); p.end(); }
    tDown = millis();
    if (homeName.length()) join(); else apStart();

    server.collectHeaders(keep, 1);
    server.on("/", HTTP_GET, [] { server.sendHeader("Cache-Control", "no-cache"); server.send_P(200, "text/html; charset=utf-8", PAGE); });
    server.on("/api/status", HTTP_GET, sendStatus);
    server.on("/api/settings", HTTP_GET, sendSettings);
    server.on("/api/wifi", HTTP_GET, sendWifi);
    server.on("/api/wifi", HTTP_POST, saveWifi);
    server.on("/api/stop", HTTP_POST, [] { if (fromOurPage()) { remoteStop(); server.send(200, "text/plain", "ok"); } });
    server.on("/api/cmd", HTTP_POST, [] {
        if (!fromOurPage()) return;
        bool ok = remoteSend(server.arg("c").c_str());
        server.send(ok ? 200 : 400, "text/plain", ok ? "ok" : "not accepted");
    });
    server.on("/update", HTTP_POST, uploadDone, uploadChunk);
    server.onNotFound([] {
        if (apOn && server.method() == HTTP_GET) { server.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/"); server.send(302, "text/plain", ""); }
        else server.send(404, "text/plain", "not found");
    });
    server.begin();
    for (;;) {
        server.handleClient();
        wifiUpdate();
        vTaskDelay(pdMS_TO_TICKS(2));
    }
}

// A slow or stalled phone can keep this core busy for several seconds. That is harmless here,
// but the core's watchdog would restart the machine in the middle of a run.
void webBegin() {
    // Not disableCore0WDT(): that leaves the idle hook behind, which then floods the console with errors.
    esp_task_wdt_config_t w = {.timeout_ms = 5000, .idle_core_mask = 0, .trigger_panic = true};
    esp_task_wdt_reconfigure(&w);
    xTaskCreatePinnedToCore(webTask, "web", 10240, nullptr, 1, nullptr, 0);
}

void webPrint(Stream &o) {
    if (WiFi.status() == WL_CONNECTED)
        o.printf("on your Wi-Fi: http://%s.local or http://%s (signal %d dBm)\n", HOST_NAME, WiFi.localIP().toString().c_str(), WiFi.RSSI());
    if (apOn)
        o.printf("own Wi-Fi \"%s\" (password in config.h): http://%s\n", AP_NAME, WiFi.softAPIP().toString().c_str());
    if (WiFi.status() != WL_CONNECTED && !apOn) o.println("Wi-Fi is still starting");
}
