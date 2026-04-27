#ifndef __SENSORS_BME280_SENSOR_H__
#define __SENSORS_BME280_SENSOR_H__

#include <cstdint>
#include "IndoorSensor.h"

// Adafruit BME280 wrapper. Header is intentionally lean (no Adafruit
// includes) so other files can reference Bme280Sensor without pulling
// in the lib. Only Bme280Sensor.cpp includes <Adafruit_BME280.h>, and
// that .cpp is excluded from any build env whose lib_deps don't have
// the Adafruit BME280 lib (see build_src_filter in platformio.ini).
class Bme280Sensor : public IndoorSensor
{
public:
  Bme280Sensor(uint8_t sda, uint8_t scl, uint8_t pwr, uint8_t i2c_address);
  IndoorReadResult read(float& tempCelsius, float& humidityPct) override;

private:
  uint8_t _sda;
  uint8_t _scl;
  uint8_t _pwr;
  uint8_t _address;
};

#endif // __SENSORS_BME280_SENSOR_H__
