/* Renderer declarations for esp32-weather-epd.
 * Copyright (C) 2022-2024  Luke Marzen
 */

#ifndef __RENDERER_H__
#define __RENDERER_H__

// Renderer is now a thin facade re-exporting the per-widget headers
// and the underlying drawing primitives. Existing consumers that
// #include "renderer.h" pick up everything they need transitively.
// Phase 5 will replace the free-function widgets with classes
// orchestrated by a Layout.
#include "render/Display.h"
#include "render/string_metrics.h"

#include "render/widgets/CurrentConditions.h"
#include "render/widgets/Forecast.h"
#include "render/widgets/Alerts.h"
#include "render/widgets/LocationDate.h"
#include "render/widgets/OutlookGraph.h"
#include "render/widgets/StatusBar.h"
#include "render/widgets/ErrorScreen.h"

#endif
