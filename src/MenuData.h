#pragma once
// ============================================================
// Данные приложения — редактируй здесь:
//   • начальные значения Config (cfg)
//   • структуру меню (menu_table) и колбэки ACTION-пунктов
//
// ВАЖНО: включать ТОЛЬКО из MenuManager.cpp
// ============================================================
#include "MenuTypes.h"

// ── Начальные значения конфигурации ──────────────────────────
Config cfg = {
    {{192, 168, 1, 100}, 0},
    {8080},
    {"miloVV", 0}
};

// ── Колбэки пунктов меню — объяви свои функции здесь ─────────
// Пример:
// extern void on_save();    // определена в main.cpp пользователя

// ── Таблица меню ─────────────────────────────────────────────
// Последнее поле — on_select: функция вызывается при выборе
// ACTION-пункта без дочерних. nullptr = ничего не делать.
MenuItem menu_table[] = {
    // label,             id,  parent,  child,   next,    type,               edit_id, on_select
    {"Main Menu",         0,   NAN_ID,  1,       NAN_ID,  MENU_TYPE_ACTION,   255,     nullptr},
        {"Settings",      1,   0,       5,       2,       MENU_TYPE_ACTION,   255,     nullptr},
            {"Edit IP",   5,   1,       NAN_ID,  6,       MENU_TYPE_EDIT_IP,  0,       nullptr},
            {"Edit Port", 6,   1,       NAN_ID,  7,       MENU_TYPE_EDIT_INT, 1,       nullptr},
            {"Dev Name",  7,   1,       NAN_ID,  8,       MENU_TYPE_EDIT_STR, 2,       nullptr},
            {"Back",      8,   1,       NAN_ID,  NAN_ID,  MENU_TYPE_BACK,     255,     nullptr},

        {"Void",          2,   0,       9,       3,       MENU_TYPE_ACTION,   255,     nullptr},
            {"Door",      9,   2,       NAN_ID,  10,      MENU_TYPE_EDIT_IP,  0,       nullptr},
            {"Gun",       10,  2,       NAN_ID,  11,      MENU_TYPE_EDIT_INT, 1,       nullptr},
            {"Sky",       11,  2,       NAN_ID,  12,      MENU_TYPE_EDIT_STR, 2,       nullptr},
            {"Back",      12,  2,       NAN_ID,  NAN_ID,  MENU_TYPE_BACK,     255,     nullptr},

        {"Cave",          3,   0,       13,      4,       MENU_TYPE_ACTION,   255,     nullptr},
            {"One",       13,  3,       17,      14,      MENU_TYPE_ACTION,   255,     nullptr},
                {"End",   17,  13,      NAN_ID,  18,      MENU_TYPE_ACTION,   255,     nullptr},
                {"Back",  18,  13,      NAN_ID,  NAN_ID,  MENU_TYPE_BACK,     255,     nullptr},
            {"Two",       14,  3,       NAN_ID,  15,      MENU_TYPE_ACTION,   255,     nullptr},
            {"Three",     15,  3,       NAN_ID,  16,      MENU_TYPE_ACTION,   255,     nullptr},
            {"Back",      16,  3,       NAN_ID,  NAN_ID,  MENU_TYPE_BACK,     255,     nullptr},

        {"Save",          4,   0,       NAN_ID,  NAN_ID,  MENU_TYPE_ACTION,   255,     nullptr},
};

const uint16_t MENU_TABLE_SIZE = sizeof(menu_table) / sizeof(menu_table[0]);
