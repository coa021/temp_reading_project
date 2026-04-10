/*
 * controller.h
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#ifndef INC_CONTROLLER_CONTROLLER_H_
#define INC_CONTROLLER_CONTROLLER_H_

#include "alarm/alarm.h"
#include <stdio.h>

#include "button/button.h"
#include "display/my_display.h"
#include "sensor/TMP75_mimic.h"
#include "shell/shell.h"

#include "logger/logger.h"

#include "FreeRTOS.h"
#include "task.h"

/*#define LED_Pin GPIO_PIN_13
 #define LED_GPIO_Port GPIOC*/

extern TaskHandle_t xThresholdTaskHandle;

// extern volatile AlarmMode_t current_mode;
// extern volatile float CurrentThreshold;
// extern volatile float CurrentTemperature;

extern volatile uint8_t button_flag;
extern volatile uint8_t sensor_read_flag;
/*
extern btn_state btn;
*/

void setup();

// void ReadAndSetValues();

#endif /* INC_CONTROLLER_CONTROLLER_H_ */
