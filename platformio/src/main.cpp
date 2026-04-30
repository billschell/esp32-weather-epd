/* Main program for esp32-weather-epd.
 * Copyright (C) 2022-2024  Luke Marzen
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <Arduino.h>
#include <Preferences.h>
#include <time.h>
#include <WiFi.h>
#include <Wire.h>

#include "_locale.h"
#include "api_response.h"
#include "board/Board.h"
#include "board/BoardFactory.h"
#include "client_utils.h"
#include "config.h"
#include "config/Config.h"
#include "display_utils.h"
#include "icons/icons_196x196.h"
#include "render/Layout.h"
#include "renderer.h"
#include "sensors/IndoorSensor.h"
#if defined(USE_HTTPS_WITH_CERT_VERIF) || defined(USE_HTTPS_WITH_CERT_VERIF)
  #include <WiFiClientSecure.h>
#endif
#ifdef USE_HTTPS_WITH_CERT_VERIF
  #include "cert.h"
#endif

// too large to allocate locally on stack
static owm_resp_onecall_t       owm_onecall;
static owm_resp_air_pollution_t owm_air_pollution;

Preferences prefs;

struct WeatherFetchResult
{
  tm   timeInfo       = {};
  int  wifiRSSI       = 0;
  bool timeConfigured = false;
};

// Forward declarations
static uint32_t        checkBattery();
static WeatherFetchResult fetchWeatherData(unsigned long& startTime);
static int             connectWiFi(unsigned long& startTime, tm& timeInfo);
static bool            syncTime(unsigned long& startTime, tm& timeInfo);
void                   beginDeepSleep(unsigned long& startTime, tm* timeInfo);
static void            readIndoorSensor(Board& board, float& inTemp,
                                        float& inHumidity, String& statusStr);
static void            renderDisplay(WeatherFetchResult& data,
                                     uint32_t batteryVoltage,
                                     float inTemp, float inHumidity,
                                     const String& statusStr);

/* Program entry point.
 */
void setup()
{
  unsigned long startTime = millis();

  Board& board = BoardFactory::instance();
  board.disableBuiltinLed();

  Serial.begin(115200);
  delay(500); // give time for serial monitor to start
  board.checkConfigPortal(); // Xiao: check GPIO5 now, before the upload window
  board.prepareForUpload();

#if DEBUG_LEVEL >= 1
  Serial.println("\n\nESP32 Weather EPD Starting Up...\n");
  printHeapUsage();
#endif

  uint32_t batteryVoltage = checkBattery();
  WeatherFetchResult data = fetchWeatherData(startTime);

  float  inTemp     = NAN;
  float  inHumidity = NAN;
  String statusStr  = {};
  readIndoorSensor(board, inTemp, inHumidity, statusStr);

  renderDisplay(data, batteryVoltage, inTemp, inHumidity, statusStr);

  beginDeepSleep(startTime, &data.timeInfo);
} // end setup

/* This will never run
 */
void loop()
{
} // end loop

// Reads battery voltage; enters deep sleep if at or below the low
// threshold. Returns voltage in mV (UINT32_MAX when monitoring is off).
static uint32_t checkBattery()
{
#if !BATTERY_MONITORING
  return UINT32_MAX;
#else
  const Config& cfg = Config::instance();

  prefs.begin(NVS_NAMESPACE, false);
  uint32_t batteryVoltage = readBatteryVoltage();
  Serial.print(TXT_BATTERY_VOLTAGE);
  Serial.println(": " + String(batteryVoltage) + "mv");

  bool lowBat = prefs.getBool("lowBat", false);

  if (batteryVoltage <= cfg.lowBatteryVoltage())
  {
    if (!lowBat)
    {
      prefs.putBool("lowBat", true);
      prefs.end();
      {
        Display disp;
        ErrorScreenWidget widget(battery_alert_0deg_196x196, TXT_LOW_BATTERY);
        do { widget.draw(disp); } while (disp.nextPage());
      }
    }
    else
    {
      prefs.end();
    }

    if (batteryVoltage <= cfg.critLowBatteryVoltage())
    {
      Serial.println(TXT_CRIT_LOW_BATTERY_VOLTAGE);
      Serial.println(TXT_HIBERNATING_INDEFINITELY_NOTICE);
      // no timer wakeup set — manual RST required
    }
    else if (batteryVoltage <= cfg.veryLowBatteryVoltage())
    {
      esp_sleep_enable_timer_wakeup(cfg.veryLowBatterySleepIntervalMin()
                                    * 60ULL * 1000000ULL);
      Serial.println(TXT_VERY_LOW_BATTERY_VOLTAGE);
      Serial.print(TXT_ENTERING_DEEP_SLEEP_FOR);
      Serial.println(" " + String(cfg.veryLowBatterySleepIntervalMin()) + "min");
    }
    else
    {
      esp_sleep_enable_timer_wakeup(cfg.lowBatterySleepIntervalMin()
                                    * 60ULL * 1000000ULL);
      Serial.println(TXT_LOW_BATTERY_VOLTAGE);
      Serial.print(TXT_ENTERING_DEEP_SLEEP_FOR);
      Serial.println(" " + String(cfg.lowBatterySleepIntervalMin()) + "min");
    }
    esp_deep_sleep_start();
  }

  if (lowBat)
    prefs.putBool("lowBat", false);
  prefs.end();
  return batteryVoltage;
#endif
}

