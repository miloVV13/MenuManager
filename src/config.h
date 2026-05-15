#pragma once

// ── Числовые ID платформ (не трогать) ────────────────────────
#define PLATFORM_ARDUINO  1
#define PLATFORM_ESP32    2
#define PLATFORM_PICO     3

// ── Числовые ID устройств (не трогать) ───────────────────────
#define INPUT_JOYSTICK  1
#define INPUT_ENCODER   2
#define INPUT_SERIAL    3

#define DISPLAY_SERIAL  1
#define DISPLAY_SSD1306 2
#define DISPLAY_LCD     3

// ============================================================
// Дефолты — используются если не заданы через build_flags.
// При сборке через platformio.ini значения берутся оттуда
// и эти строки игнорируются.
// ============================================================
#ifndef PLATFORM
#define PLATFORM PLATFORM_PICO
#endif

#ifndef INPUT_DEVICE
#define INPUT_DEVICE INPUT_JOYSTICK
#endif

#ifndef DISPLAY_DEVICE
#define DISPLAY_DEVICE DISPLAY_LCD
#endif

// ============================================================
// Пины — задаются автоматически по платформе.
// При необходимости переопредели ниже после блока #if
// ============================================================

#if PLATFORM == PLATFORM_ARDUINO
    #define ENC_S1   2
    #define ENC_S2   4
    #define ENC_KEY  5
    #define J_SW     2
    #define J_VRX    A1
    #define J_VRY    A0
    // I2C (на Uno жёстко A4=SDA, A5=SCL — Wire.begin() без аргументов)
    #define I2C_SDA  A4
    #define I2C_SCL  A5
    #define ADC_MAX  1023
    #define WIRE_BEGIN() Wire.begin()

#elif PLATFORM == PLATFORM_ESP32
    #define ENC_S1   18
    #define ENC_S2   19
    #define ENC_KEY  23
    #define J_SW     23
    #define J_VRX    34
    #define J_VRY    35
    #define I2C_SDA  21
    #define I2C_SCL  22
    #define ADC_MAX  4095
    #define WIRE_BEGIN() Wire.begin(I2C_SDA, I2C_SCL)

#elif PLATFORM == PLATFORM_PICO
    #define ENC_S1   10
    #define ENC_S2   11
    #define ENC_KEY  12
    #define J_SW     12
    #define J_VRX    26
    #define J_VRY    27
    #define I2C_SDA  4
    #define I2C_SCL  5
    #define ADC_MAX  1023
    #define WIRE_BEGIN() Wire.setSDA(I2C_SDA); Wire.setSCL(I2C_SCL); Wire.begin()

#else
    #error "PLATFORM не задан"
#endif

// ── Настройки SSD1306 ────────────────────────────────────────
#define SSD1306_WIDTH    128
#define SSD1306_HEIGHT   32
#define SSD1306_I2C_ADDR 0x3C

// ── Настройки LCD ────────────────────────────────────────────
#define LCD_I2C_ADDR 0x27
#define LCD_COLS     16
#define LCD_ROWS     2

// ── Прочие настройки ─────────────────────────────────────────
#define ENC_LONG_PRESS_MS 600
