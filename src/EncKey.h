#pragma once
#include <Arduino.h>
#include "config.h"

// ── Прерывание: считает шаги энкодера ────────────────────────
static volatile int8_t enc_count = 0;

static void enc_isr() {
    // При падающем фронте S1 читаем S2 — он определяет направление
    if (digitalRead(ENC_S1) == LOW) {
        enc_count += (digitalRead(ENC_S2) == HIGH) ? 1 : -1;
    }
}

// ── Состояние кнопки ─────────────────────────────────────────
static uint32_t enc_sw_time  = 0;
static bool     enc_sw_held  = false;
static bool     enc_long_fired = false;

void InitEncKey() {
    pinMode(ENC_S1,  INPUT_PULLUP);
    pinMode(ENC_S2,  INPUT_PULLUP);
    pinMode(ENC_KEY, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(ENC_S1), enc_isr, CHANGE);
}

// Returns: 'U' CW, 'D' CCW, 'S' short press, 'L' long press (back), 0 neutral
char ReadEncKey() {
    // Энкодер — читаем накопленный счётчик из ISR
    if (enc_count != 0) {
        char result = (enc_count > 0) ? 'U' : 'D';
        enc_count = 0;
        return result;
    }

    // Кнопка
    uint8_t sw = digitalRead(ENC_KEY);
    if (sw == LOW && !enc_sw_held) {
        enc_sw_held    = true;
        enc_long_fired = false;
        enc_sw_time    = millis();
    } else if (sw == LOW && enc_sw_held && !enc_long_fired) {
        if ((millis() - enc_sw_time) >= ENC_LONG_PRESS_MS) {
            enc_long_fired = true;
            return 'L';
        }
    } else if (sw == HIGH && enc_sw_held) {
        enc_sw_held = false;
        if (!enc_long_fired) return 'S';
    }

    return 0;
}
