#ifndef __RENDER_WIDGETS_FORECAST_H__
#define __RENDER_WIDGETS_FORECAST_H__

#include <time.h>
#include "api_response.h"
#include "render/Display.h"

// Five-day daily forecast across the top of the screen. daily must point
// at owm_resp_onecall_t::daily (an array of OWM_NUM_DAILY entries).
void drawForecast(Display& disp, owm_daily_t *const daily, tm timeInfo);

#endif // __RENDER_WIDGETS_FORECAST_H__
