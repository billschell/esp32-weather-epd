#ifndef __RENDER_WIDGETS_OUTLOOK_GRAPH_H__
#define __RENDER_WIDGETS_OUTLOOK_GRAPH_H__

#include <time.h>
#include "api_response.h"
#include "render/Display.h"
#include "Widget.h"

// Hourly temperature + precipitation outlook across the bottom-middle
// of the screen. hourly must point at owm_resp_onecall_t::hourly
// (HOURLY_GRAPH_MAX entries are read).
void drawOutlookGraph(Display& disp, owm_hourly_t *const hourly, tm timeInfo);

class OutlookGraphWidget : public Widget
{
public:
  OutlookGraphWidget(owm_hourly_t *hourly, tm timeInfo)
    : _hourly(hourly), _timeInfo(timeInfo) {}

  void draw(Display& disp) override
  {
    drawOutlookGraph(disp, _hourly, _timeInfo);
  }

private:
  owm_hourly_t *_hourly;
  tm            _timeInfo;
};

#endif // __RENDER_WIDGETS_OUTLOOK_GRAPH_H__
