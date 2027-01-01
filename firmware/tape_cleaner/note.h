#pragma once
#include <Arduino.h>

// One-line result of the last thing asked for: printed on the console and shown on the phone page.
void note(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
uint32_t noteGet(char *out, size_t size);     // copies the text, returns its number (goes up by 1 each time)
