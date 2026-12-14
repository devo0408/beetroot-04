//
// Created by Denys Vovk on 14.12.2026.
//

#ifndef BEETROOT_04_CLOCK_H
#define BEETROOT_04_CLOCK_H

#include <main.h>

typedef struct {
    uint8_t hours;      // 0-23
    uint8_t minutes;    // 0-59
    uint8_t seconds;    // 0-59
    uint8_t weekday;    // 1 = Sun ... 7 = Sat
    uint8_t day;        // 1-31
    uint8_t month;      // 1-12
    uint16_t year;      // 2000-2099
} clock_datetime_t;

void clock_init(I2C_HandleTypeDef *hi2c);
void clock_read(clock_datetime_t *datetime);
void clock_set(const clock_datetime_t *datetime);

#endif //BEETROOT_04_CLOCK_H
