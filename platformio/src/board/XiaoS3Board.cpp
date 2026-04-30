#include "XiaoS3Board.h"

#include <Arduino.h>
#include <esp_system.h>

#include "../../include/config.h"
#include "../config_ui/wx_config_server.h"
#include "../config_ui/wx_epaper_config.h"
#include "../sensors/NullSensor.h"
#include "render/Display.h"

namespace
{
  // Xiao S3 / EE04 has no indoor sensor; NullSensor::read() always
  // returns NoSensor so the status bar stays clean.
  NullSensor s_indoor_sensor;

  constexpr PinMap XIAO_S3_PINS = {
      .bat_adc                 = A0,
      .bat_adc_enable          = 6,
      .bat_calibration_factor  = 1.4f,
      .epd_busy                = 4,    // D3
      .epd_cs                  = 44,   // D7
      .epd_rst                 = 38,   // D11
      .epd_dc                  = 10,   // D16
      .epd_sck                 = 8,    // D8
      .epd_miso                = 10,   // D9 (SPI MISO unused by display)
      .epd_mosi                = 11,   // D10
      .epd_pwr                 = 0xFF, // not wired on EE04
      .bme_sda                 = 5,    // unused
      .bme_scl                 = 5,    // unused
      .bme_pwr                 = 0xFF, // unused
      .bme_address             = 0x76, // unused
  };
}

// Pin externs consumed by the file-scope GxEPD2 display global in
// renderer.cpp. Defined here (rather than config.cpp) so they live in
// the only board-source file that gets compiled for this env.
const uint8_t PIN_BAT_ADC                  = XIAO_S3_PINS.bat_adc;
const uint8_t PIN_BAT_ADC_ENABLE           = XIAO_S3_PINS.bat_adc_enable;
const float_t BATTERY_CALIBRATION_FACTOR   = XIAO_S3_PINS.bat_calibration_factor;
const uint8_t PIN_EPD_BUSY                 = XIAO_S3_PINS.epd_busy;
const uint8_t PIN_EPD_CS                   = XIAO_S3_PINS.epd_cs;
const uint8_t PIN_EPD_RST                  = XIAO_S3_PINS.epd_rst;
const uint8_t PIN_EPD_DC                   = XIAO_S3_PINS.epd_dc;
const uint8_t PIN_EPD_SCK                  = XIAO_S3_PINS.epd_sck;
const uint8_t PIN_EPD_MISO                 = XIAO_S3_PINS.epd_miso;
const uint8_t PIN_EPD_MOSI                 = XIAO_S3_PINS.epd_mosi;
const uint8_t PIN_EPD_PWR                  = XIAO_S3_PINS.epd_pwr;
const uint8_t PIN_BME_SDA                  = XIAO_S3_PINS.bme_sda;
const uint8_t PIN_BME_SCL                  = XIAO_S3_PINS.bme_scl;
const uint8_t PIN_BME_PWR                  = XIAO_S3_PINS.bme_pwr;
const uint8_t BME_ADDRESS                  = XIAO_S3_PINS.bme_address;

XiaoS3Board::XiaoS3Board() : Board(XIAO_S3_PINS) {}

IndoorSensor& XiaoS3Board::indoorSensor() { return s_indoor_sensor; }

void XiaoS3Board::disableBuiltinLed()
{
  // LED on GPIO21 is off by default after reset; no action needed.
}

void XiaoS3Board::checkConfigPortal()
{
  pinMode(CONFIG_TRIGGER_PIN, INPUT_PULLUP);
  if (digitalRead(CONFIG_TRIGGER_PIN) == LOW)
  {
    {
      Display disp;
      drawConfigScreen(disp.gx(), AP_SSID, AP_IP);
    }  // Display dtor hibernates the panel before WiFi AP claims the bus
    runConfigPortal();   // blocking — restarts device after user saves
  }
}

void XiaoS3Board::prepareForUpload()
{
  // On the XIAO ESP32-S3 with native USB CDC, entering deep sleep powers
  // down the USB peripheral and drops the CDC endpoint. esptool's auto-
  // bootloader handshake needs that endpoint alive, so once the firmware
  // has slept, uploads fail. On any non-deep-sleep reset (power-on, RST
  // button, crash) pause here long enough for a human to start an upload
  // before the normal cycle runs and the device sleeps again. Timer wakes
  // from deep sleep skip the delay so battery behavior is unchanged.
  if (esp_reset_reason() != ESP_RST_DEEPSLEEP)
  {
    Serial.println("Upload window: 10s before normal boot...");
    delay(10000);
  }
}

void XiaoS3Board::powerOnDisplay()
{
  // EE04 has no display power-control pin; display is always powered.
}

void XiaoS3Board::powerOffDisplay()
{
  // EE04 has no display power-control pin; display.hibernate() handles it.
}

uint32_t XiaoS3Board::readBatteryVoltage()
{
  analogReadResolution(12);
  pinMode(pins().bat_adc, INPUT);
  pinMode(pins().bat_adc_enable, OUTPUT);
  digitalWrite(pins().bat_adc_enable, HIGH);
  delay(5); // allow divider to settle before first sample

  // Retry until we get a plausible reading. "Plausible" means ≥ half the
  // critical-low threshold (3000 mV / 2 divider = 1500 mV at the ADC pin);
  // anything lower is a transient or unsettled reading, not a real voltage.
  // Without this guard the loop exits on the first non-zero sample, so a
  // 10 mV glitch (USB noise, slow transistor turn-on) causes a false alert.
  static constexpr int MIN_PLAUSIBLE_ADC_MV = 1400;
  int adc_val = 0;
  for (int i = 0; i < 10; i++)
  {
    adc_val = analogReadMilliVolts(pins().bat_adc);
    if (adc_val >= MIN_PLAUSIBLE_ADC_MV) break;
    delay(2);
  }
  digitalWrite(pins().bat_adc_enable, LOW);
  uint32_t batteryVoltage = (uint32_t)adc_val * 2; // 2:1 voltage divider

#if DEBUG_LEVEL >= 1
  Serial.printf("[debug] XIAO ESP32-S3 ADC raw: %d, Battery voltage: %d mV\r\n",
                adc_val, batteryVoltage);
#endif
  return batteryVoltage;
}
