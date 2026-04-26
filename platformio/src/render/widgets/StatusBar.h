#ifndef __RENDER_WIDGETS_STATUS_BAR_H__
#define __RENDER_WIDGETS_STATUS_BAR_H__

#include <Arduino.h>
#include <cstdint>
#include "render/Display.h"
#include "Widget.h"

// Bottom-of-screen status row: status text on the left, refresh time on
// the right, with WiFi-strength and battery icons.
void drawStatusBar(Display& disp,
                   const String &statusStr, const String &refreshTimeStr,
                   int rssi, uint32_t batVoltage);

class StatusBarWidget : public Widget
{
public:
  StatusBarWidget(const String& statusStr, const String& refreshTimeStr,
                  int rssi, uint32_t batVoltage)
    : _statusStr(statusStr), _refreshTimeStr(refreshTimeStr),
      _rssi(rssi), _batVoltage(batVoltage) {}

  void draw(Display& disp) override
  {
    drawStatusBar(disp, _statusStr, _refreshTimeStr, _rssi, _batVoltage);
  }

private:
  const String &_statusStr;
  const String &_refreshTimeStr;
  int           _rssi;
  uint32_t      _batVoltage;
};

#endif // __RENDER_WIDGETS_STATUS_BAR_H__
