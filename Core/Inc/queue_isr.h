#ifndef QUEUE_ISR_H_
#define QUEUE_ISR_H_
#include "main.h"
#define EVENT_Q_SIZE 5  //Kich thuoc queue chua su kien ngat
typedef enum {
    EVT_TIMER_TICK,     // su kien ngat timer tick
    EVT_TEMP_MEASURE,   // đo nhiệt độ
    EVT_LCD_UPDATE,     // cập nhật LCD
    EVT_UART_REQUEST    // PC hỏi nhiệt độ
} Event_t;
#include "main.h"
#include "sht31.h"
#include "doamdat.h"
#include "lcd_con.h"
void push_event(Event_t e);
void Excecute_event(Event_t e);
extern float temperature;
extern float humidity;
extern volatile Event_t event_q[EVENT_Q_SIZE];    //queue buffer chua su kien ngat
extern volatile uint8_t q_head;  //head cua queue buffer chua su kien ngat
extern volatile uint8_t q_tail;  //tail cua queue buffer chua su kien ngat
extern uint32_t lcd_period_s;   // mặc định 1s
extern uint32_t lcd_counter_s;
extern uint32_t temp_period_s;   
extern uint32_t temp_counter_s;
extern volatile uint8_t uart_rx_char;
extern UART_HandleTypeDef huart1;
extern volatile float doamdat;
extern char lcd_buf[16];
extern I2C_HandleTypeDef hi2c2;
#endif // QUEUE_ISR_H_
