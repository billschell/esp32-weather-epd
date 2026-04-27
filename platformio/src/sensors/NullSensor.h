#ifndef __SENSORS_NULL_SENSOR_H__
#define __SENSORS_NULL_SENSOR_H__

#include "IndoorSensor.h"

// Used by boards that have no indoor sensor (e.g. the Xiao S3 + EE04
// integrated display). Always returns NoSensor so the caller can
// distinguish "no sensor" from "sensor present but failed".
class NullSensor : public IndoorSensor
{
public:
  IndoorReadResult read(float&, float&) override
  {
    return IndoorReadResult::NoSensor;
  }
};

#endif // __SENSORS_NULL_SENSOR_H__
