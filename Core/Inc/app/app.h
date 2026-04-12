#ifndef APP_H_
#define APP_H_

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"

#include "alarm/alarm.h"
#include "button/button.h"
#include "display/my_display.h"
#include "logger/logger.h"
#include "sensor/TMP75_mimic.h"
#include "shell/shell.h"

#define EVENT_MODE_CHANGED (1 << 0)
#define EVENT_REDRAW_DISPLAY (1 << 1)

#define ALARM_PORT GPIOC
#define ALARM_PIN GPIO_PIN_13

#define BUTTON_DEBOUNCE_PRESS_MS 120
#define BUTTON_DEBOUNCE_RELEASE_MS 120
#define BUTTON_HOLD_THRESHOLD_MS 800

// Code for header body

struct app_t {
	struct alarm_t alarm;
	struct shell_t shell;
	struct tmp75_t tmp75;
	struct button_t btn;
	struct logger_t logger;

	EventGroupHandle_t events;
	I2C_HandleTypeDef *hi2c1; // 100kHz, here used for tmp75
	I2C_HandleTypeDef *hi2c2; // 400kHz, here used for display
	UART_HandleTypeDef *huart;
};

struct shell_t *app_get_shell(void);
void shell_logic();

void app_init(struct app_t *app, I2C_HandleTypeDef *hi2c1, I2C_HandleTypeDef *hi2c2, UART_HandleTypeDef *huart);
void app_run(struct app_t *app);
void app_start(I2C_HandleTypeDef *hi2c1,
               I2C_HandleTypeDef *hi2c2,
               UART_HandleTypeDef *huart);

#endif //APP_H_