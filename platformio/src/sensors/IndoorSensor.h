#ifndef __SENSORS_INDOOR_SENSOR_H__
#define __SENSORS_INDOOR_SENSOR_H__

// Result of a single indoor temp/humidity read. The 4-state enum
// preserves the three distinct status-bar behaviors the original
// procedural code had:
//   Ok           -> "BME ... success" log only, no status line.
//   NoSensor     -> board has no indoor sensor wired (NullSensor).
//                   Status bar stays clean -- no "BME NOT FOUND" noise
//                   on hardware that was never expected to have one.
//   NotDetected  -> sensor pins are wired but I2C didn't respond.
//                   Status bar shows "BME NOT FOUND" so the user knows
//                   their sensor is broken / disconnected / wrong addr.
//   ReadFailed   -> sensor responded but returned NaN. Status bar
//                   shows "BME READ FAILED".
enum class IndoorReadResult
{
  Ok,
  NoSensor,
  NotDetected,
  ReadFailed
};

class IndoorSensor
{
public:
  virtual ~IndoorSensor() = default;

  // Read indoor temperature (degrees Celsius) and humidity (percent)
  // into the supplied out-params. On any non-Ok result the out-params
  // are left untouched (caller should initialize them to NAN before
  // the call so a missing sensor renders as a dash).
  virtual IndoorReadResult read(float& tempCelsius, float& humidityPct) = 0;
};

#endif // __SENSORS_INDOOR_SENSOR_H__
