/*
 * buzzer.c
 *
 *  Created on: Nov 14, 2025
 *      Author: quang hoang
 */
#include "buzzer.h"
void BuzzerControl_Init(void)
{
    /* 1. Enable clock GPIOC + TIM3 */
    RCC_AHB1ENR |= (1 << 2);     // GPIOC EN
    RCC_APB1ENR |= (1 << 1);     // TIM3 EN

    /* 2. PC9 → Alternate Function */
    GPIOC_MODER &= ~(3U << (BUZZER_PIN * 2));
    GPIOC_MODER |=  (2U << (BUZZER_PIN * 2));  // AF mode

    /* PC9 AF2 (TIM3_CH4) → AFRH index = PIN-8 → bit (4 * (9-8)) */
    GPIOC_AFRH &= ~(0xF << 4);
    GPIOC_AFRH |=  (0x2 << 4);  // AF2

    /* 3. Setup TIM3 PWM */
    TIM3_PSC = 84 - 1;    // Timer clock = 1 MHz
    TIM3_ARR = 1000;      // Mặc định tần số = 1 kHz

    /* PWM mode 1 cho CH4 (OC4M = 110) */
    TIM3_CCMR2 &= ~(7U << 12);
    TIM3_CCMR2 |=  (6U << 12);
    TIM3_CCMR2 |=  (1 << 11);   // OC4PE

    /* Enable output CH4 */
    TIM3_CCER |= (1 << 12);

    /* Bắt đầu chạy */
    TIM3_CR1 |= 1;
}

/* ============================================================
 * Duty cycle 0–100%
 * ============================================================*/
void BuzzerControl_SetDutyCycle(uint8_t duty)
{
    if (duty > 100) duty = 100;
    TIM3_CCR4 = (TIM3_ARR * duty) / 100;
}

/* ============================================================
 * Set period để đổi tần số
 * period = 1MHz / freq
 * ============================================================*/
void BuzzerControl_SetPeriod(uint32_t period)
{
    TIM3_ARR = period;
}

/* ============================================================
 * Delay thô
 * ============================================================*/
void Buzzer_DelayMs(uint32_t ms)
{
    for (volatile uint32_t i = 0; i < ms * 2000; i++);
}

/* ============================================================
 * Phát melody
 * ============================================================*/
void BuzzerControl_SetMelody(tone_p list)
{
    uint32_t i = 0;

    while (list[i].freq != 0)
    {
        uint32_t period = 1000000 / list[i].freq;
        BuzzerControl_SetPeriod(period);

        BuzzerControl_SetDutyCycle(40);
        Buzzer_DelayMs(list[i].duration);

        BuzzerControl_SetDutyCycle(0);
        Buzzer_DelayMs(40);

        i++;
    }
}


