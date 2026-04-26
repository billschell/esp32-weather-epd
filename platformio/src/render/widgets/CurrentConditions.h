#ifndef __RENDER_WIDGETS_CURRENT_CONDITIONS_H__
#define __RENDER_WIDGETS_CURRENT_CONDITIONS_H__

#include "api_response.h"
#include "render/Display.h"

// Big 196x196 weather icon plus the current temperature/feels-like and
// a column of secondary metrics (humidity, AQI, wind, UVI, sunrise/set,
// etc.). Indoor temp/humidity are shown if present (NaN = sensor absent
// or read-failed; the renderer dashes those entries).
void drawCurrentConditions(Display& disp,
                           const owm_current_t &current,
                           const owm_daily_t &today,
                           const owm_resp_air_pollution_t &owm_air_pollution,
                           float inTemp, float inHumidity);

#endif // __RENDER_WIDGETS_CURRENT_CONDITIONS_H__
