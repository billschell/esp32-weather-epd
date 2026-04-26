#ifndef __WEATHER_ALERTS_H__
#define __WEATHER_ALERTS_H__

#include <vector>
#include <Arduino.h>

#include "api_response.h"

// Categories an OWM alert is bucketed into. The string-matching pass that
// produces a category lives in getAlertCategory(); the display widgets use
// the category to pick an icon (see getAlertBitmap32 / getAlertBitmap48).
enum alert_category {
  NOT_FOUND = -1,
  SMOG,
  SMOKE,
  FOG,
  METEOR,
  NUCLEAR,
  BIOHAZARD,
  EARTHQUAKE,
  TSUNAMI,
  FIRE,
  HEAT,
  WINTER,
  LIGHTNING,
  SANDSTORM,
  FLOOD,
  VOLCANO,
  AIR_QUALITY,
  TORNADO,
  SMALL_CRAFT_ADVISORY,
  GALE_WARNING,
  STORM_WARNING,
  HURRICANE_WARNING,
  HURRICANE,
  DUST,
  STRONG_WIND
};

// Urgency level inferred from event-string keywords (region-specific keywords
// from ALERT_URGENCY in the locale header). Returns -1 if none match.
int eventUrgency(const String &event);

// Mark less-relevant alerts in ignore_list[] so the renderer shows at most
// 2: most-urgent-per-tag, then most-recently-issued. Mutates resp in-place
// (lowercases event and tags, truncates extra info after first ',', '.', '(').
void filterAlerts(std::vector<owm_alerts_t> &resp, int *ignore_list);

// Categorize an alert by searching the event string for terminology defined
// in the locale header (TERM_* arrays). Returns NOT_FOUND if no match.
enum alert_category getAlertCategory(const owm_alerts_t &alert);

// 32x32 / 48x48 icon for the alert's category (warning triangle if NOT_FOUND).
const uint8_t *getAlertBitmap32(const owm_alerts_t &alert);
const uint8_t *getAlertBitmap48(const owm_alerts_t &alert);

#endif // __WEATHER_ALERTS_H__
