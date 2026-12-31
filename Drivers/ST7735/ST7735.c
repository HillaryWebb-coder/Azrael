#include "ST7735.h"
#include "main.h"

/* Commands */
#define CMD_SWRESET  0x01
#define CMD_SLPOUT   0x11
#define CMD_DISPON   0x29
#define CMD_CASET    0x2A
#define CMD_RASET    0x2B
#define CMD_RAMWR    0x2C
#define CMD_MADCTL   0x36
#define CMD_COLMOD   0x3A

static uint16_t *fb; /* supplied by the caller in ST7735_Init() */

static void select_display(void)
{
    ST7735_CS_Write(0);
}

static void deselect_display(void)
{
    ST7735_CS_Write(1);
}

static void write_command(uint8_t cmd)
{
    ST7735_DC_Write(0);
    ST7735_SPI_Write(&cmd, 1);
}

static void write_data(const uint8_t *data, size_t len)
{
    ST7735_DC_Write(1);
    ST7735_SPI_Write(data, len);
}

/* Choose the area that the following pixels fill (corners are inclusive) */
static void set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    x0 += ST7735_X_OFFSET;
    x1 += ST7735_X_OFFSET;
    y0 += ST7735_Y_OFFSET;
    y1 += ST7735_Y_OFFSET;

    const uint8_t columns[] = { x0 >> 8, x0 & 0xFF, x1 >> 8, x1 & 0xFF };
    const uint8_t rows[]    = { y0 >> 8, y0 & 0xFF, y1 >> 8, y1 & 0xFF };

    write_command(CMD_CASET);
    write_data(columns, sizeof(columns));
    write_command(CMD_RASET);
    write_data(rows, sizeof(rows));
    write_command(CMD_RAMWR);
}

void ST7735_Init(uint16_t *framebuffer)
{
    fb = framebuffer;

    const uint8_t pixel_format = 0x05; /* 16 bits per pixel */
    const uint8_t madctl = ST7735_MADCTL;

    /* Hardware reset */
    deselect_display();
    LL_GPIO_ResetOutputPin(DISP_RST_GPIO_Port, DISP_RST_Pin);
    LL_mDelay(10);
    LL_GPIO_SetOutputPin(DISP_RST_GPIO_Port, DISP_RST_Pin);
    LL_mDelay(120);

    select_display();
    write_command(CMD_SWRESET);
    LL_mDelay(150);
    write_command(CMD_SLPOUT);
    LL_mDelay(120);
    write_command(CMD_COLMOD);
    write_data(&pixel_format, 1);
    write_command(CMD_MADCTL);
    write_data(&madctl, 1);
    deselect_display();

    /* Clear the random power-on contents before turning the display on */
    ST7735_FillScreen(ST7735_BLACK);
    ST7735_Update();

    select_display();
    write_command(CMD_DISPON);
    deselect_display();
}

void ST7735_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT || w == 0 || h == 0) { return; }

    /* Clip to the screen */
    if (w > ST7735_WIDTH - x)  { w = ST7735_WIDTH - x; }
    if (h > ST7735_HEIGHT - y) { h = ST7735_HEIGHT - y; }

    const uint16_t pixel = ST7735_SWAP(color);
    for (uint32_t row = y; row < (uint32_t)y + h; row++) {
        for (uint32_t col = x; col < (uint32_t)x + w; col++) {
            fb[row * ST7735_WIDTH + col] = pixel;
        }
    }
}

void ST7735_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    ST7735_FillRect(x, y, 1, 1, color);
}

void ST7735_FillScreen(uint16_t color)
{
    ST7735_FillRect(0, 0, ST7735_WIDTH, ST7735_HEIGHT, color);
}

void ST7735_Update(void)
{
    void ST7735_BeginFrame(void);
    write_data((const uint8_t *)fb, ST7735_PIXELS * sizeof(fb[0]));
    deselect_display();
}

void ST7735_BeginFrame(void)
{
    select_display();
    set_window(0, 0, ST7735_WIDTH - 1, ST7735_HEIGHT - 1);
    ST7735_DC_Write(1);
}
