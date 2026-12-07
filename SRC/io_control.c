#include "board_config.h"

static const uint8_t SEG7_HEX_TABLE[16] = {
    0x3F, 0x06, 0x5B, 0x4F, // 0, 1, 2, 3
    0x66, 0x6D, 0x7D, 0x07, // 4, 5, 6, 7
    0x7F, 0x6F, 0x77, 0x7C, // 8, 9, A, b
    0x39, 0x5E, 0x79, 0x71  // C, d, E, F
};

void IO_Peripherals_Init(void) {
    /* Configure P2.11 as GPIO Input for Mode Switch */
    LPC_GPIO2->FIODIR &= ~MODE_SW_MASK;

    /* Configure Relay, Buzzer, Mode LED, and 7-Segment pins as GPIO Outputs */
    LPC_GPIO1->FIODIR |= (RELAY_MASK | BUZZER_MASK | MODE_LED_MASK | SEG7_MASK);
    LPC_GPIO1->FIOCLR  = (RELAY_MASK | BUZZER_MASK | MODE_LED_MASK | SEG7_MASK);
}

void Seg7_DisplayHex(uint8_t hexVal) {
    uint32_t pattern = ((uint32_t)SEG7_HEX_TABLE[hexVal & 0x0F]) << SEG7_SHIFT;
    LPC_GPIO1->FIOCLR = SEG7_MASK;
    LPC_GPIO1->FIOSET = pattern;
}

void IO_Update_Task(void) {
    static uint8_t lastSwState = 1;
    static uint32_t buzzerOffTime = 0;
    uint8_t currSwState = (LPC_GPIO2->FIOPIN & MODE_SW_MASK) ? 1 : 0;

   
    if (lastSwState == 1 && currSwState == 0) {
        if (g_sysState == STATE_IDLE) {
            g_sysState = STATE_RUNNING;
            LPC_GPIO1->FIOSET = RELAY_MASK | MODE_LED_MASK | BUZZER_MASK;
            buzzerOffTime = g_msTicks + 200; // 200ms confirmation chime
        } else if (g_sysState == STATE_RUNNING) {
            g_sysState = STATE_IDLE;
            Motors_EmergencyHalt();
            LPC_GPIO1->FIOCLR = RELAY_MASK | MODE_LED_MASK;
        }
    }
    lastSwState = currSwState;

    /* Non-blocking buzzer shutoff */
    if (buzzerOffTime != 0 && g_msTicks >= buzzerOffTime) {
        LPC_GPIO1->FIOCLR = BUZZER_MASK;
        buzzerOffTime = 0;
    }
}
