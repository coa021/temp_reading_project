/*
 * TMP75_mimic.h
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#ifndef INC_SENSOR_TMP75_MIMIC_H_
#define INC_SENSOR_TMP75_MIMIC_H_

#include "stm32f1xx_hal.h"

/*
 * D7 D6 D5 D4 D3 D2 D1 D0
 * OS R1 R0 F1 F0 POL TM SD
 *
 * configuration register
 * */

#define TMP75_SD_MODE_ON (0x1<<0)
#define TMP75_SD_MODE_OFF (0x0<<0)

#define TMP75_TM_COMPARATOR (0x0<<1)
#define TMP75_TM_INTERRUPT (0x1<<1)

#define TMP75_POL_LOW (0x0<<2)
#define TMP75_POL_HIGH (0x1<<2)

#define TMP75_FQ_1 (0x0 << 3)
#define TMP75_FQ_2 (0x1 << 3)
#define TMP75_FQ_3 (0x2 << 3)
#define TMP75_FQ_4 (0x3 << 3)

#define TMP75_CR_9 (0x00 << 5)
#define TMP75_CR_10 (0x01 << 5)
#define TMP75_CR_11 (0x02 << 5)
#define TMP75_CR_12 (0x03 << 5)

#define TMP75_OS_ON (0x01 << 7)
// when you write one shot, it automatically restarts, device goes to shutdown state. good for power saving

/*Pointer register
 * P7 P6 P5 P4 P3 P2 P1 P0
 * 0   0  0  0  0  0 RB RB
 * RB - register bit
 * */
#define TMP75_REG_TEMP 		0x00
#define TMP75_REG_CFG	 	0x01
#define TMP75_REG_TLOW 		0x02
#define TMP75_REG_THIGH 	0x03

#define TMP75_ALERT_CONDITION_READ 0x19
#define TMP75_ALERT_CONDITION_WRITE 0x18

#define TMP75_ADDR     (0x48 << 1)   // 7-bit addr shifted for HAL
#define TMP75_REG_TEMP  0x00          // temperature register
// if i get back slave address, Alert pin is active i guess
#define TMP75_SMBUS_ALERT 0x19

#define EVENT_TEMP_ALERT 3

#define TMP75_SLAVE_ADDRESS_0 (0x48)

#define TMP75_DEFAULT_BIT_SIZE 9

struct tmp75_t {
	I2C_HandleTypeDef *hi2c;
	uint16_t dev_addr;
	uint8_t resolution;
	float conversion;
	float tlow;
	float thigh;
};

HAL_StatusTypeDef tmp75_init(struct tmp75_t *dev, I2C_HandleTypeDef *hi2c,
		uint16_t dev_addr);
HAL_StatusTypeDef tmp75_read_reg(struct tmp75_t *dev, uint8_t reg,
		uint8_t *data, size_t len);
HAL_StatusTypeDef tmp75_write_reg(struct tmp75_t *dev, uint8_t reg,
		uint8_t *buff, uint8_t len);
//HAL_StatusTypeDef tmp75_write_cfg_reg(struct tmp75_t *dev, uint8_t cfg);
HAL_StatusTypeDef tmp75_read_conversion(struct tmp75_t *dev);

HAL_StatusTypeDef tmp75_write_tlow(struct tmp75_t *dev, float temp_decimal);
HAL_StatusTypeDef tmp75_write_thigh(struct tmp75_t *dev, float temp_decimal);
HAL_StatusTypeDef tmp75_write_cr_12(struct tmp75_t *dev);
HAL_StatusTypeDef tmp75_write_conversion(struct tmp75_t *dev, uint8_t conv);

float tmp75_read_temperature(struct tmp75_t *dev);
uint8_t tmp75_read_cfg_reg(struct tmp75_t *dev, uint8_t *cfg);
uint8_t tmp75_read_alert(struct tmp75_t *dev);
uint16_t tmp75_read_tlow(struct tmp75_t *dev);
uint16_t tmp75_read_thigh(struct tmp75_t *dev);
/*
 void tmp75_write_cr_12();
 void tmp75_write_tlow();
 void tmp75_write_thigh();

 uint8_t tmp75_read_alert(void);
 uint8_t tmp75_read_cfg_reg(void);
 uint16_t tmp75_read_tlow(struct tmp75_t* dev);
 uint16_t tmp75_read_thigh(struct tmp75_t* dev);
 */

//00011001
//00011001 01001000
// read address pins after reset
#endif /* INC_SENSOR_TMP75_MIMIC_H_ */
