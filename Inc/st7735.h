/*
 * st7735.h
 *
 *  Created on: Oct 26, 2025
 *      Author: quang hoang
 */

#ifndef ST7735_H_
#define ST7735_H_
#include "stm32f4xx.h"
#include "stdint.h"

#define bsr (0x18UL)
#define bsr_a (*(volatile unsigned int *)(gpioa_base+bsr))
#define bsrb_r (*(volatile unsigned int *)(gpiob_base+0x18))
#define bsrc_r (*(volatile unsigned int *)(gpioc_base+0x18))
// gpio cau hnh cho DC RST CS //
#define lcd_dc_pin 9 // chan pa9 nhu 1 chan chon lenh hay du lieu
#define lcd_rst_pin 7 // pC7 nhu 1 chan reset
#define lcd_cs_pin 6 //  chan pb6 chip select


// ==== LCD kích thước chuẩn 1.8 inch ====
#define ST7735_WIDTH   128
#define ST7735_HEIGHT  128

// ==== Các lệnh cơ bản của ST7735 ====
#define ST7735_SWRESET  0x01 // reset phan mem
#define ST7735_SLPOUT   0x11 // thoat khoi che do ngu
#define ST7735_DISPON   0x29 // hien thi man hinh
#define ST7735_CASET    0x2A // thiet lap cot
#define ST7735_RASET    0x2B // thiet lap hang
#define ST7735_RAMWR    0x2C // ghi vao bo nho ram
#define ST7735_MADCTL   0x36 //  chon huong
#define ST7735_COLMOD   0x3A // chuyen sang che do mau sac

// ==== Màu RGB565 ====
#define COLOR_BLACK   0x0000
#define COLOR_BLUE    0x001F
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_CYAN    0x07FF
#define COLOR_MAGENTA 0xF81F
#define COLOR_YELLOW  0xFFE0
#define COLOR_WHITE   0xFFFF

// ==== Hàm giao tiếp cơ bản ====
void ST7735_Init(void);
void ST7735_SendCommand(uint8_t cmd);
void ST7735_SendData(uint8_t data);

// ==== Hàm đồ họa cơ bản ====
void delay_ms (uint32_t ms);
void ST7735_SetAddressWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);
void ST7735_DrawPixel(uint8_t x, uint8_t y, uint16_t color);
void ST7735_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);
void ST7735_FillScreen(uint16_t color);

// ==== Hàm hiển thị text (font cơ bản 5x7) ====
void ST7735_DrawChar(uint8_t x, uint8_t y, char c, uint16_t color, uint16_t bg);
void ST7735_DrawString(uint8_t x, uint8_t y, const char *str, uint16_t color, uint16_t bg);


#endif /* ST7735_H_ */
