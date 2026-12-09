#include "app_tasks.h"
#include "main.h"
#include "usart.h"
#include "FreeRTOS.h"
#include "task.h"

volatile uint32_t    dbg_led_toggles;
volatile UBaseType_t dbg_led_stack_free;
volatile UBaseType_t dbg_uart_stack_free;

static uint32_t u32_to_dec(uint32_t v, char *out) {
	char tmp[10];
	uint32_t n = 0;
	do {
		tmp[n++] = '0' + v % 10; v /= 10;
	} while (v);
	for (uint32_t i = 0; i < n; i++) {
		out[i] = tmp[n - 1 - i];
	}
	return n;
}

static void led_task(void *arg) {
	(void)arg;
	for (;;) {
		HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
		dbg_led_toggles++;
		dbg_led_stack_free = uxTaskGetStackHighWaterMark(NULL);
		vTaskDelay(pdMS_TO_TICKS(500));
	}
}

static void uart_task(void *arg) {
	(void)arg;
	char buf[32];
	for(;;) {
		uint32_t len = 0;
		buf[len++] = 't';
		buf[len++] = '=';
		len += u32_to_dec(xTaskGetTickCount(), &buf[len]);
		buf[len++] = '\r'; buf[len++] = '\n';
		HAL_UART_Transmit(&huart2, (uint8_t*)buf, len, 100);
		dbg_uart_stack_free = uxTaskGetStackHighWaterMark(NULL);
		vTaskDelay(pdMS_TO_TICKS(1000));
	}
}

void app_tasks_create(void)
{
    if (xTaskCreate(led_task,  "led",  128, NULL, tskIDLE_PRIORITY + 1, NULL) != pdPASS ||
        xTaskCreate(uart_task, "uart", 256, NULL, tskIDLE_PRIORITY + 1, NULL) != pdPASS)
        Error_Handler();
}
