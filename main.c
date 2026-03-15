#include <math.h>
#include "defines.h"
#include "functions.h"

/* Предвычисленные таблицы синусов и косинусов (фиксированная точка) */
fixed_t cos_fixed[ANGLE_MAX];
fixed_t sin_fixed[ANGLE_MAX];

/* Инициализация таблиц */
void init_trig_tables() {
    for (int i = 0; i < ANGLE_MAX; i++) {
        float rad = i * (2.0f * M_PI / ANGLE_MAX);
        cos_fixed[i] = FLOAT_TO_FIXED(cosf(rad));
        sin_fixed[i] = FLOAT_TO_FIXED(sinf(rad));
    }
}

struct exp_os *os;
Canvas canvas;

uint8_t need_take_screenshot = 0;

void set_take_screenshot(uint8_t k) {
    need_take_screenshot = 1;
}

int main(struct exp_os* _os) {
    os = _os;

    canvas = (Canvas){
        .data = os->fb,
        .width = DISPLAY_W,
        .height = DISPLAY_H
    };

    os->onKeyPress(BTN_BOOT, set_take_screenshot);

    uint8_t num_images;
    uint16_t* texture_data = load_textures("/sdcard/wolf32_textures.bin", &num_images);
    uint8_t *level = load_map("/sdcard/wolf32_map01.bin");


    init_trig_tables();

    Player_t* players = NULL;
    load_entity(level, &players);  // Загрущить сущностей с карты
    if(players == NULL) add_player(&players, FLOAT_TO_FIXED(2), FLOAT_TO_FIXED(2), 0, COLOR_DARK_RED);

    Player_t *main_player = players;

    while (1) {
        set_speed_btn(main_player);
        apply_speed(players, level);

        render_3D(level, players, texture_data);
        os->display();

        if(need_take_screenshot) {
            take_screen_shot();
            need_take_screenshot = 0;
        }
    }

    free_players(players);
    os->free(texture_data);
    os->free(level);

    return 0;
}