/*
 * controller.c
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#include <controller/controller.h>
#include "sensor/TMP75_mimic.h"
#include "display/my_display.h"
#include "button/button.h"
#include "cmsis_os.h"

// volatile float CurrentThreshold = 0.0f;
// volatile float CurrentTemperature = 0.0f;
// volatile AlarmMode_t current_mode = ALARM_MODE_1;

volatile uint8_t button_flag = 0;
volatile uint8_t sensor_read_flag = 0;

//extern SemaphoreHandle_t xButtonSemaphore;
extern EventGroupHandle_t xSystemEvents;
//btn_state btn;

//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
//	if (htim->Instance == TIM2) {
//		HAL_IncTick();
//	}
//}

//void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
//
////
//
//	if (GPIO_Pin == GPIO_PIN_7) {
//		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//		xEventGroupSetBitsFromISR(xSystemEvents, EVENT_TEMP_ALERT,
//				&xHigherPriorityTaskWoken);
//		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
//	}
////	if (GPIO_Pin == GPIO_PIN_5) {
////
////		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
////
////		xSemaphoreGiveFromISR(xButtonSemaphore, &xHigherPriorityTaskWoken);
////
////		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
////	}
//}

void setup() {
	ssd1306_Init();	// display setup
	// Alarm_Init();	// turn off C13 led
}

// void ReadAndSetValues() {
//
// 	CurrentThreshold = Alarm_GetThreshold(current_mode);
//
// 	CurrentTemperature = tmp75_read_temperature(&hi2c1);
//
// 	Alarm_BlinkLed(CurrentThreshold, CurrentTemperature);
//
// 	draw(CurrentTemperature, CurrentThreshold);
// }
