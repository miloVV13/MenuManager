// ============================================================
// Arduino Menu System — Menu Manager
// ============================================================

#include <Arduino.h>
#include <string.h>
#include "MenuData.h"      // cfg, menu_table — только здесь
#include "MenuManager.h"
#include "MenuUtils.h"
#include "InputKey.h"
#include "Display.h"

// ── Состояние навигации ──────────────────────────────────────
uint16_t current_menu = 0;
uint8_t  menu_cursor  = 0;
bool     in_edit_mode = false;
bool     needs_redraw = true;

static char prev_joy = 0;

// ============================================================
// Сброс курсора редактора при входе
// ============================================================

static void reset_edit_cursor(uint8_t edit_id) {
    switch (edit_id) {
        case 0: cfg.ip.cur   = 0; break;
        case 2: cfg.name.cur = 0; break;
    }
}

// ============================================================
// Навигация по меню
// ============================================================

void go_back() {
    uint16_t idx = find_index_by_id(current_menu);
    if (idx < MENU_TABLE_SIZE && menu_table[idx].parent_id != NAN_ID)
        current_menu = menu_table[idx].parent_id;
    else
        current_menu = 0;
    menu_cursor = 0;
}

void exit_edit_mode() {
    in_edit_mode = false;
    uint16_t edit_id  = current_menu;
    uint16_t edit_idx = find_index_by_id(edit_id);

    if (edit_idx < MENU_TABLE_SIZE && menu_table[edit_idx].parent_id != NAN_ID) {
        uint16_t parent_id = menu_table[edit_idx].parent_id;
        current_menu = parent_id;

        uint16_t par_idx = find_index_by_id(parent_id);
        menu_cursor = 0;
        if (par_idx < MENU_TABLE_SIZE) {
            uint16_t child_id = menu_table[par_idx].first_child;
            uint8_t  pos = 0;
            while (child_id != NAN_ID) {
                if (child_id == edit_id) { menu_cursor = pos; break; }
                uint16_t ci = find_index_by_id(child_id);
                if (ci == MENU_TABLE_SIZE) break;
                pos++;
                child_id = menu_table[ci].next_sibling;
            }
        }
    } else {
        current_menu = 0;
        menu_cursor  = 0;
    }
}

void select_item() {
    uint16_t sel_id  = get_child_by_cursor(current_menu, menu_cursor);
    if (sel_id == NAN_ID) return;
    uint16_t sel_idx = find_index_by_id(sel_id);
    if (sel_idx == MENU_TABLE_SIZE) return;

    uint8_t type = menu_table[sel_idx].type;

    if (type == MENU_TYPE_BACK) {
        go_back();
    } else if (type == MENU_TYPE_EDIT_IP  ||
               type == MENU_TYPE_EDIT_INT ||
               type == MENU_TYPE_EDIT_STR) {
        current_menu = sel_id;
        in_edit_mode = true;
        reset_edit_cursor(menu_table[sel_idx].edit_id);
    } else if (menu_table[sel_idx].first_child != NAN_ID) {
        current_menu = sel_id;
        menu_cursor  = 0;
    } else {
        // ACTION без дочерних — вызвать колбэк пользователя
        if (menu_table[sel_idx].on_select) menu_table[sel_idx].on_select();
    }
}

void handle_menu_input(char joy) {
    uint8_t n = count_children(current_menu);
    if (n == 0) return;

    if      (joy == 'U') menu_cursor = (menu_cursor == 0) ? n - 1 : menu_cursor - 1;
    else if (joy == 'D') menu_cursor = (menu_cursor + 1) % n;
    else if (joy == 'L') go_back();
    else if (joy == 'S') select_item();
}

// ============================================================
// Редактирование значений
// ============================================================

void process_edit_input(char joy, uint8_t type) {
    switch (type) {

        case MENU_TYPE_EDIT_IP: {
            if      (joy == 'U') cfg.ip.v[cfg.ip.cur] = (cfg.ip.v[cfg.ip.cur] < 255) ? cfg.ip.v[cfg.ip.cur] + 1 : 0;
            else if (joy == 'D') cfg.ip.v[cfg.ip.cur] = (cfg.ip.v[cfg.ip.cur] > 0)   ? cfg.ip.v[cfg.ip.cur] - 1 : 255;
            else if (joy == 'S' || joy == 'R') {
                if (cfg.ip.cur < 3) cfg.ip.cur++;
                else exit_edit_mode();
            }
            else if (joy == 'L') exit_edit_mode();
            break;
        }

        case MENU_TYPE_EDIT_INT: {
            if      (joy == 'U') { if (cfg.port.v < 65535) cfg.port.v++; }
            else if (joy == 'D') { if (cfg.port.v > 0)     cfg.port.v--; }
            else if (joy == 'R') { cfg.port.v = (cfg.port.v <= 65525) ? cfg.port.v + 10 : 65535; }
            else if (joy == 'S' || joy == 'L') exit_edit_mode();
            break;
        }

        case MENU_TYPE_EDIT_STR: {
            uint8_t len = (uint8_t)strlen(cfg.name.v);

            if (joy == 'U' || joy == 'D') {
                if (cfg.name.cur >= len && len < MAX_STR_VALUE - 1) {
                    cfg.name.v[len] = 'a'; cfg.name.v[len + 1] = '\0'; len++;
                }
                if (cfg.name.cur < len) {
                    if (joy == 'U') cfg.name.v[cfg.name.cur] = (cfg.name.v[cfg.name.cur] < '~') ? cfg.name.v[cfg.name.cur] + 1 : ' ';
                    else            cfg.name.v[cfg.name.cur] = (cfg.name.v[cfg.name.cur] > ' ') ? cfg.name.v[cfg.name.cur] - 1 : '~';
                }
            } else if (joy == 'S' || joy == 'R') {
                if (cfg.name.cur < len) cfg.name.cur++;
                else if (len < MAX_STR_VALUE - 1) {
                    cfg.name.v[len] = 'a'; cfg.name.v[len + 1] = '\0'; cfg.name.cur++;
                }
            } else if (joy == 'L') {
                exit_edit_mode();
            }
            break;
        }
    }
}

// ============================================================
// Публичный API
// ============================================================

void MenuManager_Init() {
    InitInput();
    InitDisplay();
}

void MenuManager_Update() {
    char joy       = ReadInput();
    bool new_input = (joy != 0 && joy != prev_joy);
    prev_joy = joy;

    if (in_edit_mode) {
        uint16_t ci = find_index_by_id(current_menu);
        if (ci == MENU_TABLE_SIZE) { exit_edit_mode(); return; }

        if (needs_redraw) {
            ShowEditScreen(menu_table[ci].edit_id, menu_table[ci].type);
            needs_redraw = false;
        }
        if (new_input) {
            process_edit_input(joy, menu_table[ci].type);
            needs_redraw = true;
        }
    } else {
        if (needs_redraw) {
            ShowMenu(current_menu, menu_cursor);
            needs_redraw = false;
        }
        if (new_input) {
            handle_menu_input(joy);
            needs_redraw = true;
        }
    }

    delay(50);
}
