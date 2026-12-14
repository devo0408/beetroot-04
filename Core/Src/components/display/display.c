//
// Created by Denys Vovk on 14.12.2026.
//

#include "display.h"

#include <stdio.h>

#include "ssd1306.h"
#include "ssd1306_fonts.h"

static const char *const WEEKDAYS[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

void display_init(void)
{
    ssd1306_Init();
}

void display_show_datetime(const clock_datetime_t *datetime)
{
    char buf[16];

    ssd1306_Fill(Black);

    snprintf(buf, sizeof(buf), "%02u:%02u:%02u", datetime->hours, datetime->minutes, datetime->seconds);
    ssd1306_SetCursor(0, 8);
    ssd1306_WriteString(buf, Font_16x26, White);

    snprintf(buf, sizeof(buf), "%s %02u.%02u.%04u", WEEKDAYS[(datetime->weekday + 6) % 7],
             datetime->day, datetime->month, datetime->year);
    ssd1306_SetCursor(15, 44);
    ssd1306_WriteString(buf, Font_7x10, White);

    ssd1306_UpdateScreen();
}
