#include "ui.h"
#include "config.h"
#include "settings.h"
#include "transport.h"
#include "wind.h"
#include "remote.h"
#include <ESP32Encoder.h>

static ESP32Encoder enc;
static int64_t lastDetent = 0;

void uiBegin() {
    ESP32Encoder::useInternalWeakPullResistors = puType::up;
    enc.attachHalfQuad(PIN_ENC_DT, PIN_ENC_CLK);
    enc.setFilter(1023);
    enc.clearCount();
    pinMode(PIN_ENC_SW, INPUT_PULLUP);
}

// Acts as soon as it goes down, so stopping isn't delayed until it's let go.
static void updateButton() {
    static bool down = false;
    static uint32_t tChange = 0;
    bool pressed = digitalRead(PIN_ENC_SW) == LOW;
    uint32_t now = millis();
    if (pressed == down) tChange = now;
    else if (now - tChange > 30) {                        // steady for 30 ms
        tChange = now;
        down = pressed;
        if (down) remoteKnobPress();
    }
}

static void updateEncoder() {
    int64_t detent = enc.getCount() / ENC_COUNTS_PER_DETENT;
    if (detent == lastDetent) return;
    float v = S.speed_mps + (detent - lastDetent) * SPEED_STEP_MPS;
    lastDetent = detent;
    S.speed_mps = constrain(v, SPEED_MIN_MPS, SPEED_MAX_MPS);
    Serial.printf("speed %.2f m/s\n", S.speed_mps);
}

static void updateLed() {
#ifdef RGB_BUILTIN
    static uint32_t last = 0;
    uint32_t now = millis();
    if (now - last < 100) return;
    last = now;
    uint8_t r = 0, g = 0, b = 0;
    bool blink = (now / 250) % 2;
    switch (TR.state) {
        case TState::IDLE:       g = 8; break;
        case TState::TENSIONING: r = 20; g = 12; break;
        case TState::RUNNING:    if (TR.dir == TDir::FORWARD) b = 30;   // cleaning: blue
                                 else { g = 20; b = 20; }               // rewinding: cyan
                                 break;
        case TState::STOPPING:   r = 30; g = 8; break;
        case TState::FAULT:      r = blink ? 40 : 0; break;
    }
    if (windActive()) { r = 0; g = 20; b = 20; }
    if (remotePending() != Act::NONE) r = g = b = blink ? 25 : 0;      // waiting for the knob: flashing white
    rgbLedWrite(RGB_BUILTIN, r, g, b);
#endif
}

void uiUpdate() {
    updateButton();
    updateEncoder();
    updateLed();
}
