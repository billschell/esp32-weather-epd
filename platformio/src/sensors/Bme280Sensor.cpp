#include "Bme280Sensor.h"

#include <cmath>
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BME280.h>
#include <Adafruit_Sensor.h>

Bme280Sensor::Bme280Sensor(uint8_t sda, uint8_t scl, uint8_t pwr,
                           uint8_t address)
  : _sda(sda), _scl(scl), _pwr(pwr), _address(address)
{
}

IndoorReadResult Bme280Sensor::read(float& temp, float& humidity)
{
  pinMode(_pwr, OUTPUT);
  digitalWrite(_pwr, HIGH);

  // Local TwoWire on bus 0 mirrors the original procedural sequence
  // (TwoWire I2C_bme = TwoWire(0); I2C_bme.begin(...); bme.begin(addr,
  // &I2C_bme)) so init order and bus state match what was on hardware.
  TwoWire I2C_bme = TwoWire(0);
  Adafruit_BME280 bme;
  I2C_bme.begin(_sda, _scl, 100000);  // 100 kHz

  IndoorReadResult result;
  if (bme.begin(_address, &I2C_bme))
  {
    temp     = bme.readTemperature();   // Celsius
    humidity = bme.readHumidity();      // %
    result = (std::isnan(temp) || std::isnan(humidity))
           ? IndoorReadResult::ReadFailed
           : IndoorReadResult::Ok;
  }
  else
  {
    result = IndoorReadResult::NotDetected;
  }

  digitalWrite(_pwr, LOW);
  return result;
}
