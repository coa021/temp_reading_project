/*
 * TMP75_mimic.h
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#ifndef INC_SENSOR_TMP75_MIMIC_H_
#define INC_SENSOR_TMP75_MIMIC_H_

#include "stm32f1xx_hal.h"

#define TMP75_ADDR     (0x48 << 1)   // 7-bit addr shifted for HAL
#define TMP75_REG_TEMP  0x00          // temperature register

extern I2C_HandleTypeDef hi2c1;

void TMP75_Init();	// i2c1 setup only
float TMP75_ReadTemperature();

#endif /* INC_SENSOR_TMP75_MIMIC_H_ */
