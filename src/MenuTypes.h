#pragma once
#include <Arduino.h>

// ── Типы редактируемых полей ──────────────────────────────────
#define MAX_STR_VALUE 32

struct IPField  { uint8_t v[4]; uint8_t cur; };
struct IntField { int v; };
struct StrField { char v[MAX_STR_VALUE]; uint8_t cur; };

// Config — поля, доступные для редактирования через меню.
// Добавляй свои поля сюда и регистрируй их через MENU_TYPE_EDIT_*.
struct Config {
    IPField  ip;
    IntField port;
    StrField name;
};

// ── Типы пунктов меню ─────────────────────────────────────────
#define MENU_TYPE_ACTION    0
#define MENU_TYPE_EDIT_IP   1
#define MENU_TYPE_EDIT_INT  2
#define MENU_TYPE_EDIT_STR  3
#define MENU_TYPE_BACK      4

#define NAN_ID 65535

struct MenuItem {
    const char* label;
    uint16_t    id;
    uint16_t    parent_id;
    uint16_t    first_child;
    uint16_t    next_sibling;
    uint8_t     type;
    uint8_t     edit_id;      // 0=ip, 1=port, 2=name
    void        (*on_select)(); // колбэк для ACTION без дочерних (nullptr = ничего)
};
