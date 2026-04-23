#pragma once
#if defined(DISPLAY_DEVICE) && DISPLAY_DEVICE == DISPLAY_LCD
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "MenuUtils.h"

static LiquidCrystal_I2C lcd_disp(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

void InitDisplay() {
    WIRE_BEGIN();
    lcd_disp.init();
    lcd_disp.backlight();
    lcd_disp.clear();
}

static void lcd_print_n(const char* str, uint8_t max) {
    for (uint8_t i = 0; i < max && str[i]; i++)
        lcd_disp.print(str[i]);
}

void ShowMenu(uint16_t menu_id, uint8_t cursor) {
    uint16_t idx = find_index_by_id(menu_id);
    if (idx == MENU_TABLE_SIZE) return;

    lcd_disp.clear();

    uint8_t offset = (cursor >= LCD_ROWS) ? cursor - LCD_ROWS + 1 : 0;

    uint16_t child_id = menu_table[idx].first_child;
    uint8_t  item_num = 0;
    while (child_id != NAN_ID) {
        uint16_t ci = find_index_by_id(child_id);
        if (ci == MENU_TABLE_SIZE) break;

        if (item_num >= offset && item_num < offset + LCD_ROWS) {
            lcd_disp.setCursor(0, item_num - offset);
            lcd_disp.print(item_num == cursor ? '>' : ' ');
            lcd_print_n(menu_table[ci].label, LCD_COLS - 1);
        }

        item_num++;
        child_id = menu_table[ci].next_sibling;
    }
}

void ShowEditScreen(uint8_t edit_id, uint8_t type) {
    lcd_disp.clear();

    switch (type) {
        case MENU_TYPE_EDIT_IP: {
            lcd_disp.setCursor(0, 0);
            lcd_disp.print(F("EDIT IP"));
            lcd_disp.setCursor(0, 1);
            char buf[20] = {};
            uint8_t pos = 0;
            for (uint8_t i = 0; i < 4; i++) {
                if (i == cfg.ip.cur) buf[pos++] = '[';
                pos += sprintf(buf + pos, "%d", cfg.ip.v[i]);
                if (i == cfg.ip.cur) buf[pos++] = ']';
                if (i < 3) buf[pos++] = '.';
            }
            lcd_print_n(buf, LCD_COLS);
            break;
        }
        case MENU_TYPE_EDIT_INT: {
            lcd_disp.setCursor(0, 0);
            lcd_disp.print(F("EDIT PORT"));
            lcd_disp.setCursor(0, 1);
            lcd_disp.print(cfg.port.v);
            break;
        }
        case MENU_TYPE_EDIT_STR: {
            uint8_t len   = (uint8_t)strlen(cfg.name.v);
            uint8_t shown = (cfg.name.cur <= len) ? cfg.name.cur : len;
            lcd_disp.setCursor(0, 0);
            lcd_disp.print(F("EDIT NAME"));
            lcd_disp.setCursor(0, 1);
            lcd_disp.print('[');
            lcd_print_n(cfg.name.v, LCD_COLS - 2);
            lcd_disp.print(']');
            if (LCD_ROWS >= 3) {
                lcd_disp.setCursor(0, 2);
                for (uint8_t i = 0; i < shown + 1 && i < (uint8_t)(LCD_COLS - 1); i++)
                    lcd_disp.print(' ');
                lcd_disp.print('^');
            }
            break;
        }
    }
}
#endif // DISPLAY_DEVICE == DISPLAY_LCD
