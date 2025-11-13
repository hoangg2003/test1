#include "spi.h"
#include<stdint.h>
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
#define gpiob_od_r (*(volatile unsigned int *)(gpiob_base+0x14))
#define AFR_offset (0x20UL)
#define AFR (*(volatile unsigned int *)(gpioa_base+AFR_offset))

#define spi_base (0x40013000UL)
#define cr1 (*(volatile unsigned int *)(spi_base+0x00UL))
#define status_r (*(volatile unsigned int *)(spi_base+0x08UL))
#define data_r (*(volatile unsigned int *)(spi_base+0x0CUL))

#define bsrb_r (*(volatile unsigned int *)(gpiob_base+0x18))

#define bsrc_r (*(volatile unsigned int *)(gpioc_base+0x18))

#define bsr (0x18UL)
#define bsr_a (*(volatile unsigned int *)(gpioa_base+bsr))

#define rcc_apb2_rsts (*(volatile unsigned int *)(rcc_base+0x24))
void spi_gpio_init(void){
	ahb1en_r |=GPIOAEN; // cap xung clock cho gpioA
	ahb1en_r |=GPIOBEN; // cap xung clock cho gpioB
	ahb1en_r |=GPIOCEN;

    gpio_mode_r &=~(1U<<10);
    gpio_mode_r |=(1U<<11); /* pa5 chon che do af */

    gpio_mode_r &=~(1U<<12);
    gpio_mode_r |=(1U<<13);  /* pa6 chon che do af */

    gpio_mode_r &=~(1U<<14);
    gpio_mode_r |=(1U<<15); /* pa7 chon che do af */

    gpiob_mode_r &=~(3U<<(6*2));
    gpiob_mode_r |=(1U<<(6*2)); /*pb6 la output*/

    gpioc_mode_r &=~(3U<<(7*2));
    gpioc_mode_r |=(1U<<(7*2)); /* pc7 la output */

    gpio_mode_r &=~(3U<< (9*2));
    gpio_mode_r |=(1U<<(9*2)); /* pa9 la output */

    // Optional: PB10 (LED-) as output
        gpiob_mode_r &= ~(3U<<(10*2));
        gpiob_mode_r |=  (1U<<(10*2));
        bsrb_r = (1<<10); // default LED- high (off if active low)


/* set cac pa5,6,7 sang che do AF5 tuong ung spi1 */
    AFR |=(1U<<20);
    AFR &=~(1U<<21);
    AFR |=(1U<<22);
    AFR &=~(1U<<23);
    /* pa5 tuong ung chan clock trong spi1*/

    /* AFR |=(1U<<24);
    AFR &=~(1U<<25);
    AFR |=(1U<<26);
    AFR &=~(1U<<27); */

    AFR |=(1U<<28);
    AFR &=~(1U<<29);
    AFR |=(1U<<30);
    AFR &=~(1U<<31);

    /* bsr_a =(1U<<9); // pa9 =1 chon du lieu
    bsrb_r=(1U<<6); // pb6=1  chan chon chip
    bsrc_r=(1U<<7); // pc7=1  chan reset */
}
void spi1_config(void){
	apb2en_r |=SPI1EN;
	// rcc_apb2_rsts |=(1U<<12);
	// rcc_apb2_rsts &=~(1U<<12);
	// cr1=0;
/* set clock pclk/16 */
cr1 |=(1U<<3);
cr1 &=~(1U<<10); // cho phep fullduplex
cr1 &=~(1U<<11); // 8-bit
cr1 &=~(1U<<7); // msb first
cr1 |=(1U<<8)|(1U<<9); // software nss
cr1 &=~(1U<<0);
cr1 &=~(1U<<1);
cr1 |=(1U<<2); // master
cr1 |=(1U<<6); // bat spi
}
void spi1_transmit(uint8_t *data,uint32_t size)
{
   uint32_t i=0;
   uint32_t temp;
   while(i<size)
   {
       /*Wait until TXE is set*/
       while(!(status_r & (SR_TXE))){}
       /*Write the data to the data register*/
       data_r = data[i];
       i++;
   }
   /*Wait until TXE is set*/
   while(!(status_r & (SR_TXE))){}
   /*Wait for BUSY flag to reset*/
   while((status_r & (SR_BSY))){}
   /*Clear OVR flag*/
   temp= data_r;
   temp= status_r;
}
void spi1_receive(uint8_t *data,uint32_t size)
 {
    while(size)
    {
        /*Send dummy data*/
        data_r =0;
        /*Wait for RXNE flag to be set*/
        while(!(status_r & (SR_RXNE))){}
        /*Read data from data register*/
        *data++ = (data_r);
        size--;
    }
 }
/*chon slave */
void cs_enable (void){
	gpiob_od_r &=~(1U<<6);
}
/* huy chon slave */
void cs_disable (void){
	gpiob_od_r |=(1U<<6);
}


