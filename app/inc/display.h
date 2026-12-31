#ifndef __DISPLAY_H_
#define __DISPLAY_H_

#include "ST7735.h"
#include "stm32f4xx.h"

// extern uint16_t framebuffer[ST7735_PIXELS];

void initialise_display();
void ST7735_DMA_Start(const uint16_t *fb);
void display_pixel(uint16_t x, uint16_t y, uint16_t color);
void update_display();

#endif