// Fetches weather + air quality data, then kills WiFi.
// Enters deep sleep on any network or API failure.
static WeatherFetchResult fetchWeatherData(unsigned long& startTime)
{
  const Config& cfg = Config::instance();
  WeatherFetchResult result;

  result.wifiRSSI       = connectWiFi(startTime, result.timeInfo);
  result.timeConfigured = syncTime(startTime, result.timeInfo);

#ifdef USE_HTTP
  WiFiClient client;
#elif defined(USE_HTTPS_NO_CERT_VERIF)
  WiFiClientSecure client;
  client.setInsecure();
#elif defined(USE_HTTPS_WITH_CERT_VERIF)
  WiFiClientSecure client;
  client.setCACert(cert_Sectigo_RSA_Domain_Validation_Secure_Server_CA);
#endif

  int rxStatus = getOWMonecall(client, owm_onecall);
  if (rxStatus != HTTP_CODE_OK)
  {
    killWiFi();
    String statusStr = "One Call " + cfg.owmOnecallVersion() + " API";
    String tmpStr    = String(rxStatus, DEC) + ": " + getHttpResponsePhrase(rxStatus);
    {
      Display disp;
      ErrorScreenWidget widget(wi_cloud_down_196x196, statusStr, tmpStr);
      do { widget.draw(disp); } while (disp.nextPage());
    }
    beginDeepSleep(startTime, &result.timeInfo);
  }

  rxStatus = getOWMairpollution(client, owm_air_pollution);
  if (rxStatus != HTTP_CODE_OK)
  {
    killWiFi();
    String statusStr = "Air Pollution API";
    String tmpStr    = String(rxStatus, DEC) + ": " + getHttpResponsePhrase(rxStatus);
    {
      Display disp;
      ErrorScreenWidget widget(wi_cloud_down_196x196, statusStr, tmpStr);
      do { widget.draw(disp); } while (disp.nextPage());
    }
    beginDeepSleep(startTime, &result.timeInfo);
  }

  killWiFi();

#if INTUITIVE_MIN_MAX_TEMPERATURES
  computeIntuitiveMinMax(owm_onecall);
#endif

  return result;
}

// Connects to WiFi; enters deep sleep on failure. Returns RSSI in dBm.
static int connectWiFi(unsigned long& startTime, tm& timeInfo)
{
  int wifiRSSI = 0;
  wl_status_t wifiStatus = startWiFi(wifiRSSI);
  if (wifiStatus != WL_CONNECTED)
  {
    killWiFi();
    const char* msg = (wifiStatus == WL_NO_SSID_AVAIL)
                    ? TXT_NETWORK_NOT_AVAILABLE
                    : TXT_WIFI_CONNECTION_FAILED;
    Serial.println(msg);
    {
      Display disp;
      ErrorScreenWidget widget(wifi_x_196x196, msg);
      do { widget.draw(disp); } while (disp.nextPage());
    }
    beginDeepSleep(startTime, &timeInfo);
  }
#if DEBUG_LEVEL >= 1
  Serial.println("WiFi connected, strength: " + String(wifiRSSI) + "dBm");
#endif
  return wifiRSSI;
}

// Configures the timezone and blocks until SNTP sync completes.
// Enters deep sleep on failure. Returns true if time is reliable.
static bool syncTime(unsigned long& startTime, tm& timeInfo)
{
  const Config& cfg = Config::instance();
  configTzTime(cfg.timezone(), cfg.ntpServer1(), cfg.ntpServer2());
  bool timeConfigured = waitForSNTPSync(&timeInfo);
  if (!timeConfigured)
  {
    Serial.println(TXT_TIME_SYNCHRONIZATION_FAILED);
    killWiFi();
    {
      Display disp;
      ErrorScreenWidget widget(wi_time_4_196x196, TXT_TIME_SYNCHRONIZATION_FAILED);
      do { widget.draw(disp); } while (disp.nextPage());
    }
    beginDeepSleep(startTime, &timeInfo);
  }
#if DEBUG_LEVEL >= 1
  Serial.printf("Time synchronized: %02d:%02d:%02d\n",
                timeInfo.tm_hour, timeInfo.tm_min, timeInfo.tm_sec);
#endif
  return timeConfigured;
}

/* Put esp32 into ultra low-power deep sleep (<11uA).
 * Aligns wake time to the minute. Sleep times defined in config.cpp.
 */
