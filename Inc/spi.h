/*
 * spi.h
 *
 *  Created on: Oct 26, 2025
 *      Author: quang hoang
 */

//#ifndef SPI_H_
//#define SPI_H_
 #ifndef SPI_H_
 #define SPI_H_
 #include "stm32f4xx.h"
 #include <stdint.h>
#define SPI1EN (1U<<12)
#define GPIOAEN (1U<<0)
#define GPIOBEN (1U<<1)
#define GPIOCEN (1U<<2)
#define SR_TXE (1U<<1)  // cho thay bo dem truyen dang trong
#define SR_RXNE (1U<<0) // cho thay bo dem nhan dang khong trong
#define SR_BSY (1U<<7) // cho thay giao tiep spi dang ban truyen du lieu
#define PERIPH_BASE (0x40000000UL) // dia chi base cua ngoai vi
#define ahb1periph_offset (0x00020000UL)
#define ahb1periph_base (PERIPH_BASE+ahb1periph_offset)

#define gpioa_offset (0x0000UL)
#define gpioa_base (ahb1periph_base+gpioa_offset)
#define gpioc_offset (0x0800UL)
#define gpioc_base (ahb1periph_base+gpioc_offset)
#define gpiob_offset (0x0400UL)
#define gpiob_base (ahb1periph_base+gpiob_offset)
#define rcc_offset (0x3800UL)
#define rcc_base (ahb1periph_base+rcc_offset)

#define ahb1en_r_offset (0x30UL)
#define apb2en_r_offset (0x44UL)
#define ahb1en_r (*(volatile unsigned int *) (rcc_base+ahb1en_r_offset))
#define apb2en_r (*(volatile unsigned int *) (rcc_base+apb2en_r_offset))
#define mode_r_offset (0x00UL)
#define gpio_mode_r (*(volatile unsigned int *)(gpioa_base+mode_r_offset))
#define gpioc_mode_r (*(volatile unsigned int *)(gpioc_base+mode_r_offset))
#define gpiob_mode_r (*(volatile unsigned int *)(gpiob_base+mode_r_offset))
#define idr_offset (0x10UL)
#define gpioc_idr (*(volatile unsigned int *)(gpioc_base+idr_offset)) // luu gia tri du lieu portc (0: nhan nut,1:ko nhan)
#define od_r_offset (0x14UL)
#define gpioa_od_r (*(volatile unsigned int *)(gpioa_base+od_r_offset))

#define AFR_offset (0x20UL)
#define AFR (*(volatile unsigned int *)(gpioa_base+AFR_offset))

#define spi_base (0x40013000UL)
#define cr1 (*(volatile unsigned int *)(spi_base+0x00UL))
#define status_r (*(volatile unsigned int *)(spi_base+0x08UL))
#define data_r (*(volatile unsigned int *)(spi_base+0x0CUL))
 void spi_gpio_init(void);
 void spi1_config(void);
 void spi1_transmit(uint8_t *data,uint32_t size);
 void spi1_receive(uint8_t *data,uint32_t size);
 void cs_enable(void);
 void cs_disable(void);
 #endif



//#endif /* SPI_H_ */
