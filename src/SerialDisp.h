#pragma once
#include <Arduino.h>
#include "MenuUtils.h"

static void serial_print_edit_value(uint8_t edit_id) {
    switch (edit_id) {
        case 0: { char buf[16]; format_ip(cfg.ip.v, buf); Serial.print(buf); break; }
        case 1: Serial.print(cfg.port.v); break;
        case 2: Serial.print(cfg.name.v); break;
    }
}

void InitDisplay() {}

void ShowMenu(uint16_t menu_id, uint8_t cursor) {
    uint16_t idx = find_index_by_id(menu_id);
    if (idx == MENU_TABLE_SIZE) return;

    Serial.println();
    Serial.print(F("=== "));
    Serial.print(menu_table[idx].label);
    Serial.println(F(" ==="));

    uint16_t child_id = menu_table[idx].first_child;
    uint8_t  item_num = 0;
    while (child_id != NAN_ID) {
        uint16_t ci = find_index_by_id(child_id);
        if (ci == MENU_TABLE_SIZE) break;

        Serial.print(item_num == cursor ? F("> ") : F("  "));
        Serial.print(menu_table[ci].label);

        uint8_t type = menu_table[ci].type;
        if (type == MENU_TYPE_EDIT_IP  ||
            type == MENU_TYPE_EDIT_INT ||
            type == MENU_TYPE_EDIT_STR) {
            Serial.print(F(" ["));
            serial_print_edit_value(menu_table[ci].edit_id);
            Serial.print(F("]"));
        }

        Serial.println();
        item_num++;
        child_id = menu_table[ci].next_sibling;
    }
    Serial.println();
}

void ShowEditScreen(uint8_t edit_id, uint8_t type) {
    Serial.println();
    switch (type) {
        case MENU_TYPE_EDIT_IP: {
            Serial.println(F("=== EDIT IP ==="));
            for (uint8_t i = 0; i < 4; i++) {
                if (i == cfg.ip.cur) Serial.print('[');
                Serial.print(cfg.ip.v[i]);
                if (i == cfg.ip.cur) Serial.print(']');
                if (i < 3) Serial.print('.');
            }
            Serial.println();
            Serial.println(F("U/D: значение  S/R: след.октет  L: выход"));
            break;
        }
        case MENU_TYPE_EDIT_INT: {
            Serial.println(F("=== EDIT PORT ==="));
            Serial.println(cfg.port.v);
            Serial.println(F("U/D: +-1  R: +10  S/L: выход"));
            break;
        }
        case MENU_TYPE_EDIT_STR: {
            uint8_t len   = (uint8_t)strlen(cfg.name.v);
            uint8_t shown = (cfg.name.cur <= len) ? cfg.name.cur : len;
            Serial.println(F("=== EDIT NAME ==="));
            Serial.print('[');
            Serial.print(cfg.name.v);
            Serial.println(']');
            Serial.print(' ');
            for (uint8_t i = 0; i < shown; i++) Serial.print(' ');
            Serial.println('^');
            Serial.println(F("U/D: символ  S/R: след.  L: выход"));
            break;
        }
    }
}
