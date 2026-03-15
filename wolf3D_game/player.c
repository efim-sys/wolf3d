#include "player.h"
#include "export.h"

extern struct exp_os *os;

Player_t* create_player(fixed_t x, fixed_t y, uint16_t angle, uint16_t color) {
    Player_t *p = os->malloc(sizeof(Player_t));
    *p = (Player_t){
        .x = x,
        .y = y,
        .vn = 0,
        .vb = 0,
        .va = 0,
        .angle = angle,
        .color = color,
        .next = NULL,
    };
    return p;
}

void add_player(Player_t **players, fixed_t x, fixed_t y, uint16_t angle, uint16_t color) {
    Player_t *new_p = create_player(x, y, angle, color);
    if (*players == NULL) {
        *players = new_p;
    } else {
        Player_t *last = *players;
        while (last->next) last = last->next;
        last->next = new_p;
    }
}

void free_players(Player_t *players) {
    Player_t *cur = players;
    while (cur) {
        Player_t *next = cur->next;
        os->free(cur);
        cur = next;
    }
}