#include "FirebeetleBoard.h"

#include <Arduino.h>
#include <driver/gpio.h>
#include <esp_adc_cal.h>

#include "../../include/config.h"
#include "../sensors/Bme280Sensor.h"

namespace
{
  constexpr PinMap FIREBEETLE_PINS = {
      .bat_adc                 = A2,    // A0 for micro-usb firebeetle
      .bat_adc_enable          = 0xFF,  // not used on firebeetle
      .bat_calibration_factor  = 1.0f,  // not used on firebeetle
      .epd_busy                = 14,    // 5 for micro-usb firebeetle
      .epd_cs                  = 13,
      .epd_rst                 = 21,
      .epd_dc                  = 22,
      .epd_sck                 = 18,
      .epd_miso                = 19,    // SPI MISO unused by display
      .epd_mosi                = 23,
      .epd_pwr                 = 26,    // irrelevant if hard-wired to 3V3
      .bme_sda                 = 17,
      .bme_scl                 = 16,
      .bme_pwr                 = 4,     // irrelevant if hard-wired to 3V3
      .bme_address             = 0x76,  // try 0x77 if sensor not detected
  };

  // Indoor sensor instance. Constructed from FIREBEETLE_PINS values
  // (constexpr, constant-initialized) so static-init order is safe
  // within this TU.
  Bme280Sensor s_indoor_sensor(FIREBEETLE_PINS.bme_sda,
                               FIREBEETLE_PINS.bme_scl,
                               FIREBEETLE_PINS.bme_pwr,
                               FIREBEETLE_PINS.bme_address);
}

// See note in XiaoS3Board.cpp re: file-scope display global.
const uint8_t PIN_BAT_ADC                  = FIREBEETLE_PINS.bat_adc;
const uint8_t PIN_BAT_ADC_ENABLE           = FIREBEETLE_PINS.bat_adc_enable;
const float_t BATTERY_CALIBRATION_FACTOR   = FIREBEETLE_PINS.bat_calibration_factor;
const uint8_t PIN_EPD_BUSY                 = FIREBEETLE_PINS.epd_busy;
const uint8_t PIN_EPD_CS                   = FIREBEETLE_PINS.epd_cs;
const uint8_t PIN_EPD_RST                  = FIREBEETLE_PINS.epd_rst;
const uint8_t PIN_EPD_DC                   = FIREBEETLE_PINS.epd_dc;
const uint8_t PIN_EPD_SCK                  = FIREBEETLE_PINS.epd_sck;
const uint8_t PIN_EPD_MISO                 = FIREBEETLE_PINS.epd_miso;
const uint8_t PIN_EPD_MOSI                 = FIREBEETLE_PINS.epd_mosi;
const uint8_t PIN_EPD_PWR                  = FIREBEETLE_PINS.epd_pwr;
const uint8_t PIN_BME_SDA                  = FIREBEETLE_PINS.bme_sda;
const uint8_t PIN_BME_SCL                  = FIREBEETLE_PINS.bme_scl;
const uint8_t PIN_BME_PWR                  = FIREBEETLE_PINS.bme_pwr;
const uint8_t BME_ADDRESS                  = FIREBEETLE_PINS.bme_address;

FirebeetleBoard::FirebeetleBoard() : Board(FIREBEETLE_PINS) {}

IndoorSensor& FirebeetleBoard::indoorSensor() { return s_indoor_sensor; }

void FirebeetleBoard::checkConfigPortal() { /* no config button on Firebeetle */ }

void FirebeetleBoard::disableBuiltinLed()
{
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  gpio_hold_en(static_cast<gpio_num_t>(LED_BUILTIN));
  gpio_deep_sleep_hold_en();
}

void FirebeetleBoard::prepareForUpload()
{
  // Firebeetle uses an external USB-UART chip; deep sleep doesn't drop
  // it, so no upload window is required.
}

void FirebeetleBoard::powerOnDisplay()
{
  pinMode(pins().epd_pwr, OUTPUT);
  digitalWrite(pins().epd_pwr, HIGH);
}

void FirebeetleBoard::powerOffDisplay()
{
  // display.hibernate() in renderer handles the controller; this would
  // additionally cut the rail if the EPD_PWR pin is wired through a
  // transistor. No-op here since the existing code never drove it LOW.
}

uint32_t FirebeetleBoard::readBatteryVoltage()
{
  esp_adc_cal_characteristics_t adc_chars;
  // __attribute__((unused)) silences the warning when DEBUG_LEVEL == 0.
  esp_adc_cal_value_t val_type __attribute__((unused));
  adc_power_acquire();
  uint16_t adc_val = analogRead(pins().bat_adc);
  adc_power_release();

  // Use eFuse ADC calibration bits for accurate voltage readings.
  // FireBeetle 2 ESP32-E V1.0 has 12-bit ADC at 11dB attenuation,
  // measurable input range 150 mV to 2450 mV.
  val_type = esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_11db,
                                      ADC_WIDTH_BIT_12, 1100, &adc_chars);

#if DEBUG_LEVEL >= 1
  if (val_type == ESP_ADC_CAL_VAL_EFUSE_VREF)
    Serial.println("[debug] ADC Cal eFuse Vref");
  else if (val_type == ESP_ADC_CAL_VAL_EFUSE_TP)
    Serial.println("[debug] ADC Cal Two Point");
  else
    Serial.println("[debug] ADC Cal Default");
#endif

  uint32_t batteryVoltage = esp_adc_cal_raw_to_voltage(adc_val, &adc_chars);
  // FireBeetle 2 ESP32-E V1.0 uses a 1M+1M voltage divider, so double it.
  batteryVoltage *= 2;
  return batteryVoltage;
}
