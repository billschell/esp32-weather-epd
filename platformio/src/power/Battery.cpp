#include "Battery.h"

#include <cmath>
#include <Arduino.h>          // PROGMEM for the icon arrays

#include "board/Board.h"
#include "board/BoardFactory.h"
#include "icons/icons_24x24.h"

uint32_t readBatteryVoltage()
{
  return BoardFactory::instance().readBatteryVoltage();
}

/* Battery percentage from voltage via symmetric sigmoidal approximation
 * (LGPLv3 from https://github.com/rlogiacco/BatterySense).
 *
 * Curve fitted at https://www.desmos.com/calculator/7m9lu26vpy
 *   c - c / (1 + k*x/v)^3
 *
 * Three sets of constants are kept commented for tuning; "normal" is
 * the active formulation.
 */
uint32_t calcBatPercent(uint32_t v, uint32_t minv, uint32_t maxv)
{
  // slow
  //uint32_t p = 110 - (110 / (1 + pow(1.468 * (v - minv)/(maxv - minv), 6)));
  // steep
  //uint32_t p = 102 - (102 / (1 + pow(1.621 * (v - minv)/(maxv - minv), 8.1)));
  // normal
  uint32_t p = 105 - (105 / (1 + pow(1.724 * (v - minv)/(maxv - minv), 5.5)));
  return p >= 100 ? 100 : p;
}

const uint8_t *getBatBitmap24(uint32_t batPercent)
{
  if      (batPercent >= 93) return battery_full_90deg_24x24;
  else if (batPercent >= 79) return battery_6_bar_90deg_24x24;
  else if (batPercent >= 65) return battery_5_bar_90deg_24x24;
  else if (batPercent >= 50) return battery_4_bar_90deg_24x24;
  else if (batPercent >= 36) return battery_3_bar_90deg_24x24;
  else if (batPercent >= 22) return battery_2_bar_90deg_24x24;
  else if (batPercent >= 8)  return battery_1_bar_90deg_24x24;
  else                       return battery_0_bar_90deg_24x24;
}
