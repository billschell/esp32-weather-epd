#ifndef __POWER_BATTERY_H__
#define __POWER_BATTERY_H__

#include <cstdint>

// Battery helpers for the wake cycle. Phase 1 left readBatteryVoltage as
// a thin facade that delegates to Board::readBatteryVoltage(); Phase 4
// will turn this header into a Battery class that owns voltage->percent
// classification and the deep-sleep policy. For now these are free
// functions matching the original API.

// Battery voltage in millivolts (delegates to the active Board).
uint32_t readBatteryVoltage();

// Sigmoidal voltage->percent conversion (LGPLv3 from rlogiacco/BatterySense).
uint32_t calcBatPercent(uint32_t v, uint32_t minv, uint32_t maxv);

// Returns a pointer to the 24x24 battery icon for the given percentage.
const uint8_t *getBatBitmap24(uint32_t batPercent);

#endif // __POWER_BATTERY_H__
