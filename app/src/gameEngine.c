#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "ST7735.h"
#include "display.h"
#include "gameEngine.h"

void drawLine(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1,
              uint16_t color, uint8_t thickness) {
  /* Draw line based on Bresenham's Line Algorithm */

  int16_t dx = x1 - x0;
  int16_t dy = y1 - y0;

  int16_t steps = 0;
  if (abs(dx) > abs(dy)) {
    steps = abs(dx);
  } else {
    steps = abs(dy);
  }

  if (!steps) {
    display_pixel(x0, y0, color);
    return;
  }

  for (int i = 0; i <= steps; i++) {
    display_pixel(x0 + dx * i / steps, y0 + dy * i / steps, color);
  }
}

void draw_shape(struct vec *matrix, uint8_t edges) {
  for (uint8_t i = 0; i < edges; i++) {
    uint8_t next = ((i + 1) % edges);
    drawLine(matrix[i].x, matrix[i].y, matrix[next].x, matrix[next].y,
             ST7735_BLUE, 1);
  }
}

int edge(int ax, int ay, int bx, int by, int px, int py) {
  return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

void fill_shape(struct vec *matrix, uint8_t edges, uint16_t color) {
  if (edges < 3)
    return;

  // Smallest box that contains the shape
  int min_x = matrix[0].x, max_x = matrix[0].x;
  int min_y = matrix[0].y, max_y = matrix[0].y;
  for (uint8_t k = 1; k < edges; k++) {
    int x = matrix[k].x, y = matrix[k].y;
    if (x < min_x)
      min_x = x;
    if (x > max_x)
      max_x = x;
    if (y < min_y)
      min_y = y;
    if (y > max_y)
      max_y = y;
  }

  if (min_x < 0)
    min_x = 0;
  if (min_y < 0)
    min_y = 0;

  if (max_x >= ST7735_WIDTH)
    max_x = ST7735_WIDTH - 1;
  if (max_y >= ST7735_HEIGHT)
    max_y = ST7735_HEIGHT - 1;

  for (int j = min_y; j <= max_y; j++) {
    for (int i = min_x; i <= max_x; i++) {
      uint8_t has_pos = 0, has_neg = 0;

      for (uint8_t k = 0; k < edges; k++) {
        uint8_t next = (k + 1) % edges;
        int val = edge(matrix[k].x, matrix[k].y, matrix[next].x, matrix[next].y,
                       i, j);
        if (val > 0)
          has_pos = 1;
        if (val < 0)
          has_neg = 1;
        if (has_pos && has_neg)
          break; // different sides, so outside
      }

      if (!(has_pos && has_neg))
        display_pixel(i, j, color);
    }
  }
}

void rotate_shape(struct vec *matrix, float degrees, uint8_t edges) {
  if (edges == 0)
    return;

  float rad = degrees * 3.14159265f / 180.0f;
  float c = cosf(rad);
  float s = sinf(rad);

  // Centre of the shape: the average of its points
  float cx = 0, cy = 0;
  for (uint8_t i = 0; i < edges; i++) {
    cx += matrix[i].x;
    cy += matrix[i].y;
  }
  cx /= edges;
  cy /= edges;

  for (uint8_t i = 0; i < edges; i++) {
    float x = matrix[i].x - cx;
    float y = matrix[i].y - cy;

    matrix[i].x = lroundf(cx + x * c - y * s);
    matrix[i].y = lroundf(cy + x * s + y * c);
  }
}

void translate_x(struct vec *matrix, int16_t amount, uint8_t edges){
    for(uint8_t i = 0; i < edges; i++){
        matrix[i].x += edges;
    }
}

void translate_y(struct vec *matrix, int16_t amount, uint8_t edges){
    for (uint8_t i = 0; i < edges; i++){
        matrix[i].y += edges;
    }
}