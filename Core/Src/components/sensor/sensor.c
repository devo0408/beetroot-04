//
// Created by Denys Vovk on 15.12.2026.
//

#include "sensor.h"

#include <bme280.h>

#define SENSOR_I2C_ADDR (BME280_I2C_ADDR_PRIM << 1) // 0x76; use BME280_I2C_ADDR_SEC if SDO is tied to VCC

static int8_t i2c_read(uint8_t reg, uint8_t *data, uint32_t len, void *hi2c)
{
    HAL_I2C_Mem_Read(hi2c, SENSOR_I2C_ADDR, reg, 1, data, len, HAL_MAX_DELAY);
    return BME280_OK;
}

static int8_t i2c_write(uint8_t reg, const uint8_t *data, uint32_t len, void *hi2c)
{
    HAL_I2C_Mem_Write(hi2c, SENSOR_I2C_ADDR, reg, 1, (uint8_t *)data, len, HAL_MAX_DELAY);
    return BME280_OK;
}

static void delay_us(uint32_t us, void *hi2c)
{
    HAL_Delay(us / 1000 + 1);
}

static struct bme280_dev dev = {
    .intf = BME280_I2C_INTF,
    .read = i2c_read,
    .write = i2c_write,
    .delay_us = delay_us,
};

void sensor_init(I2C_HandleTypeDef *hi2c)
{
    struct bme280_settings settings = {
        .osr_t = BME280_OVERSAMPLING_1X,
        .osr_p = BME280_OVERSAMPLING_1X,
        .osr_h = BME280_OVERSAMPLING_1X,
        .standby_time = BME280_STANDBY_TIME_1000_MS,
    };

    dev.intf_ptr = hi2c;
    bme280_init(&dev);
    bme280_set_sensor_settings(BME280_SEL_ALL_SETTINGS, &settings, &dev);
    bme280_set_sensor_mode(BME280_POWERMODE_NORMAL, &dev);
}

void sensor_read(sensor_data_t *data)
{
    struct bme280_data d;

    bme280_get_sensor_data(BME280_ALL, &d, &dev);
    data->temperature = d.temperature;
    data->pressure = d.pressure;
    data->humidity = d.humidity;
}
