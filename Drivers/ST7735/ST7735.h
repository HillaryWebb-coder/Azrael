#ifndef ST7735_H_
#define ST7735_H_

#include <stddef.h>
#include <stdint.h>

/* Panel size in pixels (portrait) */
#define ST7735_WIDTH     128
#define ST7735_HEIGHT    160

/* Some panels are shifted by a few pixels. If you see a strip of noise along
 * two edges, try 2 and 1 here. */
#define ST7735_X_OFFSET  0
#define ST7735_Y_OFFSET  0

/* Orientation and colour order. 0x00 = portrait, 0xC0 = rotated 180 degrees.
 * Add 0x08 if red and blue are swapped. */
#define ST7735_MADCTL    0x00

#define ST7735_PIXELS    (ST7735_WIDTH * ST7735_HEIGHT)

/* 16-bit RGB565 colours, for the drawing functions below */
#define ST7735_BLACK     0x0000
#define ST7735_WHITE     0xFFFF
#define ST7735_RED       0xF800
#define ST7735_GREEN     0x07E0
#define ST7735_BLUE      0x001F

/* The display wants the high byte of each pixel first, so pixels are stored
 * byte-swapped in the framebuffer. The drawing functions do this for you. Use
 * this macro only when writing to the framebuffer directly:
 *     framebuffer[y * ST7735_WIDTH + x] = ST7735_SWAP(ST7735_RED); */
#define ST7735_SWAP(color)  ((uint16_t)(((uint16_t)(color) << 8) | ((uint16_t)(color) >> 8)))

/* Start the display. You create the framebuffer, and it must stay valid:
 *     static uint16_t framebuffer[ST7735_PIXELS];
 * It is cleared to black. Call MX_GPIO_Init() and MX_SPI1_Init() first, and
 * call this before any other function here. */
void ST7735_Init(uint16_t *framebuffer);

/* These only change the framebuffer. Nothing is visible until ST7735_Update(). */
void ST7735_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void ST7735_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void ST7735_FillScreen(uint16_t color);

/* Send the whole framebuffer to the display */
void ST7735_Update(void);

/* You implement these three, in app/src/st7735_spi.c. The driver handles RST. */

/* Chip select pin. level 0 = pin low (display selected), 1 = pin high (released) */
void ST7735_CS_Write(uint8_t level);

/* Data/command pin. level 0 = pin low (command), 1 = pin high (data) */
void ST7735_DC_Write(uint8_t level);

/* Send len bytes from data, in order. It must not return until the last bit has
 * left the wire, because the driver changes DC and CS straight afterwards. */
void ST7735_SPI_Write(const uint8_t *data, size_t len);

void ST7735_BeginFrame();

#endif /* ST7735_H_ */
