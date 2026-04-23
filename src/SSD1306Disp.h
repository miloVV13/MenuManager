#pragma once
#if defined(DISPLAY_DEVICE) && DISPLAY_DEVICE == DISPLAY_SSD1306
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include "MenuUtils.h"

// ── Выбор дисплея по высоте из config.h ──────────────────────
#if SSD1306_HEIGHT == 64
static U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
#elif SSD1306_HEIGHT == 32
static U8G2_SSD1306_128X32_UNIVISION_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
#else
#error "SSD1306_HEIGHT должен быть 32 или 64"
#endif

// ── Шрифт 6x10: 6px ширина, 10px высота (baseline) ──────────
#define OLED_FONT    u8g2_font_6x10_tf
#define OLED_CHAR_W  6
#define OLED_CHAR_H  10

#define OLED_TOTAL_ROWS  (SSD1306_HEIGHT / OLED_CHAR_H)
#define OLED_MENU_ROWS   (OLED_TOTAL_ROWS - 1)

void InitDisplay() {
    WIRE_BEGIN();
    u8g2.setBusClock(800000);
    u8g2.begin();
    u8g2.setFont(OLED_FONT);
}

// ── Внутренние функции отрисовки (вызываются внутри firstPage/nextPage) ──

static void draw_menu(uint16_t menu_id, uint8_t cursor) {
    uint16_t idx = find_index_by_id(menu_id);
    if (idx == MENU_TABLE_SIZE) return;

    u8g2.setCursor(0, OLED_CHAR_H);
    u8g2.print(menu_table[idx].label);

    uint8_t offset = (cursor >= OLED_MENU_ROWS) ? cursor - OLED_MENU_ROWS + 1 : 0;

    uint16_t child_id = menu_table[idx].first_child;
    uint8_t  item_num = 0;
    while (child_id != NAN_ID) {
        uint16_t ci = find_index_by_id(child_id);
        if (ci == MENU_TABLE_SIZE) break;

        if (item_num >= offset && item_num < offset + OLED_MENU_ROWS) {
            uint8_t row = item_num - offset + 1;
            u8g2.setCursor(0, (row + 1) * OLED_CHAR_H);
            u8g2.print(item_num == cursor ? '>' : ' ');
            u8g2.print(menu_table[ci].label);
        }

        item_num++;
        child_id = menu_table[ci].next_sibling;
    }
}

static void draw_edit(uint8_t edit_id, uint8_t type) {
    switch (type) {
        case MENU_TYPE_EDIT_IP: {
            u8g2.setCursor(0, OLED_CHAR_H);
            u8g2.print(F("EDIT IP"));
            u8g2.setCursor(0, OLED_CHAR_H * 2);
            for (uint8_t i = 0; i < 4; i++) {
                if (i == cfg.ip.cur) u8g2.print('[');
                u8g2.print(cfg.ip.v[i]);
                if (i == cfg.ip.cur) u8g2.print(']');
                if (i < 3) u8g2.print('.');
            }
            break;
        }
        case MENU_TYPE_EDIT_INT: {
            u8g2.setCursor(0, OLED_CHAR_H);
            u8g2.print(F("EDIT PORT"));
            u8g2.setCursor(0, OLED_CHAR_H * 2);
            u8g2.print(cfg.port.v);
            break;
        }
        case MENU_TYPE_EDIT_STR: {
            uint8_t len   = (uint8_t)strlen(cfg.name.v);
            uint8_t shown = (cfg.name.cur <= len) ? cfg.name.cur : len;
            u8g2.setCursor(0, OLED_CHAR_H);
            u8g2.print(F("EDIT NAME"));
            u8g2.setCursor(0, OLED_CHAR_H * 2);
            u8g2.print('[');
            u8g2.print(cfg.name.v);
            u8g2.print(']');
            u8g2.setCursor((1 + shown) * OLED_CHAR_W, OLED_CHAR_H * 3);
            u8g2.print('^');
            break;
        }
    }
}

// ── Публичные функции ─────────────────────────────────────────

void ShowMenu(uint16_t menu_id, uint8_t cursor) {
    u8g2.firstPage();
    do { draw_menu(menu_id, cursor); } while (u8g2.nextPage());
}

void ShowEditScreen(uint8_t edit_id, uint8_t type) {
    u8g2.firstPage();
    do { draw_edit(edit_id, type); } while (u8g2.nextPage());
}

#endif // DISPLAY_DEVICE == DISPLAY_SSD1306
