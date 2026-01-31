#include "sleep_mode.h"
void Enter_sleep_mode(void)
{
    /* Đảm bảo không có việc gì dang dở */
    __disable_irq();
    __enable_irq();

    /* Vào Sleep mode – chờ interrupt */
    HAL_PWR_EnterSLEEPMode(
        PWR_MAINREGULATOR_ON,
        PWR_SLEEPENTRY_WFI);
}