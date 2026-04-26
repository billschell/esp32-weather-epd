#ifndef __RENDER_WIDGETS_FORECAST_H__
#define __RENDER_WIDGETS_FORECAST_H__

#include <time.h>
#include "api_response.h"
#include "render/Display.h"
#include "Widget.h"

// Five-day daily forecast across the top of the screen. daily must point
// at owm_resp_onecall_t::daily (an array of OWM_NUM_DAILY entries).
void drawForecast(Display& disp, owm_daily_t *const daily, tm timeInfo);

class ForecastWidget : public Widget
{
public:
  ForecastWidget(owm_daily_t *daily, tm timeInfo)
    : _daily(daily), _timeInfo(timeInfo) {}

  void draw(Display& disp) override { drawForecast(disp, _daily, _timeInfo); }

private:
  owm_daily_t *_daily;
  tm           _timeInfo;
};

#endif // __RENDER_WIDGETS_FORECAST_H__
