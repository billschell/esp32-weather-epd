#ifndef __RENDER_ICON_SELECTORS_H__
#define __RENDER_ICON_SELECTORS_H__

#include <cstdint>

#include "api_response.h"

// Bitmap pickers used by the renderer widgets. Each maps weather data
// to a pointer to one of the icon arrays in lib/esp32-weather-epd-assets.

const uint8_t *getWiFiBitmap16(int rssi);

// 64x64 daily forecast icon. Considers id, day/night, cloudiness,
// wind to pick a more specific icon than OWM's basic catagories.
const uint8_t *getForecastBitmap64(const owm_daily_t &daily);

// 196x196 current-conditions icon. Adds moonrise/moonset awareness
// for night variants.
const uint8_t *getCurrentConditionsBitmap196(const owm_current_t &current,
                                             const owm_daily_t   &today);

// 24x24 wind direction arrow. Precision (number of distinct icons)
// is selected at compile time via WIND_ICONS_* macros in config.h.
const uint8_t *getWindBitmap24(int windDeg);

#endif // __RENDER_ICON_SELECTORS_H__
