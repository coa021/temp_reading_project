/*
 * alarm.h
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#ifndef INC_ALARM_ALARM_H_
#define INC_ALARM_ALARM_H_

#include "stm32f1xx_hal.h"
#include "main.h"

#define ALARM_PORT GPIOC
#define ALARM_PIN GPIO_PIN_13

typedef enum {
	ALARM_MODE_1 = 0, ALARM_MODE_2, ALARM_MODE_3, ALARM_MODE_4, ALARM_MODE_5
} AlarmMode_t;

#define ALARM_THRESHOLD_1 23
#define ALARM_THRESHOLD_2 24
#define ALARM_THRESHOLD_3 25
#define ALARM_THRESHOLD_4 26
#define ALARM_THRESHOLD_5 27

// cycle with %5?

void update_threshold(AlarmMode_t *current_threshold);

float Alarm_GetThreshold(AlarmMode_t mode);

void Alarm_Init();

void Alarm_BlinkLed(float threshold, float temperature);

#endif /* INC_ALARM_ALARM_H_ */
