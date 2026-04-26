#include "alerts.h"

#include "_locale.h"               // TERM_*, ALERT_URGENCY
#include "icons/icons_32x32.h"
#include "icons/icons_48x48.h"
#include "render/text_utils.h"     // truncateExtraAlertInfo

namespace
{
  // Case-sensitive substring scan: does s contain any term in terminology?
  bool containsTerminology(const String &s, const std::vector<String> &terminology)
  {
    for (const String &term : terminology)
    {
      if (s.indexOf(term) >= 0) return true;
    }
    return false;
  }
}

int eventUrgency(const String &event)
{
  int urgency_lvl = -1;
  for (int i = 0; i < ALERT_URGENCY.size(); ++i)
  {
    if (event.indexOf(ALERT_URGENCY[i]) >= 0)
    {
      urgency_lvl = i;
    }
  }
  return urgency_lvl;
}

/* The display layout shows up to 2 alerts. If more than 2 are active we
 * try to show the most-urgent-per-tag, then the most-recently-issued.
 *
 * Algorithm:
 *  1. Lowercase event and tags on every alert.
 *  2. Within each tag group, drop the lower-urgency alerts (eventUrgency
 *     scores are region-specific keywords from ALERT_URGENCY).
 *  3. Keep only the first 2 surviving alerts (OWM returns them in
 *     most-recent-first order, so indices 0,1 are the newest).
 *  4. Truncate trailing extraneous info (anything after a ',', '.', '(').
 */
void filterAlerts(std::vector<owm_alerts_t> &resp, int *ignore_list)
{
  for (auto &alert : resp)
  {
    alert.event.toLowerCase();
    alert.tags.toLowerCase();
  }

  // Per-tag deduplication, preferring higher urgency.
  for (int i = 0; i < resp.size(); ++i)
  {
    if (ignore_list[i] == 1) continue;
    if (resp[i].tags.isEmpty()) continue; // unknown urgency, keep it

    for (int j = 0; j < resp.size(); ++j)
    {
      if (i != j && resp[i].tags == resp[j].tags)
      {
        if (eventUrgency(resp[i].event) >= eventUrgency(resp[j].event))
        {
          ignore_list[j] = 1;
        }
      }
    }
  }

  // Cap to 2 most recent.
  int valid_cnt = 0;
  for (int i = 0; i < resp.size(); ++i)
  {
    if (valid_cnt < 2 && !ignore_list[i]) ++valid_cnt;
    else                                  ignore_list[i] = 1;
  }

  for (auto &alert : resp)
  {
    truncateExtraAlertInfo(alert.event);
  }
}

/* Map alert event text to an enum category by scanning for locale-specific
 * keyword groups (TERM_* arrays). The first matching group wins, so the
 * order of the if-chain is the priority order.
 */
enum alert_category getAlertCategory(const owm_alerts_t &alert)
{
  if (containsTerminology(alert.event, TERM_SMOG))                 return alert_category::SMOG;
  if (containsTerminology(alert.event, TERM_SMOKE))                return alert_category::SMOKE;
  if (containsTerminology(alert.event, TERM_FOG))                  return alert_category::FOG;
  if (containsTerminology(alert.event, TERM_METEOR))               return alert_category::METEOR;
  if (containsTerminology(alert.event, TERM_NUCLEAR))              return alert_category::NUCLEAR;
  if (containsTerminology(alert.event, TERM_BIOHAZARD))            return alert_category::BIOHAZARD;
  if (containsTerminology(alert.event, TERM_EARTHQUAKE))           return alert_category::EARTHQUAKE;
  if (containsTerminology(alert.event, TERM_TSUNAMI))              return alert_category::TSUNAMI;
  if (containsTerminology(alert.event, TERM_FIRE))                 return alert_category::FIRE;
  if (containsTerminology(alert.event, TERM_HEAT))                 return alert_category::HEAT;
  if (containsTerminology(alert.event, TERM_WINTER))               return alert_category::WINTER;
  if (containsTerminology(alert.event, TERM_LIGHTNING))            return alert_category::LIGHTNING;
  if (containsTerminology(alert.event, TERM_SANDSTORM))            return alert_category::SANDSTORM;
  if (containsTerminology(alert.event, TERM_FLOOD))                return alert_category::FLOOD;
  if (containsTerminology(alert.event, TERM_VOLCANO))              return alert_category::VOLCANO;
  if (containsTerminology(alert.event, TERM_AIR_QUALITY))          return alert_category::AIR_QUALITY;
  if (containsTerminology(alert.event, TERM_TORNADO))              return alert_category::TORNADO;
  if (containsTerminology(alert.event, TERM_SMALL_CRAFT_ADVISORY)) return alert_category::SMALL_CRAFT_ADVISORY;
  if (containsTerminology(alert.event, TERM_GALE_WARNING))         return alert_category::GALE_WARNING;
  if (containsTerminology(alert.event, TERM_STORM_WARNING))        return alert_category::STORM_WARNING;
  if (containsTerminology(alert.event, TERM_HURRICANE_WARNING))    return alert_category::HURRICANE_WARNING;
  if (containsTerminology(alert.event, TERM_HURRICANE))            return alert_category::HURRICANE;
  if (containsTerminology(alert.event, TERM_DUST))                 return alert_category::DUST;
  if (containsTerminology(alert.event, TERM_STRONG_WIND))          return alert_category::STRONG_WIND;
  return alert_category::NOT_FOUND;
}

