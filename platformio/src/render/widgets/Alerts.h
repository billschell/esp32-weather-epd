#ifndef __RENDER_WIDGETS_ALERTS_H__
#define __RENDER_WIDGETS_ALERTS_H__

#include <vector>
#include <Arduino.h>
#include "api_response.h"
#include "render/Display.h"

// Up to 2 active alerts overlaid on the city/date area. Mutates alerts
// (lowercases, dedups, truncates) via filterAlerts().
void drawAlerts(Display& disp, std::vector<owm_alerts_t> &alerts,
                const String &city, const String &date);

#endif // __RENDER_WIDGETS_ALERTS_H__
