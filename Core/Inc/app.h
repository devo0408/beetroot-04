#ifndef APP_H
#define APP_H

#include "main.h"

typedef struct
{
  I2C_HandleTypeDef *hi2c;
  uint32_t pollInterval_ms;
} App_Params;

void App_Init(const App_Params *params);
void App_Run(void);

#endif /* APP_H */
