#include "ST7735.h"
#include "main.h"
#include "stm32f4xx_ll_spi.h"

uint16_t framebuffer[ST7735_PIXELS];


void initialise_display(){
    LL_SPI_Enable(DISPLAY_SPI);
    ST7735_Init(framebuffer);
    ST7735_FillScreen(ST7735_RED);
    ST7735_Update();
}