void beginDeepSleep(unsigned long& startTime, tm* timeInfo)
{
  const Config& cfg = Config::instance();
  const int  bedTime  = cfg.bedTime();
  const int  wakeTime = cfg.wakeTime();
  const long sleepDurationMin = cfg.sleepDurationMin();

  if (!getLocalTime(timeInfo))
  {
    Serial.println(TXT_REFERENCING_OLDER_TIME_NOTICE);
  }

  uint64_t sleepDuration = 0;
  int extraHoursUntilWake = 0;
  int curHour = timeInfo->tm_hour;

  if (timeInfo->tm_min >= 58)
  { // if we are within 2 minutes of the next hour, then round up for the
    // purposes of bed time
    curHour = (curHour + 1) % 24;
    extraHoursUntilWake += 1;
  }

  if (bedTime < wakeTime && curHour >= bedTime && curHour < wakeTime)
  { // 0              B   v  W  24
    // |--------------zzzzZzz---|
    extraHoursUntilWake += wakeTime - curHour;
  }
  else if (bedTime > wakeTime && curHour < wakeTime)
  { // 0 v W               B    24
    // |zZz----------------zzzzz|
    extraHoursUntilWake += wakeTime - curHour;
  }
  else if (bedTime > wakeTime && curHour >= bedTime)
  { // 0   W               B  v 24
    // |zzz----------------zzzZz|
    extraHoursUntilWake += wakeTime - (curHour - 24);
  }
  else // disabled (bedTime == wakeTime) OR not past bedTime
  {
    extraHoursUntilWake = 0;
  }

  if (extraHoursUntilWake == 0)
  { // align wake time to nearest multiple of sleepDurationMin
    sleepDuration = sleepDurationMin * 60ULL
                    - ((timeInfo->tm_min % sleepDurationMin) * 60ULL
                        + timeInfo->tm_sec);
  }
  else
  { // align wake time to the hour
    sleepDuration = extraHoursUntilWake * 3600ULL
                    - (timeInfo->tm_min * 60ULL + timeInfo->tm_sec);
  }

  // if we are within 2 minutes of the next alignment.
  if (sleepDuration <= 120ULL)
  {
    sleepDuration += sleepDurationMin * 60ULL;
  }

  // add extra delay to compensate for esp32's with fast RTCs.
  sleepDuration += 10ULL;

#if DEBUG_LEVEL >= 1
  printHeapUsage();
#endif

  esp_sleep_enable_timer_wakeup(sleepDuration * 1000000ULL);
  Serial.print(TXT_AWAKE_FOR);
  Serial.println(" "  + String((millis() - startTime) / 1000.0, 3) + "s");
  Serial.print(TXT_ENTERING_DEEP_SLEEP_FOR);
  Serial.println(" " + String(sleepDuration) + "s");
  esp_deep_sleep_start();
} // end beginDeepSleep

// Polls the board's indoor sensor; sets statusStr on detection or read failure.
static void readIndoorSensor(Board& board, float& inTemp, float& inHumidity,
                             String& statusStr)
{
  Serial.print(String(TXT_READING_FROM) + " indoor sensor... ");
  switch (board.indoorSensor().read(inTemp, inHumidity))
  {
    case IndoorReadResult::Ok:
      Serial.println(TXT_SUCCESS);
      break;
    case IndoorReadResult::NoSensor:
      Serial.println("none");
      break;
    case IndoorReadResult::NotDetected:
      statusStr = "BME " + String(TXT_NOT_FOUND);
      Serial.println(statusStr);
      break;
    case IndoorReadResult::ReadFailed:
      statusStr = "BME " + String(TXT_READ_FAILED);
      Serial.println(statusStr);
      break;
  }
}

// Builds the widget layout and drives a full display refresh.
static void renderDisplay(WeatherFetchResult& data, uint32_t batteryVoltage,
                          float inTemp, float inHumidity, const String& statusStr)
{
  const Config& cfg = Config::instance();

  String refreshTimeStr;
  getRefreshTimeStr(refreshTimeStr, data.timeConfigured, &data.timeInfo);
  String dateStr;
  getDateStr(dateStr, &data.timeInfo);

  CurrentConditionsWidget w_current(owm_onecall.current, owm_onecall.daily[0],
                                    owm_air_pollution, inTemp, inHumidity);
  ForecastWidget          w_forecast(owm_onecall.daily, data.timeInfo);
  LocationDateWidget      w_locdate(cfg.cityString(), dateStr);
  OutlookGraphWidget      w_outlook(owm_onecall.hourly, data.timeInfo);
#if DISPLAY_ALERTS
  AlertsWidget            w_alerts(owm_onecall.alerts, cfg.cityString(), dateStr);
#endif
  StatusBarWidget         w_status(statusStr, refreshTimeStr, data.wifiRSSI, batteryVoltage);

  Layout layout;
  layout.add(w_current);
  layout.add(w_forecast);
  layout.add(w_locdate);
  layout.add(w_outlook);
#if DISPLAY_ALERTS
  layout.add(w_alerts);
#endif
  layout.add(w_status);

  Display disp;
  do {
    layout.render(disp);
  } while (disp.nextPage());
} // disp dtor: hibernate + powerOff
