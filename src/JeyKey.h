#pragma once
#include <Arduino.h>
#include "config.h"

void InitJeyKey() {
    pinMode(J_SW, INPUT_PULLUP);
}

// Returns: 'U' up, 'D' down, 'L' left, 'R' right, 'S' button, 0 neutral
char ReadJeyKey() {
    char x  = map(analogRead(J_VRX), 0, ADC_MAX, 1, 10);
    char y  = map(analogRead(J_VRY), 0, ADC_MAX, 1, 10);
    char sw = digitalRead(J_SW);

    if (sw == LOW) return 'S';
    if (y <= 2)    return 'D';
    if (y >= 8)    return 'U';
    if (x <= 2)    return 'L';
    if (x >= 8)    return 'R';
    return 0;
}
