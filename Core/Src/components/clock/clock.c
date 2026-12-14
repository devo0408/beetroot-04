//
// Created by Denys Vovk on 14.12.2026.
//

#include "clock.h"

#include "ds1307_for_stm32_hal.h"

void clock_init(I2C_HandleTypeDef *hi2c)
{
    DS1307_Init(hi2c);
}

void clock_read(clock_datetime_t *datetime)
{
    datetime->seconds = DS1307_GetSecond();
    datetime->minutes = DS1307_GetMinute();
    datetime->hours   = DS1307_GetHour();
    datetime->weekday = DS1307_GetDayOfWeek();
    datetime->day     = DS1307_GetDate();
    datetime->month   = DS1307_GetMonth();
    datetime->year    = DS1307_GetYear();
}

void clock_set(const clock_datetime_t *datetime)
{
    DS1307_SetSecond(datetime->seconds);
    DS1307_SetMinute(datetime->minutes);
    DS1307_SetHour(datetime->hours);
    DS1307_SetDayOfWeek(datetime->weekday);
    DS1307_SetDate(datetime->day);
    DS1307_SetMonth(datetime->month);
    DS1307_SetYear(datetime->year);
}
