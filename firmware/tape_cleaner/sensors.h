#pragma once
#include <Arduino.h>

struct SensorState {
    // tension arm (AS5600)
    bool     arm_present = false;// AS5600 answers on I2C
    bool     arm_ok = false;     // read succeeded and magnet detected
    uint16_t arm_raw = 0;        // 0..4095
    uint8_t  arm_status = 0;     // MD/ML/MH bits
    // end-of-tape sensors: millivolts of light from the IR LED (LED-on minus LED-off)
    float    light_l_mV = 0, light_r_mV = 0;
    float    ambient_l_mV = 0, ambient_r_mV = 0;   // raw reading with the LED off
};

extern SensorState SNS;

void sensorsBegin();
void sensorsUpdate();              // call every loop(); never blocks

// Arm deflection from the slack position, in AS5600 counts, positive = more tension.
float armDeflection();
// Tape tension estimate in newtons (NAN if not weight-calibrated).
float tapeTension();
bool  armCalibrated();
bool  endLeft();                   // clear leader in front of the supply-side sensor
bool  endRight();                  // clear leader in front of the take-up-side sensor
const char *magnetStatusText();
