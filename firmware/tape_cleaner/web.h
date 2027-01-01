#pragma once
#include <Arduino.h>

// Phone page: joins the home Wi-Fi, or makes its own if it can't. See ../README.md.
void webBegin();
void webPrint(Stream &out);
