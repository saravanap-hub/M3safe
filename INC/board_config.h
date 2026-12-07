#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

#include "LPC17xx.h"
#include <stdint.h>


#define EINT0_PIN_BIT       10          // P2.10 -> EINT0
#define STATUS_LED_MASK     (1U << 28)  // P1.28


#define MODE_SW_MASK        (1U << 11)  // P2.11 (Active Low on most trainer boards)
#define RELAY_MASK          (1U << 29)  // P1.29
#define BUZZER_MASK         (1U << 27)  // P1.27
#define MODE_LED_MASK       (1U << 26)  // P1.26


#define STEPPER_PORT_MASK   (0x0FU << 4) // P0.4, P0.5, P0.6, P0.7


#define DC_DIR1_MASK        (1U << 10)  // P0.10
#define DC_DIR2_MASK        (1U << 11)  // P0.11




#define SEG7_SHIFT          16
#define SEG7_MASK           (0xFFU << SEG7_SHIFT)

/* System States */
typedef enum {
    STATE_POST_DIAG = 0,    // Power-On Self-Test (7-seg sweep + DAC test)
    STATE_IDLE,             // Ready, waiting for switch press
    STATE_RUNNING,          // Relay ON, DC Motor ramping, Stepper sweeping
    STATE_EMERGENCY_STOP    // Triggered instantly by EINT0
} SystemState_t;

extern volatile SystemState_t g_sysState;
extern volatile uint32_t g_msTicks;

/* Function Prototypes */
void Safety_EINT0_Init(void);
void IO_Peripherals_Init(void);
void IO_Update_Task(void);
void Seg7_DisplayHex(uint8_t hexVal);

void Motors_Init(void);
void Motors_Update_Task(void);
void Motors_EmergencyHalt(void);

void DAC_Init(void);
void DAC_GenerateWave_Task(uint8_t waveType); // 0 = Square, 1 = Triangular

#endif
