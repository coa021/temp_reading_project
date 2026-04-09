#include <sensor/TMP75_mimic.h>
#include <string.h>
#include <stdio.h>

static float tmp75_conversion_from_cfg(uint8_t cfg) {
	switch ((cfg >> 5) & 0x03) {
	case 0:
		return 0.5f;
	case 1:
		return 0.25f;
	case 2:
		return 0.125f;
	case 3:
		return 0.0625f;
	default:
		return 0.0625f;
	}
}

HAL_StatusTypeDef tmp75_init(struct tmp75_t *dev, I2C_HandleTypeDef *hi2c,
		uint16_t dev_addr) {
	dev->hi2c = hi2c;
	dev->dev_addr = dev_addr;

	HAL_StatusTypeDef cfg_reg_status = tmp75_write_cr_12(dev);

	uint8_t cfg;

	HAL_StatusTypeDef status = tmp75_read_cfg_reg(dev, &cfg); //(dev, TMP75_REG_CFG, &cfg, 1);

	if (status != HAL_OK) {
		return status;
	}

	/*
	 7   6  5   4    3    2    1    0
	 OS  R1 R0  F1   F0  POL  TM   SD

	 R1R0   Value       bits
	 00         0     9 bits
	 01         1     10 bits
	 10         2     11 bits
	 11         3     12 bits
	 Default bit size is 9, we add R1R0 value to it
	 */
	dev->resolution = TMP75_DEFAULT_BIT_SIZE + (cfg >> 5);
	dev->conversion = tmp75_conversion_from_cfg(cfg);

	/*threshold low and high*/
	dev->tlow = tmp75_read_tlow(dev);
	dev->thigh = tmp75_read_thigh(dev);

	return HAL_OK;
}

HAL_StatusTypeDef tmp75_read_reg(struct tmp75_t *dev, uint8_t reg,
		uint8_t *data, size_t len) {
	HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(dev->hi2c, dev->dev_addr,
			&reg, 1, HAL_MAX_DELAY);

	if (status != HAL_OK) {
		return status;
	}
	return HAL_I2C_Master_Receive(dev->hi2c, dev->dev_addr, data, len,
	HAL_MAX_DELAY);
}

HAL_StatusTypeDef tmp75_write_reg(struct tmp75_t *dev, uint8_t reg,
		uint8_t *buff, uint8_t len) {
	uint8_t data[len + 1];
	data[0] = reg;
	memcpy(data + 1, buff, len);

	HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(dev->hi2c, dev->dev_addr,
			data, 1 + len, HAL_MAX_DELAY);

	if (status != HAL_OK) {
		return HAL_ERROR;
	}

	return HAL_OK;
}

float tmp75_read_temperature(struct tmp75_t *dev) {
	uint8_t data[2] = { 0 };
	HAL_StatusTypeDef status = tmp75_read_reg(dev, TMP75_REG_TEMP, data, 2);
	if (status != HAL_OK) {
		return -1;
	}

	/*
	 HAL_StatusTypeDef tx_status = HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR,
	 &reg, 1, HAL_MAX_DELAY);
	 HAL_StatusTypeDef rx_status = HAL_I2C_Master_Receive(&hi2c1, TMP75_ADDR,
	 data, 2, HAL_MAX_DELAY);
	 */

	int16_t raw = ((int16_t) ((data[0] << 8) | data[1]));
	raw >>= 4;

	return raw * dev->conversion;
}

uint8_t tmp75_read_alert(struct tmp75_t *dev) {
	uint8_t response = 0xFF;
	HAL_StatusTypeDef status = tmp75_read_reg(dev, TMP75_SMBUS_ALERT, &response,
			1);
	/*
	 HAL_StatusTypeDef status = HAL_I2C_Master_Receive(&hi2c1, TMP75_SMBUS_ALERT,
	 &response, 1, HAL_MAX_DELAY);
	 printf("ARA status: %s, response: 0x%02X\r\n",
	 status == HAL_OK ? "OK" : "ERROR", response);
	 */
	return response;
}

