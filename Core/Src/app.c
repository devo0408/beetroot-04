#include "app.h"
#include "ssd1306.h"
#include "ds1307_for_stm32_hal.h"

static App_Params app_params;

void App_Init(const App_Params *params)
{
  app_params = *params;

  ssd1306_Init();
  DS1307_Init(app_params.hi2c);
}

void App_Run(void)
{
  while (1)
  {
  }
}
