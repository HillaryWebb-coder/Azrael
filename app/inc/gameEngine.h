#ifndef __GAME_ENGINE_
#define __GAME_ENGINE_

#include "stm32f4xx.h"


struct vec {
    int16_t x;
    int16_t y;
    // uint8_t 10;
};


void drawLine(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint16_t color, uint8_t thickness);
void draw_shape(struct vec *matrix, uint8_t edges);
void fill_shape(struct vec *matrix, uint8_t edges, uint16_t color);
void rotate_shape(struct vec * matrix, float degrees, uint8_t edges);
void translate_x(struct vec *matrix, int16_t amount, uint8_t edges);
void translate_y(struct vec *matrix, int16_t amount, uint8_t edges);

#endif