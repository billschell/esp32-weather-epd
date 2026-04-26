#ifndef __RENDER_WIDGETS_STATUS_BAR_H__
#define __RENDER_WIDGETS_STATUS_BAR_H__

#include <Arduino.h>
#include <cstdint>
#include "render/Display.h"

// Bottom-of-screen status row: status text on the left, refresh time on
// the right, with WiFi-strength and battery icons.
void drawStatusBar(Display& disp,
                   const String &statusStr, const String &refreshTimeStr,
                   int rssi, uint32_t batVoltage);

#endif // __RENDER_WIDGETS_STATUS_BAR_H__
