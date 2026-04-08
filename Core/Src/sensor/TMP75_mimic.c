#include <sensor/TMP75_mimic.h>
#include <string.h>
#include <stdio.h>

float tmp75_read_temperature() {
	uint8_t reg = TMP75_REG_TEMP;
	uint8_t data[2] = { 0 };

	HAL_StatusTypeDef tx_status = HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR,
			&reg, 1, HAL_MAX_DELAY);
	HAL_StatusTypeDef rx_status = HAL_I2C_Master_Receive(&hi2c1, TMP75_ADDR,
			data, 2, HAL_MAX_DELAY);

	int16_t raw = (int16_t) ((data[0] << 8) | data[1]);
	raw >>= 4;

	return raw * 0.0625f;
}

/*
 * #define TMP75_REG_TEMP 		0x00
 #define TMP75_REG_CONFIG 	0x01
 #define TMP75_REG_TLOW 		0x10
 #define TMP75_REG_THIGH 	0x11*/
//
uint8_t tmp75_read_alert() {
    uint8_t response = 0xFF;
    HAL_StatusTypeDef status = HAL_I2C_Master_Receive(&hi2c1, TMP75_SMBUS_ALERT,
                                                       &response, 1, HAL_MAX_DELAY);
    printf("ARA status: %s, response: 0x%02X\r\n",
           status == HAL_OK ? "OK" : "ERROR", response);
    return response;
}

void tmp75_write_tlow() {
	int16_t raw = (int16_t) (24.00 / 0.0625f);
	raw <<= 4;

	uint8_t data[3] = {
	TMP75_REG_TLOW, (raw >> 8) & 0xFF,	// msb
	(raw) & 0xFF			// lsb
	};

	HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR, data, 3, HAL_MAX_DELAY);
}

void tmp75_write_thigh() {
	int16_t raw = (int16_t) (26.00 / 0.0625f);
	raw <<= 4;

	uint8_t data[3] = {
	TMP75_REG_THIGH, (raw >> 8) & 0xFF,	// msb
	(raw) & 0xFF			// lsb
	};

	HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR, data, 3, HAL_MAX_DELAY);
}

void tmp75_write_cr_12() {

	uint8_t data[2] = {
	TMP75_REG_CFG,
	TMP75_CR_12 };

	HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR, data, 2, HAL_MAX_DELAY);

}

uint8_t tmp75_read_cfg_reg(void) {

	uint8_t reg = TMP75_REG_CFG;
	uint8_t cfg_reg_data;
	HAL_StatusTypeDef tx_status = HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR,
			&reg, 1, HAL_MAX_DELAY);
	HAL_StatusTypeDef rx_status = HAL_I2C_Master_Receive(&hi2c1, TMP75_ADDR,
			&cfg_reg_data, 1, HAL_MAX_DELAY);

	return cfg_reg_data;
}

uint16_t tmp75_read_tlow(void) {
	uint8_t reg = TMP75_REG_TLOW;
	uint8_t cfg_reg_tlow[2];
	HAL_StatusTypeDef tx_status = HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR,
			&reg, 1, HAL_MAX_DELAY);
	HAL_StatusTypeDef rx_status = HAL_I2C_Master_Receive(&hi2c1, TMP75_ADDR,
			cfg_reg_tlow, 2, HAL_MAX_DELAY);

	uint16_t tlow_converted = (uint16_t) ((cfg_reg_tlow[0] << 8)
			| cfg_reg_tlow[1]);
	tlow_converted >>= 4;
	return tlow_converted * 0.0625;

}

uint16_t tmp75_read_thigh(void) {
	uint8_t reg = TMP75_REG_THIGH;
	uint8_t cfg_reg_thigh[2];
	HAL_StatusTypeDef tx_status = HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR,
			&reg, 1, HAL_MAX_DELAY);
	HAL_StatusTypeDef rx_status = HAL_I2C_Master_Receive(&hi2c1, TMP75_ADDR,
			cfg_reg_thigh, 2, HAL_MAX_DELAY);

	uint16_t tlow_converted = (uint16_t) ((cfg_reg_thigh[0] << 8)
			| cfg_reg_thigh[1]);
	tlow_converted >>= 4;
	return tlow_converted * 0.0625;
}
void tmp75_read_register(void) {

}

void tmp75_send_alert(void) {

}
