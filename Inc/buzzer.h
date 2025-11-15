/*
 * buzzer.h
 *
 *  Created on: Nov 14, 2025
 *      Author: quang hoang
 */

#ifndef BUZZER_H_
#define BUZZER_H_
#include <stdint.h>

/* RCC */
#define RCC_BASE            0x40023800U
#define RCC_AHB1ENR         (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR         (*(volatile uint32_t *)(RCC_BASE + 0x40))

/* GPIOC */
#define GPIOC_BASE          0x40020800U
#define GPIOC_MODER         (*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_AFRH          (*(volatile uint32_t *)(GPIOC_BASE + 0x24))

/* TIM3 */
#define TIM3_BASE           0x40000400U
#define TIM3_CR1            (*(volatile uint32_t*)(TIM3_BASE + 0x00))
#define TIM3_PSC            (*(volatile uint32_t *)(TIM3_BASE + 0x28))
#define TIM3_ARR            (*(volatile uint32_t *)(TIM3_BASE + 0x2C))
#define TIM3_CCR4           (*(volatile uint32_t *)(TIM3_BASE + 0x40))
#define TIM3_CCMR2          (*(volatile uint32_t *)(TIM3_BASE + 0x1C))
#define TIM3_CCER           (*(volatile uint32_t *)(TIM3_BASE + 0x20))

/* PIN Buzzer: PC9 */
#define BUZZER_PIN 9

typedef struct {
    uint16_t freq;
    uint16_t duration;
} tone_t, *tone_p;

void BuzzerControl_Init(void);
void BuzzerControl_SetDutyCycle(uint8_t duty);
void BuzzerControl_SetPeriod(uint32_t period);
void BuzzerControl_SetMelody(tone_p list);
void Buzzer_DelayMs(uint32_t ms);



#endif /* BUZZER_H_ */
