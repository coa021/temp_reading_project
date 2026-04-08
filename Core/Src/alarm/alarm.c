/*
 * alarm.c
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#include <alarm/alarm.h>
#include <stdint.h>

static const float alarm_thresholds[] = {
ALARM_THRESHOLD_1,
ALARM_THRESHOLD_2,
ALARM_THRESHOLD_3,
ALARM_THRESHOLD_4,
ALARM_THRESHOLD_5 };

void Alarm_Init() {
	HAL_GPIO_WritePin(ALARM_PORT, ALARM_PIN, GPIO_PIN_SET);
}

float Alarm_GetThreshold(AlarmMode_t mode) {
	if (mode >= ALARM_MODE_5)
		return alarm_thresholds[ALARM_MODE_5];

	return alarm_thresholds[mode];
}

void Alarm_BlinkLed(float threshold, float temperature) {
	if (temperature > threshold) {
		HAL_GPIO_WritePin(ALARM_PORT, ALARM_PIN, GPIO_PIN_RESET); // on
	} else {
		HAL_GPIO_WritePin(ALARM_PORT, ALARM_PIN, GPIO_PIN_SET);
	}
}

void update_threshold(AlarmMode_t *current_threshold) {
	*current_threshold = (*current_threshold +1 ) % 5;
}
