#include "board_config.h"

/* 8-step half-step sequence for smooth, low-vibration Stepper rotation */
static const uint8_t STEPPER_HALF_SEQ[8] = {
    0x01, 0x03, 0x02, 0x06, 0x04, 0x0C, 0x08, 0x09
};

static uint32_t currentDuty = 0;

void Motors_Init(void) {
   
    LPC_GPIO0->FIODIR |= STEPPER_PORT_MASK;
    LPC_GPIO0->FIOCLR  = STEPPER_PORT_MASK;

    
    LPC_GPIO0->FIODIR |= (DC_DIR1_MASK | DC_DIR2_MASK);
    LPC_GPIO0->FIOSET  = DC_DIR1_MASK;  // Forward direction
    LPC_GPIO0->FIOCLR  = DC_DIR2_MASK;

   
    LPC_SC->PCONP |= (1U << 6);         // Power ON PWM1 peripheral
    LPC_PINCON->PINSEL4 &= ~(3U << 2);
    LPC_PINCON->PINSEL4 |=  (1U << 2);

    LPC_PWM1->PR  = 24;                 // Prescaler for 1 MHz PWM tick (at 25MHz PCLK)
    LPC_PWM1->MR0 = 1000;               // 1 kHz PWM period (1000 us)
    LPC_PWM1->MR2 = 0;                  // Start at 0% duty cycle
    LPC_PWM1->MCR = (1U << 1);          // Reset on MR0
    LPC_PWM1->PCR = (1U << 10);         // Enable PWM1.2 output
    LPC_PWM1->LER = (1U << 0) | (1U << 2);
    LPC_PWM1->TCR = (1U << 0) | (1U << 3); // Enable Counter & PWM mode
}

void Motors_EmergencyHalt(void) {
    currentDuty = 0;
    LPC_PWM1->MR2 = 0;
    LPC_PWM1->LER = (1U << 2);
    LPC_GPIO0->FIOCLR = STEPPER_PORT_MASK;
}

void Motors_Update_Task(void) {
    static uint32_t lastStepTime = 0;
    static uint32_t lastRampTime = 0;
    static int8_t stepIdx = 0;
    static int16_t stepCount = 0;
    static int8_t stepDir = 1; // +1 = CW, -1 = CCW

    if (g_sysState != STATE_RUNNING) return;

    /* 1. Soft-Start PWM Ramp (Increases duty every 20ms up to 80%) */
    if ((g_msTicks - lastRampTime) >= 20) {
        lastRampTime = g_msTicks;
        if (currentDuty < 800) {
            currentDuty += 10;
            LPC_PWM1->MR2 = currentDuty;
            LPC_PWM1->LER = (1U << 2);
        }
        
        Seg7_DisplayHex((uint8_t)(currentDuty / 100));
    }

    
    if ((g_msTicks - lastStepTime) >= 10) {
        lastStepTime = g_msTicks;
        stepIdx = (stepIdx + stepDir) & 0x07;
        LPC_GPIO0->FIOCLR = STEPPER_PORT_MASK;
        LPC_GPIO0->FIOSET = ((uint32_t)STEPPER_HALF_SEQ[stepIdx]) << 4;

        stepCount += stepDir;
        if (stepCount >= 200) stepDir = -1;     // Reverse to Anti-Clockwise
        else if (stepCount <= 0) stepDir = 1;   // Reverse to Clockwise
    }
}
