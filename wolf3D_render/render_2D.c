#include "render.h"
#include "export.h"
#include "player.h"
#include "fb_gfx.h"

#include "defines.h"

/* Отрисовка сетки уровня (2D‑вид) */
void draw_grid_2D(const uint8_t* level) {
    for (int y = 0; y < LEVEL_H; y++) {
        for (int x = 0; x < LEVEL_W; x++) {
            uint8_t wall_id = cell(level, x, y);
            int sx = x * RECT_SIZE_2D;  // Координаты на экране
            int sy = y * RECT_SIZE_2D;
            switch (wall_id) {
                case WALL_EMPTY:
                    draw_rect(&canvas, sx, sy, RECT_SIZE_2D, RECT_SIZE_2D, COLOR_GRAY);
                    break;
                default:
                    fill_rect(&canvas, sx, sy, RECT_SIZE_2D, RECT_SIZE_2D, COLOR_RED);
                    break;
            }
        }
    }
}

/* Отрисовка игрока и лучей */
void draw_player_2D(const Player_t *player, const uint8_t* level) {
    int px = FIXED_TO_INT(player->x * RECT_SIZE_2D);
    int py = FIXED_TO_INT(player->y * RECT_SIZE_2D);
    fill_circle(&canvas, px, py, 5, player->color);

    Intersection isect;
    int half_width = canvas.width / 2;
    fixed_t step_angle = INT_TO_FIXED(FOV_ANGLE) / canvas.width;   // в fixed_t

    for (int i = 0; i < canvas.width; i++) {
        uint16_t angle = (player->angle +
                         (uint16_t)FIXED_TO_INT((i - half_width) * step_angle)) & ANGLE_MASK;

        fixed_t nx = cos_fixed[angle];
        fixed_t ny = sin_fixed[angle];

        castRay(&isect, level, player->x, player->y, nx, ny);

        int ix = FIXED_TO_INT(isect.x * RECT_SIZE_2D);
        int iy = FIXED_TO_INT(isect.y * RECT_SIZE_2D);
        draw_line(&canvas, px, py, ix, iy, player->color);
    }
}

/* Полная отрисовка 2D‑сцены */
void render_2D(const uint8_t *level, const Player_t *players) {
    fill(&canvas, COLOR_BLACK);
    draw_grid_2D(level);

    const Player_t *p = players;
    while (p) {
        draw_player_2D(p, level);
        p = p->next;
    }
}