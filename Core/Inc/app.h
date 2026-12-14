#ifndef APP_H
#define APP_H

#include "main.h"
#include "clock.h"

typedef struct
{
  I2C_HandleTypeDef *hi2c;
  uint32_t pollInterval_ms;
  const clock_datetime_t *initial_datetime; // NULL = don't set the clock
} App_Params;

void App_Init(const App_Params *params);
void App_Run(void);

#endif /* APP_H */
