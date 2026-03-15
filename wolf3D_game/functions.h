#pragma once

#include "defines.h"

// from load.c

uint16_t* load_textures(const char* filename, uint8_t *num_images);
uint8_t* load_map(const char* filename);
void load_entity(uint8_t *level, Player_t** players);
void take_screen_shot();

// Из render_3D.c

void render_3D(const uint8_t *level, Player_t *players, const uint16_t* texture_data);

// Из movement.c

void set_speed_btn(Player_t *player);
void add_velocity(Player_t *player, int16_t angle_offset, const uint8_t* level);
void apply_speed(Player_t *players, const uint8_t* level);

// Из cast_ray.c

/* DDA для Q16.16 */
void castRay(Intersection *isect, const uint8_t *level, fixed_t x0, fixed_t y0, fixed_t nx, fixed_t ny);

// Из render_2D.c

/* Полная отрисовка 2D‑сцены */
void render_2D(const uint8_t *level, const Player_t *players);