#ifndef __RENDER_WIDGETS_COMMON_H__
#define __RENDER_WIDGETS_COMMON_H__

// Shared include block for the widget .cpp files. Each widget is small
// and free-standing; rather than tracking the precise subset of headers
// each one needs, every widget includes this header to pick up the
// common drawing APIs, locale text, weather data types, fonts, and
// icon arrays. Compile time impact is negligible (icons are PROGMEM
// data; once parsed they're free).

#include <Arduino.h>

#include "api_response.h"
#include "config.h"
#include "config/Config.h"
#include "conversions.h"
#include "_locale.h"
#include "_strftime.h"

#include "render/Display.h"
#include "render/string_metrics.h"
#include "render/text_utils.h"
#include "render/descriptors.h"
#include "render/icon_selectors.h"
#include "weather/alerts.h"
#include "power/Battery.h"

// fonts (FONT_HEADER comes from config.h, points at the active font header)
#include FONT_HEADER

// IMPORTANT: do NOT include the icon headers here. Each icon array has
// internal linkage (const unsigned char ... PROGMEM = {...} in a header),
// so including all of icons_*x*.h from every widget .cpp would compile
// a separate copy of each icon into every widget, blowing up flash by
// tens of KB. Each widget includes only the icon header(s) it uses.

#endif // __RENDER_WIDGETS_COMMON_H__
