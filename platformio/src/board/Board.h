#ifndef __BOARD_H__
#define __BOARD_H__

#include <cstdint>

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

  // True if the board has an indoor temp/humidity sensor wired up.
  // Phase 4 will replace this with an IndoorSensor interface; for now
  // the BME280 read site in main.cpp still uses a #if to handle the
  // Adafruit_BME280 type's compile-time availability.
  virtual bool hasIndoorSensor() const = 0;

  // Drive the built-in LED low and hold it across deep sleep so the
  // board doesn't draw an extra mA via the LED. Called once in the
  // wake cycle just after boot. Default impl uses Arduino's
  // LED_BUILTIN macro; override per-board if the LED needs different
  // handling (or doesn't exist).
  virtual void disableBuiltinLed();

protected:
  explicit Board(const PinMap& pins) : _pins(pins) {}

private:
  const PinMap _pins;
};

#endif // __BOARD_H__
