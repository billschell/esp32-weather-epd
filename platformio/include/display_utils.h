/* Display helper utility declarations for esp32-weather-epd.
 * Copyright (C) 2022-2024  Luke Marzen
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef __DISPLAY_UTILS_H__
#define __DISPLAY_UTILS_H__

#include <vector>
#include <time.h>
#include "api_response.h"

// Functions previously declared here have moved to focused headers as
// part of the Phase 2 render decomposition. They are re-exported below
// so existing consumers that #include "display_utils.h" don't have to
// change in this commit; subsequent commits will migrate consumers to
// the specific headers and shrink this facade.
#include "render/text_utils.h"
#include "render/descriptors.h"
#include "weather/alerts.h"

uint32_t readBatteryVoltage();
uint32_t calcBatPercent(uint32_t v, uint32_t minv, uint32_t maxv);
const uint8_t *getBatBitmap24(uint32_t batPercent);
const uint8_t *getWiFiBitmap16(int rssi);
const uint8_t *getForecastBitmap64(const owm_daily_t &daily);
const uint8_t *getCurrentConditionsBitmap196(const owm_current_t &current,
                                             const owm_daily_t   &today);
const uint8_t *getWindBitmap24(int windDeg);
void printHeapUsage();
void disableBuiltinLED();

#endif

