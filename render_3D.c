#include "defines.h"
#include "functions.h"

extern uint16_t floor_color;
extern uint16_t ceiling_color;

void render_3D(const uint8_t *level, Player_t *players, const uint16_t* texture_data) {
    fill_rect(&canvas, 0, 0, canvas.width, canvas.height/2, ceiling_color);
    fill_rect(&canvas, 0, canvas.height/2, canvas.width, canvas.height/2, floor_color);

    Player_t *player = players; // Рендер от его лица

    Intersection isect;

    int half_width = canvas.width / 2;
    fixed_t step_angle = INT_TO_FIXED(FOV_ANGLE) / canvas.width;   // делений угла на пиксель экрана

    fixed_t depth_map[DISPLAY_W];

    for (int i = 0; i < canvas.width; i++) {
        uint16_t d_angle = i - (uint16_t) FIXED_TO_INT(half_width * step_angle);
        uint16_t angle = (player->angle + d_angle) & ANGLE_MASK;

        fixed_t nx = cos_fixed[angle];
        fixed_t ny = sin_fixed[angle];

        castRay(&isect, level, player->x, player->y, nx, ny);

        if(isect.dist == 0) isect.dist = FLOAT_TO_FIXED(0.001f);

        depth_map[i] = isect.dist;
        
        int half_height = canvas.height / 2;

        
        fixed_t line_height = FIXED_DIV(FIXED_ONE, isect.dist) * V_SCALE; // (1/dist) * V_SCALE
        line_height = FIXED_DIV(line_height, cos_fixed[d_angle & ANGLE_MASK]);

        int lh = FIXED_TO_INT(line_height);

        uint8_t wall_id = cell(level, isect.map_x, isect.map_y) - 1;

        // os->printf("wall_id = %d\n", wall_id);

        const uint16_t* texture = texture_data + 64*64*wall_id;

        const uint16_t* top_pixel;

        if(isect.side == 0) { // Горизонтальная стенка
            fixed_t fractional = isect.y & 0xfffful; // Дробная часть после точки
            top_pixel = texture + FIXED_TO_INT(fractional * 64);    // Адрес верхнего пикселя в нужном столбце
        }
        else {
            fixed_t fractional = isect.x & 0xfffful; // Дробная часть после точки
            texture += 64*64; // темные текстуры
            top_pixel = texture + FIXED_TO_INT(fractional * 64);    // Адрес верхнего пикселя в нужном столбце
        }

        for(int y = half_height-(lh / 2); y < half_height+(lh / 2); y++) {
            if(y >= 0 && y < canvas.height) {
                set_pixel(&canvas, i, y, 
                    top_pixel[map(y, half_height-(lh / 2), half_height+(lh / 2), 0, 64) * 64]
                );
            }
        }
        
        // constrain(lh, 1, canvas.height);
        // fast_vline(&canvas, i, half_height-(lh / 2), lh, (isect.side ? COLOR_DARK_GREEN : COLOR_GREEN));
    }
}
