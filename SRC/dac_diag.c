#include "board_config.h"

void DAC_Init(void) {
    
    LPC_PINCON->PINSEL1 &= ~(3U << 20);
    LPC_PINCON->PINSEL1 |=  (2U << 20);
}


void DAC_GenerateWave_Task(uint8_t waveType) {
    static uint16_t dacVal = 0;
    static int16_t dacStep = 32;

    if (waveType == 0) {
        /* Square Wave: Toggle between 0V and 3.3V */
        dacVal = (dacVal == 0) ? 1023 : 0;
    } else {
        /* Triangular Wave: Linear ramp up and down (0 to 1023) */
        dacVal += dacStep;
        if (dacVal >= 1023) { dacVal = 1023; dacStep = -32; }
        else if (dacVal == 0) { dacStep = 32; }
    }

    LPC_DAC->DACR = ((uint32_t)(dacVal & 0x3FF) << 6);
}

