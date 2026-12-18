#include "app.h"
#include "clock.h"
#include "display.h"
#include "sensor.h"

static App_Params app_params;

static uint8_t last_sec = 0xFF; // 255, max value
static uint32_t last_poll = 0;

static uint32_t pollInterval_ms;


void App_Init(const App_Params *params)
{
  app_params = *params;

  pollInterval_ms = app_params.pollInterval_ms;

  display_init();
  clock_init(app_params.hi2c);
  sensor_init(app_params.hi2c);

  if (app_params.initial_datetime != NULL)
  {
    clock_set(app_params.initial_datetime);
  }
}

void App_Run(void)
{
  clock_datetime_t now;
  sensor_data_t env;

  while (1)
  {
    if (HAL_GetTick() - last_poll >= pollInterval_ms)
    {
        last_poll = HAL_GetTick();

        clock_read(&now);
        if (now.seconds != last_sec)
        {
          last_sec = now.seconds;
          sensor_read(&env);
          display_show(&now, &env);
        }



    }
  }
}
