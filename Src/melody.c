/*
 * melody.c
 *
 *  Created on: Nov 14, 2025
 *      Author: quang hoang
 */
#include "melody.h"

/* Beep 1 */
tone_t pbeep[] = {
    { 2000, 100 },
    { 0, 0 }
};

/* Beep đôi */
tone_t p2beep[] = {
    { 1000, 120 },
    { 1800, 120 },
    { 0, 0 }
};

/* Còi danger */
tone_t danger[] = {
    { 800, 200 },
    { 600, 200 },
    { 800, 200 },
    { 600, 200 },
    { 0, 0 }
};

/* Fur Elise rút gọn */
tone_t furElise[] = {
    { 659, 160 }, { 622, 160 }, { 659, 160 }, { 622, 160 },
    { 659, 160 }, { 493, 160 }, { 587, 160 }, { 523, 160 },
    { 0, 0 }
};

