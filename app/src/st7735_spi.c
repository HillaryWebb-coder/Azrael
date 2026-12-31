#include "main.h"
#include "display.h"
#include "ST7735.h"
#include "stm32f411xe.h"
#include "stm32f4xx_ll_dma.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_spi.h"
#include <stddef.h>
#include <stdint.h>

void ST7735_CS_Write(uint8_t level)
{
    if(level){
        LL_GPIO_SetOutputPin(DISP_CS_GPIO_Port, DISP_CS_Pin);
    } else {
        LL_GPIO_ResetOutputPin(DISP_CS_GPIO_Port, DISP_CS_Pin);
    }
}

void ST7735_DC_Write(uint8_t level)
{
    if(level){
        LL_GPIO_SetOutputPin(DISP_DC_GPIO_Port, DISP_DC_Pin);
    } else {
        LL_GPIO_ResetOutputPin(DISP_DC_GPIO_Port, DISP_DC_Pin);
    }
}

void ST7735_SPI_Write(const uint8_t *data, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        while (!LL_SPI_IsActiveFlag_TXE(DISPLAY_SPI)) {}
        LL_SPI_TransmitData8(DISPLAY_SPI, data[i]);
    }

    while (!LL_SPI_IsActiveFlag_TXE(DISPLAY_SPI)) {}
    while (LL_SPI_IsActiveFlag_BSY(DISPLAY_SPI)) {}
}

void ST7735_DMA_Start(const uint16_t *fb){    
    LL_DMA_SetMemoryAddress(DMA2, LL_DMA_STREAM_2, (uint32_t)fb);
    LL_DMA_SetPeriphAddress(DMA2, LL_DMA_STREAM_2, LL_SPI_DMA_GetRegAddr(SPI1));
    LL_DMA_SetDataLength(DMA2, LL_DMA_STREAM_2, ST7735_PIXELS * 2);
    LL_DMA_EnableStream(DMA2, LL_DMA_STREAM_2);
}
