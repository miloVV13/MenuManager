#pragma once
#include "MenuTypes.h"

// Определения в MenuData.h, включаемом из MenuManager.cpp
extern Config cfg;
extern MenuItem menu_table[];
extern const uint16_t MENU_TABLE_SIZE;

static inline uint16_t find_index_by_id(uint16_t id) {
    if (id == NAN_ID) return MENU_TABLE_SIZE;
    for (uint16_t i = 0; i < MENU_TABLE_SIZE; i++)
        if (menu_table[i].id == id) return i;
    return MENU_TABLE_SIZE;
}

static inline void format_ip(const uint8_t* ip, char* buf) {
    sprintf(buf, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
}

static inline uint8_t count_children(uint16_t menu_id) {
    uint16_t idx = find_index_by_id(menu_id);
    if (idx == MENU_TABLE_SIZE) return 0;
    uint8_t  count    = 0;
    uint16_t child_id = menu_table[idx].first_child;
    while (child_id != NAN_ID) {
        uint16_t ci = find_index_by_id(child_id);
        if (ci == MENU_TABLE_SIZE) break;
        count++;
        child_id = menu_table[ci].next_sibling;
    }
    return count;
}

static inline uint16_t get_child_by_cursor(uint16_t menu_id, uint8_t cursor) {
    uint16_t idx = find_index_by_id(menu_id);
    if (idx == MENU_TABLE_SIZE) return NAN_ID;
    uint16_t child_id = menu_table[idx].first_child;
    for (uint8_t i = 0; i < cursor; i++) {
        if (child_id == NAN_ID) return NAN_ID;
        uint16_t ci = find_index_by_id(child_id);
        if (ci == MENU_TABLE_SIZE) return NAN_ID;
        child_id = menu_table[ci].next_sibling;
    }
    return child_id;
}
