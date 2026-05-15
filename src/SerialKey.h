#pragma once
#include <Arduino.h>

// Управление через Serial Monitor.
// Клавиши: W=вверх  S=вниз  A=назад  D=вправо(редактор)  Enter/пробел=выбор

void InitSerialKey() {}

char ReadSerialKey() {
    while (Serial.available()) {
        char c = (char)Serial.read();
        switch (c) {
            case 'w': case 'W': return 'U';
            case 's': case 'S': return 'D';
            case 'a': case 'A': return 'L';
            case 'd': case 'D': return 'R';
            case '\r': case '\n': case ' ': return 'S';
            default: break;
        }
    }
    return 0;
}
