/* Display helper utility declarations for esp32-weather-epd.
 * Copyright (C) 2022-2024  Luke Marzen
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef __DISPLAY_UTILS_H__
#define __DISPLAY_UTILS_H__

// This header is now a thin facade that re-exports the focused modules
// the original display_utils.cpp was decomposed into. Existing consumers
// (main.cpp, renderer.cpp, client_utils.cpp) continue to work without
// touching their includes; new code should include the specific headers
// directly. A future commit will migrate consumers and delete this file.

#include "render/text_utils.h"
#include "render/descriptors.h"
#include "render/icon_selectors.h"
#include "weather/alerts.h"
#include "power/Battery.h"

#endif
