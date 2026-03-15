#pragma once
#include <stdint.h>

// Тип для фиксированной точки 16.16
typedef int32_t fixed_t;

typedef struct _Player_t {
    fixed_t x, y;          // координаты в (Q16.16)
    int8_t vn, vb, va;     // скорости: нормаль, бинормаль, поворот
    uint16_t angle;        // дискретный угол (0 ... ANGLE_MAX-1)
    uint16_t color;
    struct _Player_t *next;
} Player_t;

Player_t* create_player(fixed_t x, fixed_t y, uint16_t angle, uint16_t color);
void add_player(Player_t **players, fixed_t x, fixed_t y, uint16_t angle, uint16_t color);
void free_players(Player_t *players);