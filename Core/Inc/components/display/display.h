//
// Created by Denys Vovk on 14.12.2026.
//

#ifndef BEETROOT_04_DISPLAY_H
#define BEETROOT_04_DISPLAY_H

#include "clock.h"
#include "sensor.h"

void display_init(void);
void display_show(const clock_datetime_t *datetime, const sensor_data_t *env);

#endif //BEETROOT_04_DISPLAY_H