const uint8_t *getAlertBitmap32(const owm_alerts_t &alert)
{
  switch (getAlertCategory(alert))
  {
  case NOT_FOUND:            return warning_icon_32x32;
  case SMOG:                 return wi_smog_32x32;
  case SMOKE:                return wi_smoke_32x32;
  case FOG:                  return wi_fog_32x32;
  case METEOR:               return wi_meteor_32x32;
  case NUCLEAR:              return ionizing_radiation_symbol_32x32;
  case BIOHAZARD:            return biological_hazard_symbol_32x32;
  case EARTHQUAKE:           return wi_earthquake_32x32;
  case TSUNAMI:              return wi_tsunami_32x32;
  case FIRE:                 return wi_fire_32x32;
  case HEAT:                 return wi_thermometer_32x32;
  case WINTER:               return wi_snowflake_cold_32x32;
  case LIGHTNING:            return wi_lightning_32x32;
  case SANDSTORM:            return wi_sandstorm_32x32;
  case FLOOD:                return wi_flood_32x32;
  case VOLCANO:              return wi_volcano_32x32;
  case AIR_QUALITY:          return wi_dust_32x32;
  case TORNADO:              return wi_tornado_32x32;
  case SMALL_CRAFT_ADVISORY: return wi_small_craft_advisory_32x32;
  case GALE_WARNING:         return wi_gale_warning_32x32;
  case STORM_WARNING:        return wi_storm_warning_32x32;
  case HURRICANE_WARNING:    return wi_hurricane_warning_32x32;
  case HURRICANE:            return wi_hurricane_32x32;
  case DUST:                 return wi_dust_32x32;
  case STRONG_WIND:          return wi_strong_wind_32x32;
  default:                   return wi_na_48x48; // unreachable
  }
}

const uint8_t *getAlertBitmap48(const owm_alerts_t &alert)
{
  switch (getAlertCategory(alert))
  {
  case NOT_FOUND:            return warning_icon_48x48;
  case SMOG:                 return wi_smog_48x48;
  case SMOKE:                return wi_smoke_48x48;
  case FOG:                  return wi_fog_48x48;
  case METEOR:               return wi_meteor_48x48;
  case NUCLEAR:              return ionizing_radiation_symbol_48x48;
  case BIOHAZARD:            return biological_hazard_symbol_48x48;
  case EARTHQUAKE:           return wi_earthquake_48x48;
  case TSUNAMI:              return wi_tsunami_48x48;
  case FIRE:                 return wi_fire_48x48;
  case HEAT:                 return wi_thermometer_48x48;
  case WINTER:               return wi_snowflake_cold_48x48;
  case LIGHTNING:            return wi_lightning_48x48;
  case SANDSTORM:            return wi_sandstorm_48x48;
  case FLOOD:                return wi_flood_48x48;
  case VOLCANO:              return wi_volcano_48x48;
  case AIR_QUALITY:          return wi_dust_48x48;
  case TORNADO:              return wi_tornado_48x48;
  case SMALL_CRAFT_ADVISORY: return wi_small_craft_advisory_48x48;
  case GALE_WARNING:         return wi_gale_warning_48x48;
  case STORM_WARNING:        return wi_storm_warning_48x48;
  case HURRICANE_WARNING:    return wi_hurricane_warning_48x48;
  case HURRICANE:            return wi_hurricane_48x48;
  case DUST:                 return wi_dust_48x48;
  case STRONG_WIND:          return wi_strong_wind_48x48;
  default:                   return wi_na_48x48; // unreachable
  }
}
