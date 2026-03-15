#include "defines.h"

/* DDA для Q16.16 */
void castRay(Intersection *isect, const uint8_t *level,
             fixed_t x0, fixed_t y0, fixed_t nx, fixed_t ny) {
    int map_x = FIXED_TO_INT(x0);  // floor()
    int map_y = FIXED_TO_INT(y0);

    int step_x = (nx > 0) ? 1 : -1;
    int step_y = (ny > 0) ? 1 : -1;

    fixed_t delta_dist_x, delta_dist_y;

    if (nx == 0) delta_dist_x = 0x7FFFFFFF;   // + бесконечность
    else delta_dist_x = FIXED_DIV(FIXED_ONE, abs(nx));   // 1/|nx|

    if (ny == 0) delta_dist_y = 0x7FFFFFFF;
    else delta_dist_y = FIXED_DIV(FIXED_ONE, abs(ny));   // 1/|ny|

    fixed_t side_dist_x, side_dist_y;

    if (nx < 0) {
        side_dist_x = FIXED_MUL(x0 - INT_TO_FIXED(map_x), delta_dist_x);
    } else {
        side_dist_x = FIXED_MUL(INT_TO_FIXED(map_x + 1) - x0, delta_dist_x);
    }

    if (ny < 0) {
        side_dist_y = FIXED_MUL(y0 - INT_TO_FIXED(map_y), delta_dist_y);
    } else {
        side_dist_y = FIXED_MUL(INT_TO_FIXED(map_y + 1) - y0, delta_dist_y);
    }

    int hit = 0;
    int8_t side = 0;       // 0 - hстена, 1 - vстена
    int max_depth = 50;

    while (!hit && max_depth--) {
        if (side_dist_x < side_dist_y) {
            side_dist_x += delta_dist_x;
            map_x += step_x;
            side = 0;
        } else {
            side_dist_y += delta_dist_y;
            map_y += step_y;
            side = 1;
        }

        if (map_x < 0 || map_x >= LEVEL_W || map_y < 0 || map_y >= LEVEL_H) break;
        if (cell(level, map_x, map_y) > 0) hit = 1;
    }

    fixed_t distance = (side == 0) ? (side_dist_x - delta_dist_x)
                                   : (side_dist_y - delta_dist_y);

    isect->x = x0 + FIXED_MUL(nx, distance);
    isect->y = y0 + FIXED_MUL(ny, distance);
    isect->dist = distance;
    isect->map_x = map_x;
    isect->map_y = map_y;
    isect->side = side;
}
