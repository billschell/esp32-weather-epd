#ifndef __RENDER_WIDGETS_LOCATION_DATE_H__
#define __RENDER_WIDGETS_LOCATION_DATE_H__

#include <Arduino.h>
#include "render/Display.h"

// Top-right city + date. City uses the accent color, date below it in
// black, both right-aligned to (DISP_WIDTH - 2). Called once per render.
void drawLocationDate(Display& disp, const String &city, const String &date);

#endif // __RENDER_WIDGETS_LOCATION_DATE_H__
