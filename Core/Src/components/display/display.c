//
// Created by Denys Vovk on 14.12.2026.
//

#include "display.h"

#include <stdio.h>
#include <stdlib.h>

#include "ssd1306.h"
#include "ssd1306_fonts.h"

static const char *const WEEKDAYS[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

void display_init(void)
{
    ssd1306_Init();
}

static int round_to_tenths(double value)
{
    return (int)(value * 10.0 + (value < 0 ? -0.5 : 0.5));
}

void display_show(const clock_datetime_t *datetime, const sensor_data_t *env)
{
    char buf[20];
    int t10 = round_to_tenths(env->temperature);
    int p10 = round_to_tenths(env->pressure / 100.0); // Pa -> hPa

    ssd1306_Fill(Black);

    snprintf(buf, sizeof(buf), "%02u:%02u:%02u", datetime->hours, datetime->minutes, datetime->seconds);
    ssd1306_SetCursor(20, 0);
    ssd1306_WriteString(buf, Font_11x18, White);

    snprintf(buf, sizeof(buf), "%s %02u.%02u.%04u", WEEKDAYS[(datetime->weekday + 6) % 7],
             datetime->day, datetime->month, datetime->year);
    ssd1306_SetCursor(15, 22);
    ssd1306_WriteString(buf, Font_7x10, White);

    snprintf(buf, sizeof(buf), "%s%d.%dC  %d%%RH", t10 < 0 ? "-" : "", abs(t10) / 10, abs(t10) % 10,
             (int)(env->humidity + 0.5));
    ssd1306_SetCursor(0, 38);
    ssd1306_WriteString(buf, Font_7x10, White);

    snprintf(buf, sizeof(buf), "%d.%d hPa", p10 / 10, p10 % 10);
    ssd1306_SetCursor(0, 52);
    ssd1306_WriteString(buf, Font_7x10, White);

    ssd1306_UpdateScreen();
}
