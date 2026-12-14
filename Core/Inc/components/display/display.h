//
// Created by Denys Vovk on 14.12.2026.
//

#ifndef BEETROOT_04_DISPLAY_H
#define BEETROOT_04_DISPLAY_H

#include "clock.h"

void display_init(void);
void display_show_datetime(const clock_datetime_t *datetime);

#endif //BEETROOT_04_DISPLAY_H
