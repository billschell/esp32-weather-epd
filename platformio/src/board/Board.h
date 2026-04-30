#ifndef __BOARD_H__
#define __BOARD_H__

#include <cstdint>

class IndoorSensor;

struct PinMap
{
  uint8_t bat_adc;
  uint8_t bat_adc_enable;   // 0xFF if not used
  float   bat_calibration_factor;

  uint8_t epd_busy;
  uint8_t epd_cs;
  uint8_t epd_rst;
  uint8_t epd_dc;
  uint8_t epd_sck;
  uint8_t epd_miso;
  uint8_t epd_mosi;
  uint8_t epd_pwr;          // 0xFF if display has no power-control pin

  uint8_t bme_sda;
  uint8_t bme_scl;
  uint8_t bme_pwr;          // 0xFF if sensor has no power-control pin
  uint8_t bme_address;
};

class Board
{
public:
  virtual ~Board() = default;

  const PinMap& pins() const { return _pins; }

  // Board-specific quirk handled at the very start of setup().
  // Xiao S3: pause for upload window after non-deep-sleep reset
  // (USB CDC drops on deep sleep, so esptool needs a window to attach).
  // Firebeetle: no-op.
  virtual void prepareForUpload() = 0;

  // Drive the e-paper power rail. No-op on boards where the display
  // is hard-wired to 3V3 and there is no PIN_EPD_PWR.
  virtual void powerOnDisplay() = 0;
  virtual void powerOffDisplay() = 0;

  // Battery voltage in millivolts. Different ADC paths and calibration
  // per board (Xiao uses analogReadMilliVolts + enable pin; Firebeetle
  // uses the eFuse-calibrated ESP-IDF ADC API).
  virtual uint32_t readBatteryVoltage() = 0;

  // Returns the board's indoor temp/humidity sensor. Boards without one
  // return a NullSensor whose read() always reports NoSensor (the call
  // site in main.cpp branches on the result rather than asking the
  // board "do you have a sensor?").
  virtual IndoorSensor& indoorSensor() = 0;

  // Drive the built-in LED to its inactive state and hold it across
  // deep sleep. LED pin and polarity differ per board, so each board
  // implements this. Boards whose LED is off by default can no-op it.
  virtual void disableBuiltinLed() = 0;

  // Check whether the user has requested configuration mode (e.g. by
  // holding a button at boot). If so, enter the blocking config portal
  // and never return (device restarts after the user saves settings).
  // Boards without a config button implement this as a no-op.
  virtual void checkConfigPortal() = 0;

protected:
  explicit Board(const PinMap& pins) : _pins(pins) {}

private:
  const PinMap _pins;
};

#endif // __BOARD_H__
