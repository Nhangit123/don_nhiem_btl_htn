#include "queue_isr.h"


void task_timer_tick(void) {
    temp_counter_s += 1;
    lcd_counter_s  += 1;

    // Đủ thời gian đo nhiệt độ
    if (temp_counter_s >= temp_period_s) {
        temp_counter_s = 0;
        push_event(EVT_TEMP_MEASURE);
    }

    // Đủ thời gian cập nhật LCD
    if (lcd_counter_s >= lcd_period_s) {
        lcd_counter_s = 0;
        push_event(EVT_LCD_UPDATE);
    }
}
void task_uart_response(void)
{
    uint8_t x = uart_rx_char - '0';   // '3' → 3

    if (x > 0) {
        temp_period_s = x;
        lcd_period_s  = 2 * x;

        temp_counter_s = 0;
        lcd_counter_s  = 0;
        HAL_UART_Transmit(&huart1, (uint8_t *)"Period updated\r\n", 16, 100);

    }
}

// Push su kien ngat e vao queue
void push_event(Event_t e)
{
    uint8_t next = (q_head + 1) % EVENT_Q_SIZE;
    if (next != q_tail)
    { // tránh overflow queue
        event_q[q_head] = e;
        q_head = next;
    }
}

void Excecute_event(Event_t e)
{
    switch (e)
    {
    case EVT_TIMER_TICK:
        task_timer_tick();
        break;
    case EVT_TEMP_MEASURE:
        SHT31_Read(&temperature, &humidity);
        doamdat = read_doamdat();
        break;

    case EVT_LCD_UPDATE:
        lcd_gotoxy(&hi2c2, 0, 0);
        snprintf(lcd_buf, sizeof(lcd_buf), "Temp: %.1f C", temperature);
        lcd_puts(&hi2c2, lcd_buf);

        // Dòng 2: Độ ẩm
        lcd_gotoxy(&hi2c2, 0, 1);
        snprintf(lcd_buf, sizeof(lcd_buf), "Humi: %.1f %", humidity);
        lcd_puts(&hi2c2, lcd_buf);

        break;

    case EVT_UART_REQUEST:
        task_uart_response();
        break;
    }
}
