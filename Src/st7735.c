/*
 * st7735.c
 *
 *  Created on: Oct 26, 2025
 *      Author: quang hoang
 */
#include "st7735_font.h"
#include "st7735.h"
#include "spi.h"
#include "stdint.h"
#define bsr (0x18UL)
#define bsr_a (*(volatile unsigned int *)(gpioa_base+bsr))
#define bsrb_r (*(volatile unsigned int *)(gpiob_base+0x18))
#define bsrc_r (*(volatile unsigned int *)(gpioc_base+0x18))
// gpio cau hnh cho DC RST CS /p/
#define lcd_dc_pin (1U<<9) // chan pa9 nhu 1 chan chon lenh hay du lieu
#define lcd_rst_pin (1U<<7) // pC7 nhu 1 chan reset
#define lcd_cs_pin (1U<<6) //  chan pb6 chip select

 void delay_ms (uint32_t ms){
	for(uint32_t i=0;i<ms*16000;i++){}
}
//==== gui lenh
void ST7735_SendCommand(uint8_t cmd){
	cs_enable();
	// bsr_a |=(1U<<(lcd_dc_pin+16)); // dc=0 gui lenh
	gpioa_od_r &=~lcd_dc_pin;
	spi1_transmit(&cmd,1);
	cs_disable();
}
void ST7735_SendData(uint8_t data){
	cs_enable();
	// bsr_a |=(1U<<lcd_dc_pin);
	gpioa_od_r |=lcd_dc_pin;
	spi1_transmit(&data,1);
	cs_disable();
}
// gui du lieu 16bit
 void st7735_senddata16(uint16_t data){
	 uint8_t bytes[2]={data>>8,data & 0xFF};
	cs_enable();
	bsr_a =(1U<<lcd_dc_pin);
	spi1_transmit(bytes,2);
	cs_disable();
}
 void ST7735_SetAddressWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1){
	 const uint8_t xoff=2;
	 const uint8_t yoff=3;
	 ST7735_SendCommand(ST7735_CASET);
	 ST7735_SendData(0x00);
	 ST7735_SendData(x0+xoff);
	 ST7735_SendData(0x00);
	 ST7735_SendData(x1+xoff);
	 ST7735_SendCommand(ST7735_RASET);
	 ST7735_SendData(0x00);
	 ST7735_SendData(y0+yoff);
	 ST7735_SendData(0x00);
	 ST7735_SendData(y1+yoff);
	 ST7735_SendCommand(ST7735_RAMWR);
 };
 void ST7735_DrawPixel(uint8_t x, uint8_t y, uint16_t color){
	 if((x>=ST7735_WIDTH )|| (y>=ST7735_HEIGHT)) return;
	 cs_enable();
	 ST7735_SetAddressWindow(x,y,x,y);
	 st7735_senddata16(color);
	 cs_disable();
 };
 void ST7735_Init(void)
 {
	 cs_enable();
     /* ahb1en_r |= (1U << 0)| (1U<<1) | (1U<<2);
// Bật clock GPIOA,B,C

     // Cấu hình 3 pin là output
     gpio_mode_r |= (1U << (lcd_dc_pin* 2)) ;
    		 //  (1 << (lcd_rst_pin* 2)) | (1 << (lcd_cs_pin * 2));
       gpiob_mode_r &=~(3U<<(lcd_cs_pin*2));
         gpiob_mode_r |=(1U<<(lcd_cs_pin*2));
         // pb6 la output

         // gpioc_mode_r &=~(3U<<(lcd_rst_pin*2));
         gpioc_mode_r |=(1U<<(lcd_rst_pin*2));
          pc7 la output */
     // Reset LCD vật lý
     bsrc_r = (1U << (lcd_rst_pin + 16)); // RST = 0
     delay_ms(100);
     bsrc_r = (1U << lcd_rst_pin);        // RST = 1
     delay_ms(120);

     // Gửi chuỗi lệnh khởi tạo
     ST7735_SendCommand(ST7735_SWRESET);
     delay_ms(150);
     ST7735_SendCommand(ST7735_SLPOUT);
     delay_ms(500);
     // ---- Frame Rate Control ----
         ST7735_SendCommand(0xB1);
         ST7735_SendData(0x01);
         ST7735_SendData(0x2C);
         ST7735_SendData(0x2D);

         ST7735_SendCommand(0xB2);
         ST7735_SendData(0x01);
         ST7735_SendData(0x2C);
         ST7735_SendData(0x2D);

         ST7735_SendCommand(0xB3);
         ST7735_SendData(0x01);
         ST7735_SendData(0x2C);
         ST7735_SendData(0x2D);
         ST7735_SendData(0x01);
         ST7735_SendData(0x2C);
         ST7735_SendData(0x2D);

         // ---- Inversion Control ----
         ST7735_SendCommand(0xB4);
         ST7735_SendData(0x07);

         // ---- Power Sequence ----
         ST7735_SendCommand(0xC0);
         ST7735_SendData(0xA2);
         ST7735_SendData(0x02);
         ST7735_SendData(0x84);

         ST7735_SendCommand(0xC1);
         ST7735_SendData(0xC5);

         ST7735_SendCommand(0xC2);
         ST7735_SendData(0x0A);
         ST7735_SendData(0x00);

         ST7735_SendCommand(0xC3);
         ST7735_SendData(0x8A);
         ST7735_SendData(0x2A);

         ST7735_SendCommand(0xC4);
         ST7735_SendData(0x8A);
         ST7735_SendData(0xEE);

         ST7735_SendCommand(0xC5); // VCOM
         ST7735_SendData(0x0E);


     ST7735_SendCommand(ST7735_COLMOD);
     ST7735_SendData(0x05); // 16-bit/pixel
     delay_ms(10);
     ST7735_SendCommand(ST7735_MADCTL);
     ST7735_SendData(0xC8); // Hướng hiển thị

     // ---- Gamma Sequence ----
         ST7735_SendCommand(0xE0); // Positive Gamma
         ST7735_SendData(0x02);
         ST7735_SendData(0x1C);
         ST7735_SendData(0x07);
         ST7735_SendData(0x12);
         ST7735_SendData(0x37);
         ST7735_SendData(0x32);
         ST7735_SendData(0x29);
         ST7735_SendData(0x2D);
         ST7735_SendData(0x29);
         ST7735_SendData(0x25);
         ST7735_SendData(0x2B);
         ST7735_SendData(0x39);
         ST7735_SendData(0x00);
         ST7735_SendData(0x01);
         ST7735_SendData(0x03);
         ST7735_SendData(0x10);

         ST7735_SendCommand(0xE1); // Negative Gamma
         ST7735_SendData(0x03);
         ST7735_SendData(0x1D);
         ST7735_SendData(0x07);
         ST7735_SendData(0x06);
         ST7735_SendData(0x2E);
         ST7735_SendData(0x2C);
         ST7735_SendData(0x29);
         ST7735_SendData(0x2D);
         ST7735_SendData(0x2E);
         ST7735_SendData(0x2E);
         ST7735_SendData(0x37);
         ST7735_SendData(0x3F);
         ST7735_SendData(0x00);
         ST7735_SendData(0x00);
         ST7735_SendData(0x02);
         ST7735_SendData(0x10);


     ST7735_SendCommand(ST7735_DISPON);
     delay_ms(100);
     ST7735_FillScreen(COLOR_BLACK);
     cs_disable();
 }
 void ST7735_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color)
 {
     // Giới hạn vùng vẽ
     if ((x >= 128) || (y >= 128)) return;
     if ((x + w - 1) >= 128) w = 128 - x;
     if ((y + h - 1) >= 128) h = 128 - y;
cs_enable();
     ST7735_SetAddressWindow(x, y, x + w - 1, y + h - 1);

     // Mỗi pixel = 2 byte màu (MSB, LSB)
     uint8_t hi = color >> 8;
     uint8_t lo = color & 0xFF;

     for (uint32_t i = 0; i < (uint32_t)w * h; i++)
     {
         ST7735_SendData(hi);
         ST7735_SendData(lo);
     }
     cs_disable();
 }
 void ST7735_FillScreen(uint16_t color)
 {
     ST7735_FillRect(0, 0, 128, 128, color);
 }
 void ST7735_DrawChar(uint8_t x, uint8_t y, char ch, uint16_t color, uint16_t bg)
 {
     if (ch < 0x20 || ch > 0x7F) ch = '?';  // ký tự ngoài bảng

     const uint8_t *bitmap = font5x7[ch - 0x20];

     for (uint8_t col = 0; col < 5; col++)
     {
         uint8_t line = bitmap[col];
         for (uint8_t row = 0; row < 8; row++)
         {
             if (line & 0x01)
                 ST7735_DrawPixel(x + col, y + row, color);
             else
                 ST7735_DrawPixel(x + col, y + row, bg);
             line >>= 1;
         }
     }

     // khoảng trắng giữa ký tự
     for (uint8_t row = 0; row < 8; row++)
         ST7735_DrawPixel(x + 5, y + row, bg);
 }
 void ST7735_DrawString(uint8_t x, uint8_t y, const char *str, uint16_t color, uint16_t bg)
 {
     while (*str)
     {
         ST7735_DrawChar(x, y, *str, color, bg);
         x += 6; // mỗi ký tự rộng 6 pixel (5 + 1 khoảng trắng)
         str++;
         if (x + 6 > 128) { // nếu hết hàng thì xuống dòng
             x = 0;
             y += 8;
         }
     }
 }
