#pragma once
#include "config.h"

// ============================================================
// Выбор дисплея: раскомментируй нужное в config.h
// ============================================================
#define DISPLAY_SERIAL  1
#define DISPLAY_SSD1306 2
#define DISPLAY_LCD     3

#if DISPLAY_DEVICE == DISPLAY_SERIAL
    #include "SerialDisp.h"
#elif DISPLAY_DEVICE == DISPLAY_SSD1306
    #include "SSD1306Disp.h"
#elif DISPLAY_DEVICE == DISPLAY_LCD
    #include "LCDDisp.h"
#else
    #error "DISPLAY_DEVICE не задан. Укажи DISPLAY_SERIAL, DISPLAY_SSD1306 или DISPLAY_LCD в config.h"
#endif