HAL_StatusTypeDef tmp75_write_tlow(struct tmp75_t *dev, float temp_decimal) {
	int16_t raw = (int16_t) (temp_decimal / dev->conversion) << 4;

	uint8_t data[2] = { (raw >> 8) & 0xFF, (raw) & 0xFF };

	return tmp75_write_reg(dev, TMP75_REG_TLOW, data, 2);
}

HAL_StatusTypeDef tmp75_write_thigh(struct tmp75_t *dev, float temp_decimal) {
	int16_t raw = (int16_t) (temp_decimal / dev->conversion) << 4;

	uint8_t data[2] = { (raw >> 8) & 0xFF, (raw) & 0xFF };

	return tmp75_write_reg(dev, TMP75_REG_THIGH, data, 2);
}

HAL_StatusTypeDef tmp75_write_cr_12(struct tmp75_t *dev) {
	uint8_t data[1] = { TMP75_CR_12 };
	return tmp75_write_reg(dev, TMP75_REG_CFG, data, 1);
}

HAL_StatusTypeDef tmp75_write_cfg_reg(struct tmp75_t *dev, uint8_t cfg) {
	uint8_t data[2] = { TMP75_REG_CFG, cfg };
//	return HAL_I2C_Master_Transmit(dev->hi2c, dev->dev_addr, data, 2,
//	HAL_MAX_DELAY);


	return tmp75_write_reg(dev, TMP75_REG_CFG, &cfg, 2);
}

uint8_t tmp75_read_cfg_reg(struct tmp75_t *dev, uint8_t *cfg) {
	HAL_StatusTypeDef status = tmp75_read_reg(dev, TMP75_REG_CFG, cfg, 1);

	if (status != HAL_OK) {
		return HAL_ERROR;
	}
	/*
	 HAL_StatusTypeDef tx_status = HAL_I2C_Master_Transmit(&hi2c1, TMP75_ADDR,
	 &reg, 1, HAL_MAX_DELAY);
	 HAL_StatusTypeDef rx_status = HAL_I2C_Master_Receive(&hi2c1, TMP75_ADDR,
	 &cfg_reg_data, 1, HAL_MAX_DELAY);
	 */
	return HAL_OK;
}

uint16_t tmp75_read_tlow(struct tmp75_t *dev) {
	uint8_t cfg_reg_tlow[2];
	HAL_StatusTypeDef status = tmp75_read_reg(dev, TMP75_REG_TLOW, cfg_reg_tlow,
			2);

	if (status != HAL_OK) {
		return HAL_ERROR;
	}

	/*
	 HAL_StatusTypeDef tx_status = HAL_I2C_Master_Transmit(dev->hi2c, dev->dev_addr,
	 &reg, 1, HAL_MAX_DELAY);
	 HAL_StatusTypeDef rx_status = HAL_I2C_Master_Receive(dev->hi2c, dev->dev_addr,
	 cfg_reg_tlow, 2, HAL_MAX_DELAY);
	 */

	uint16_t tlow_converted = (uint16_t) ((cfg_reg_tlow[0] << 8)
			| cfg_reg_tlow[1]);
	/* tmp75 uses 12 bits to represent tlow, shift it by 4*/
	tlow_converted >>= 4;
	return tlow_converted * dev->conversion;
}

uint16_t tmp75_read_thigh(struct tmp75_t *dev) {
	uint8_t cfg_reg_thigh[2];
	HAL_StatusTypeDef status = tmp75_read_reg(dev, TMP75_REG_THIGH,
			cfg_reg_thigh, 2);

	if (status != HAL_OK) {
		return HAL_ERROR;
	}
	/*
	 HAL_StatusTypeDef tx_status = HAL_I2C_Master_Transmit(dev->hi2c, dev->dev_addr,
	 j & reg, 1, HAL_MAX_DELAY);
	 HAL_StatusTypeDef rx_status = HAL_I2C_Master_Receive(&hi2c1, TMP75_ADDR,
	 cfg_reg_thigh, 2, HAL_MAX_DELAY);
	 */

	uint16_t tlow_converted = (uint16_t) ((cfg_reg_thigh[0] << 8)
			| cfg_reg_thigh[1]);
	/* tmp75 uses 12 bits to represent tlow, shift it by 4*/
	tlow_converted >>= 4;
	return tlow_converted * dev->conversion;
}
