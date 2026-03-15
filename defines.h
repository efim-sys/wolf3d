#pragma once

#include <stdint.h>
#include "player.h"
#include "export.h"
#include "export_defines.h"
#include "fb_gfx.h"

#define DISPLAY_W 240
#define DISPLAY_H 280

/* Fixed-point type и базовые константы */
typedef int32_t fixed_t;
#define FIXED_ONE           65536       // 2^16
#define FIXED_HALF          32768       // 0.5 в Q16.16
#define INT_TO_FIXED(i)     ((fixed_t)((i) << 16))
#define FLOAT_TO_FIXED(f)   ((fixed_t)((f) * FIXED_ONE))
#define FIXED_TO_INT(f)     ((f) >> 16)
#define FIXED_MUL(a,b)      ((fixed_t)(((int64_t)(a) * (b)) >> 16))
#define FIXED_DIV(a,b)      ((fixed_t)((((int64_t)(a) << 16) / (b))))

/* Углы – дискретные, полный круг = ANGLE_MAX */
#define ANGLE_MAX           1024
#define ANGLE_MASK          (ANGLE_MAX - 1)

/* Поле зрения (π/2) в дискретных углах */
#define FOV_ANGLE           ANGLE_MAX / 4 

/* Модификатор высоты стен (200 пикс на расстоянии 1 м)*/
#define V_SCALE 200

/* Скорость движения (0.1 клетки/кадр) в fixed-point */
#define NORM_SPEED_FIXED    FLOAT_TO_FIXED(0.1)

/* Скорость поворота (1/64 оборота за кадр) */
#define D_TURN_SPEED        1024/64

/* Размер уровня */
#define LEVEL_W             32
#define LEVEL_H             32
#define cell(lvl, x, y)     lvl[(x) + (y) * LEVEL_W]

#define RECT_SIZE_2D        32

#undef M_PI
#define M_PI                3.14159265359f

/* Вспомогательные макросы */
#define min(a, b)           ((a) < (b) ? (a) : (b))
#define max(a, b)           ((a) > (b) ? (a) : (b))
#define constrain(amt, low, high) ((amt) < (low) ? (low) : ((amt) > (high) ? (high) : (amt)))
#define map(x, in_min, in_max, out_min, out_max) \
    (((in_max - in_min) != 0) ? ((x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min) : 0)


/* Точка пересечения луча в fixed-point */
typedef struct {
    fixed_t x, y;           // Координаты столкновения
    fixed_t dist;           // Расстояние до тсенки
    int8_t map_x, map_y;    // Стенка, в которую пришел луч
    int8_t side;            // Сторона (для shading)
} Intersection;

/* Идентификаторы стен */
enum Wall_id_t {
    WALL_EMPTY = 0,
    
    PLAYER_SPAWN = 130,
};

extern struct exp_os *os;
extern Canvas canvas;

/* Предвычисленные таблицы синусов и косинусов (фиксированная точка) */
extern fixed_t cos_fixed[ANGLE_MAX];
extern fixed_t sin_fixed[ANGLE_MAX];