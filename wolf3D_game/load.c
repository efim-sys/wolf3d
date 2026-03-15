#include "defines.h"
#include <string.h>

uint16_t floor_color = COLOR_BLACK;
uint16_t ceiling_color = COLOR_BLACK;

uint16_t* load_textures(const char* filename, uint8_t *num_images) {
    FILE* file = os->fopen(filename, "rb");

    os->printf("images.bin = %p\n", file);

    *num_images = 0;

    os->fread(num_images, 1, 1, file);

    os->printf("%hu images in file\n", *num_images);

    uint32_t data_size = *num_images*64*64*sizeof(uint16_t);

    uint16_t *texture_data = os->ps_malloc(data_size);

    os->printf("texture_data = %p\n", texture_data);

    uint32_t bytes_read = os->fread(texture_data, sizeof(char), data_size, file);

    os->fclose(file);

    return texture_data;
}

uint8_t* load_map(const char* filename) {
    uint8_t *level = os->ps_malloc(1024);

    FILE* file = os->fopen(filename, "rb");
    os->fread(&ceiling_color, sizeof(uint16_t), 1, file);
    os->fread(&floor_color, sizeof(uint16_t), 1, file);

    os->fread(level, sizeof(char), 1024, file);
    os->fclose(file);

    return level;
}

void load_entity(uint8_t *level, Player_t** players) {
    for(int y = 0; y < LEVEL_H; y++) {
        for(int x = 0; x < LEVEL_W; x++) {
            switch(cell(level, x, y)) {
                case PLAYER_SPAWN:
                    add_player(players, INT_TO_FIXED(x), INT_TO_FIXED(y), 0, COLOR_RED);
                    cell(level, x, y) = 0;
                    break;
                default:
                    break;
            }
        }
    }
}

int screenshot_count = 0;

void take_screen_shot() {
    const uint8_t bmp_header[] = {
        0x42, 0x4d, 0x42, 0x1a, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x00,
        0x00, 0x00, 0x28, 0x00, 0x00, 0x00, 0xf0, 0x00, 0x00, 0x00, 0x18, 0x01,
        0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x1a,
        0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xf8, 0x00, 0x00, 0xe0, 0x07,
        0x00, 0x00, 0x1f, 0x00, 0x00, 0x00
    };  // BMP 240*280 rgb565

    char filename[64] = "/sdcard/wolf3d_screenshot@@@.bmp";

    char* p = strchr(filename, '@');

    *(p++) = '0' + ((screenshot_count/100) % 10);
    *(p++) = '0' + ((screenshot_count/10 ) % 10);
    *(p++) = '0' + ((screenshot_count/1  ) % 10);

    screenshot_count++;
 
    FILE* bmp_file = os->fopen(filename, "wb");

    // os->printf("Opened file: %s; at %p\n", filename, bmp_file);

    os->fwrite(bmp_header, sizeof(uint8_t), sizeof(bmp_header), bmp_file);
    for(int32_t i = canvas.height * canvas.width -1 ; i >= 0; i--) {
        uint16_t pixel = ntohs(canvas.data[i]);

        os->fwrite(&pixel, sizeof(uint16_t), 1, bmp_file);
    }
    // os->fwrite(canvas.data, sizeof(uint16_t), canvas.width*canvas.height, bmp_file);

    os->fclose(bmp_file);
}