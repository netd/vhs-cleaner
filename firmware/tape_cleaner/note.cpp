#include "note.h"
#include <stdarg.h>

static char         text[160] = "";
static uint32_t     number = 0;
static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;   // the web server runs on the other core

void note(const char *fmt, ...) {
    char b[sizeof(text)];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    portENTER_CRITICAL(&lock);
    memcpy(text, b, sizeof(text));
    number++;
    portEXIT_CRITICAL(&lock);
    Serial.println(b);
}

uint32_t noteGet(char *out, size_t size) {
    portENTER_CRITICAL(&lock);
    strlcpy(out, text, size);
    uint32_t n = number;
    portEXIT_CRITICAL(&lock);
    return n;
}
