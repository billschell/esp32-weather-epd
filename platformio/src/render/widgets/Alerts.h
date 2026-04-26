#ifndef __RENDER_WIDGETS_ALERTS_H__
#define __RENDER_WIDGETS_ALERTS_H__

#include <vector>
#include <Arduino.h>
#include "api_response.h"
#include "render/Display.h"
#include "Widget.h"

// Up to 2 active alerts overlaid on the city/date area. Mutates alerts
// (lowercases, dedups, truncates) via filterAlerts().
void drawAlerts(Display& disp, std::vector<owm_alerts_t> &alerts,
                const String &city, const String &date);

class AlertsWidget : public Widget
{
public:
  AlertsWidget(std::vector<owm_alerts_t>& alerts,
               const String& city, const String& date)
    : _alerts(alerts), _city(city), _date(date) {}

  void draw(Display& disp) override { drawAlerts(disp, _alerts, _city, _date); }

private:
  std::vector<owm_alerts_t> &_alerts;
  const String              &_city;
  const String              &_date;
};

#endif // __RENDER_WIDGETS_ALERTS_H__
