//
// Created by Denys Vovk on 15.12.2026.
//

#ifndef BEETROOT_04_SENSOR_H
#define BEETROOT_04_SENSOR_H

#include <main.h>

typedef struct {
    double temperature; // °C
    double pressure;    // Pa
    double humidity;    // %RH
} sensor_data_t;

void sensor_init(I2C_HandleTypeDef *hi2c);
void sensor_read(sensor_data_t *data);

#endif //BEETROOT_04_SENSOR_H
