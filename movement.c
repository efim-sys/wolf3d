#include "defines.h"

/* Чтение кнопок и джойстика */
void set_speed_btn(Player_t *player) {
    if (os->digitalRead(os->pin_num[JOY_UP])) player->vn = 1;
    else if (os->digitalRead(os->pin_num[JOY_DOWN])) player->vn = -1;

    if (os->digitalRead(os->pin_num[JOY_LEFT])) {
        if (os->digitalRead(os->pin_num[JOY_CENTER])) player->vb = 1;
        else player->va = 1;
    } else if (os->digitalRead(os->pin_num[JOY_RIGHT])) {
        if (os->digitalRead(os->pin_num[JOY_CENTER])) player->vb = -1;
        else player->va = -1;
    }
}

#define COLLISION_DIST FLOAT_TO_FIXED(0.2f)

void add_velocity(Player_t *player, int16_t angle_offset, const uint8_t* level) {
    // Вычисляем вектор скорости в фиксированной точке
    uint16_t angle = (player->angle + angle_offset) & ANGLE_MASK;
    fixed_t dx = FIXED_MUL(cos_fixed[angle], NORM_SPEED_FIXED);
    fixed_t dy = FIXED_MUL(sin_fixed[angle], NORM_SPEED_FIXED);

    fixed_t new_x = player->x;
    fixed_t new_y = player->y;

    // === Движение по оси X ===
    if (dx != 0) {
        int cur_cell_x = FIXED_TO_INT(player->x);
        int cur_cell_y = FIXED_TO_INT(player->y);
        int next_cell_x = cur_cell_x + (dx > 0 ? 1 : -1);

        fixed_t desired_x = player->x + dx;

        // Если в направлении движения есть стена, ограничиваем перемещение
        if (next_cell_x >= 0 && next_cell_x < LEVEL_W &&
            cur_cell_y >= 0 && cur_cell_y < LEVEL_H) {
            if (cell(level, next_cell_x, cur_cell_y) > 0) {
                if (dx > 0) {
                    // Движение вправо, стена справа
                    fixed_t limit = INT_TO_FIXED(next_cell_x) - COLLISION_DIST;
                    if (desired_x > limit) desired_x = limit;
                } else {
                    // Движение влево, стена слева
                    fixed_t limit = INT_TO_FIXED(next_cell_x + 1) + COLLISION_DIST;
                    if (desired_x < limit) desired_x = limit;
                }
            }
        }
        new_x = desired_x;
    }

    // === Движение по оси Y (с учётом обновлённой координаты X) ===
    if (dy != 0) {
        int cur_cell_x = FIXED_TO_INT(new_x);       // используем уже скорректированный X
        int cur_cell_y = FIXED_TO_INT(player->y);   // Y пока исходный
        int next_cell_y = cur_cell_y + (dy > 0 ? 1 : -1);

        fixed_t desired_y = player->y + dy;

        if (next_cell_y >= 0 && next_cell_y < LEVEL_H &&
            cur_cell_x >= 0 && cur_cell_x < LEVEL_W) {
            if (cell(level, cur_cell_x, next_cell_y) > 0) {
                if (dy > 0) {
                    // Движение вверх, стена сверху
                    fixed_t limit = INT_TO_FIXED(next_cell_y) - COLLISION_DIST;
                    if (desired_y > limit) desired_y = limit;
                } else {
                    // Движение вниз, стена снизу
                    fixed_t limit = INT_TO_FIXED(next_cell_y + 1) + COLLISION_DIST;
                    if (desired_y < limit) desired_y = limit;
                }
            }
        }
        new_y = desired_y;
    }

    // Финальная проверка: не оказались ли мы внутри стены (из-за округления или диагонального угла)
    int final_cell_x = FIXED_TO_INT(new_x);
    int final_cell_y = FIXED_TO_INT(new_y);
    if (final_cell_x >= 0 && final_cell_x < LEVEL_W &&
        final_cell_y >= 0 && final_cell_y < LEVEL_H) {
        if (cell(level, final_cell_x, final_cell_y) == 0) {
            player->x = new_x;
            player->y = new_y;
        }
        // Если клетка оказалась стеной — движение отменяется, координаты не меняются
    }
    // Если вышли за границы уровня — тоже не двигаемся (считаем, что там стена)
}

void apply_speed(Player_t *players, const uint8_t* level) {
    while (players) {
        if (players->vn != 0) {
            int16_t offset = (players->vn > 0) ? 0 : ANGLE_MAX / 2;   // 0° или 180°
            add_velocity(players, offset, level);
        }
        if (players->vb != 0) {
            int16_t offset = (players->vb < 0) ? ANGLE_MAX / 4 : -ANGLE_MAX / 4; // +90° или -90°
            add_velocity(players, offset, level);
        }

        if (players->va > 0) players->angle -= D_TURN_SPEED;
        else if (players->va < 0) players->angle += D_TURN_SPEED;
        players->angle &= ANGLE_MASK;

        players->vn = 0;
        players->va = 0;
        players->vb = 0;

        players = players->next;
    }
}
