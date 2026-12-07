#include "board_config.h"

void Safety_EINT0_Init(void) {
    /* Configure P2.10 as EINT0 (PINSEL4 bits [21:20] = 01) */
    LPC_PINCON->PINSEL4 &= ~(3U << 20);
    LPC_PINCON->PINSEL4 |=  (1U << 20);

    /* Configure P1.28 as GPIO Output for Status/Fault LED */
    LPC_GPIO1->FIODIR |= STATUS_LED_MASK;
    LPC_GPIO1->FIOCLR  = STATUS_LED_MASK;

    /* Edge-sensitive on falling edge */
    LPC_SC->EXTMODE  |= (1U << 0);
    LPC_SC->EXTPOLAR &= ~(1U << 0);
    LPC_SC->EXTINT    = (1U << 0); // Clear pending flag

    /* Highest NVIC priority (0) for instant hardware safety response */
    NVIC_SetPriority(EINT0_IRQn, 0);
    NVIC_EnableIRQ(EINT0_IRQn);
}

/* Interrupt Service Routine: Executes immediately on door-open / E-Stop */
void EINT0_IRQHandler(void) {
    LPC_SC->EXTINT = (1U << 0); // Clear EINT0 interrupt flag

    if (g_sysState != STATE_EMERGENCY_STOP) {
        g_sysState = STATE_EMERGENCY_STOP;
        Motors_EmergencyHalt();                     // Cut PWM & Stepper immediately
        LPC_GPIO1->FIOCLR = RELAY_MASK | MODE_LED_MASK; // Cut high-voltage Relay
        LPC_GPIO1->FIOSET = STATUS_LED_MASK;        // Turn ON Fault LED
    } else {
        /* Second press resets fault back to IDLE */
        g_sysState = STATE_IDLE;
        LPC_GPIO1->FIOCLR = STATUS_LED_MASK | BUZZER_MASK;
    }
}
