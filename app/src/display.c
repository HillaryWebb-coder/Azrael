#include "ST7735.h"
#include "main.h"
#include "stm32f4xx_ll_spi.h"
#include <display.h>
#include <stdint.h>
#include "gameEngine.h"


uint16_t framebuffer[ST7735_PIXELS];

void initialise_display(){
    ST7735_Init(framebuffer);
    ST7735_FillScreen(ST7735_BLACK);

    struct vec triangle[4] = {
        {10, 10},
        {10, 100},
        {100, 100},
        {100, 10},
    };

    rotate_shape(triangle, 60, 4);
    fill_shape(triangle, 4, ST7735_BLUE);
    ST7735_BeginFrame();

    LL_DMA_EnableIT_TC(DMA2, LL_DMA_STREAM_2);
    LL_SPI_EnableDMAReq_TX(DISPLAY_SPI);
    while (!LL_SPI_IsEnabledDMAReq_TX(DISPLAY_SPI)) {}
    update_display();
}

void display_pixel(uint16_t x, uint16_t y, uint16_t color){
    ST7735_DrawPixel(x, y, color);
}


void update_display(){
    ST7735_DMA_Start(framebuffer);
}