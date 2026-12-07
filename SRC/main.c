#include "board_config.h"

volatile SystemState_t g_sysState = STATE_POST_DIAG;
volatile uint32_t g_msTicks = 0;

/* Fires every 1 ms */
void SysTick_Handler(void) {
    g_msTicks++;
}

int main(void) {
    uint8_t postDigit = 0;
    uint32_t lastPostTick = 0;

    SystemInit();
    SysTick_Config(SystemCoreClock / 1000); // 1ms timebase

    Safety_EINT0_Init();
    IO_Peripherals_Init();
    Motors_Init();
    DAC_Init();

    while (1) {
        switch (g_sysState) {
            case STATE_POST_DIAG :
                DAC_GenerateWave_Task(1);
                if ((g_msTicks - lastPostTick) >= 150) {
                    lastPostTick = g_msTicks;
                    Seg7_DisplayHex(postDigit++);
                    if (postDigit > 15) {
                        g_sysState = STATE_IDLE;
                        Seg7_DisplayHex(0); // Show '0' (Ready)
                    }
                }
                break;

            case STATE_IDLE:
                DAC_GenerateWave_Task(0);
                IO_Update_Task();
                break;

            case STATE_RUNNING:
                IO_Update_Task();
                Motors_Update_Task();
                break;

            case STATE_EMERGENCY_STOP:
                Seg7_DisplayHex(0x0E); // 'E' for Emergency
                if ((g_msTicks % 500) < 100) LPC_GPIO1->FIOSET = BUZZER_MASK;
                else                         LPC_GPIO1->FIOCLR = BUZZER_MASK;
                break;
        }
    }
}
