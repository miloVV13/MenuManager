#pragma once
#include "MenuTypes.h"

// ── Публичный API ─────────────────────────────────────────────
// Вызови MenuManager_Init() в своём setup(),
// MenuManager_Update() в своём loop().
void MenuManager_Init();
void MenuManager_Update();

// ── Состояние навигации (только чтение снаружи) ───────────────
extern uint16_t current_menu;
extern uint8_t  menu_cursor;
extern bool     in_edit_mode;
extern bool     needs_redraw;

// ── Навигация (доступна если нужен внешний контроль) ──────────
void go_back();
void exit_edit_mode();
void select_item();
void handle_menu_input(char joy);
void process_edit_input(char joy, uint8_t type);
