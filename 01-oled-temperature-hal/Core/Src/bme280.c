#include "bme280.h"
#include "i2c.h"

#define BME280_ADDR           (0x76 << 1)
#define BME280_REG_CALIB      0x88
#define BME280_REG_ID         0xD0
#define BME280_REG_CTRL_MEAS  0xF4
#define BME280_REG_TEMP       0xFA
#define BME280_CHIP_ID        0x60
#define BME280_CTRL_MEAS_VAL  0x23
#define BME280_TIMEOUT_MS     10

static uint16_t dig_T1;
static int16_t  dig_T2;
static int16_t  dig_T3;
static int32_t  t_fine;

static HAL_StatusTypeDef bme280_read(uint8_t reg, uint8_t *buf, uint16_t len) {
	return HAL_I2C_Mem_Read(&hi2c1, BME280_ADDR, reg, I2C_MEMADD_SIZE_8BIT,
	                        buf, len, BME280_TIMEOUT_MS);
}

static HAL_StatusTypeDef bme280_write(uint8_t reg, uint8_t val) {
	return HAL_I2C_Mem_Write(&hi2c1, BME280_ADDR, reg, I2C_MEMADD_SIZE_8BIT,
	                         &val, 1, BME280_TIMEOUT_MS);
}

static int32_t bme280_compensate_T_int32(int32_t adc_T) {
	int32_t var1, var2;
	var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
	var2 = (((((adc_T >> 4) - ((int32_t)dig_T1)) * ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12)
	        * ((int32_t)dig_T3)) >> 14;
	t_fine = var1 + var2;
	return (t_fine * 5 + 128) >> 8;
}

int bme280_init(void) {
	uint8_t id;
	if (bme280_read(BME280_REG_ID, &id, 1) != HAL_OK || id != BME280_CHIP_ID) return 0;

	if (bme280_write(BME280_REG_CTRL_MEAS, BME280_CTRL_MEAS_VAL) != HAL_OK) return 0;

	uint8_t c[6];
	if (bme280_read(BME280_REG_CALIB, c, 6) != HAL_OK) return 0;
	dig_T1 = (uint16_t)((c[1] << 8) | c[0]);
	dig_T2 = (int16_t)((c[3] << 8) | c[2]);
	dig_T3 = (int16_t)((c[5] << 8) | c[4]);
	return 1;
}

int bme280_read_temperature(int32_t *temp_c100) {
	uint8_t raw[3];
	if (bme280_read(BME280_REG_TEMP, raw, 3) != HAL_OK) return 0;

	int32_t adc_T = ((int32_t)raw[0] << 12) | ((int32_t)raw[1] << 4) | (raw[2] >> 4);
	*temp_c100 = bme280_compensate_T_int32(adc_T);
	return 1;
}
