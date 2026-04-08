#include <sensor/TMP75_mimic.h>

float TMP75_ReadTemperature() {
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
