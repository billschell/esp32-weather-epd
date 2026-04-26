/* Renderer declarations for esp32-weather-epd.
 * Copyright (C) 2022-2024  Luke Marzen
 */

#ifndef __RENDERER_H__
#define __RENDERER_H__

#include <vector>
#include <Arduino.h>
#include <time.h>

#include "api_response.h"
#include "config.h"

// Display panel size constants used by widget layout math.
#if defined(DISP_BW_V2) || defined(DISP_3C_B) || defined(DISP_7C_F)
  #define DISP_WIDTH  800
  #define DISP_HEIGHT 480
#endif
#ifdef DISP_BW_V1
  #define DISP_WIDTH  640
  #define DISP_HEIGHT 384
#endif

// Pull in the new render-layer headers so existing consumers that
// #include "renderer.h" pick up the global display, init/powerOff,
// alignment_t, drawString helpers, etc., without code changes. Phase 2c
// will replace the extern global with a Display class.
#include "render/Display.h"
#include "render/string_metrics.h"

// Widget free-function signatures (unchanged from the original layout).
void drawCurrentConditions(const owm_current_t &current,
                           const owm_daily_t &today,
                           const owm_resp_air_pollution_t &owm_air_pollution,
                           float inTemp, float inHumidity);
void drawForecast(owm_daily_t *const daily, tm timeInfo);
void drawAlerts(std::vector<owm_alerts_t> &alerts,
                const String &city, const String &date);
void drawLocationDate(const String &city, const String &date);
void drawOutlookGraph(owm_hourly_t *const hourly, tm timeInfo);
void drawStatusBar(const String &statusStr, const String &refreshTimeStr,
                   int rssi, uint32_t batVoltage);
void drawError(const uint8_t *bitmap_196x196,
               const String &errMsgLn1, const String &errMsgLn2 = "");

#endif
