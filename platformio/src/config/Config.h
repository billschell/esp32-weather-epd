#ifndef __CONFIG_VALUE_H__
#define __CONFIG_VALUE_H__

#include <Arduino.h>
#include <cstdint>

// Process-singleton holding all runtime configuration values for this
// firmware. Built once on first access (Meyers singleton) from the ENV_*
// macros injected by the sed loader in platformio.ini plus compile-time
// defaults baked in below.
//
// Compile-time configuration (panel type, locale, fonts, feature flags)
// stays as #defines in include/config.h since those choices change which
// code is compiled.
//
// A future captive-portal feature can populate these fields from NVS
// instead of ENV_* macros by changing the constructor body; consumers
// don't change.
class Config
{
public:
  static const Config& instance();

  // === Network ===
  const char*   wifiSsid() const;
  const char*   wifiPassword() const;
  unsigned long wifiTimeoutMs() const      { return _wifi_timeout_ms; }
  unsigned httpClientTcpTimeoutMs() const  { return _http_client_tcp_timeout_ms; }

  // === OpenWeatherMap ===
  const String& owmApiKey() const          { return _owm_api_key; }
  const String& owmEndpoint() const        { return _owm_endpoint; }
  const String& owmOnecallVersion() const  { return _owm_onecall_version; }

  // === Location ===
  const String& lat() const                { return _lat; }
  const String& lon() const                { return _lon; }
  const String& cityString() const         { return _city_string; }

  // === Time / NTP ===
  const char* timezone() const             { return _timezone; }
  const char* timeFormat() const           { return _time_format; }
  const char* hourFormat() const           { return _hour_format; }
  const char* dateFormat() const           { return _date_format; }
  const char* refreshTimeFormat() const    { return _refresh_time_format; }
  const char* ntpServer1() const           { return _ntp_server_1; }
  const char* ntpServer2() const           { return _ntp_server_2; }
  unsigned long ntpTimeoutMs() const       { return _ntp_timeout_ms; }

  // === Wake schedule ===
  long sleepDurationMin() const            { return _sleep_duration_min; }
  int  bedTime() const                     { return _bed_time; }
  int  wakeTime() const                    { return _wake_time; }

  // === Display ===
  int hourlyGraphMax() const               { return _hourly_graph_max; }

  // === Battery thresholds (millivolts) ===
  uint32_t maxBatteryVoltage() const       { return _max_battery_voltage; }
  uint32_t warnBatteryVoltage() const      { return _warn_battery_voltage; }
  uint32_t lowBatteryVoltage() const       { return _low_battery_voltage; }
  uint32_t veryLowBatteryVoltage() const   { return _very_low_battery_voltage; }
  uint32_t critLowBatteryVoltage() const   { return _crit_low_battery_voltage; }

  // === Low-battery sleep intervals (minutes) ===
  unsigned long lowBatterySleepIntervalMin() const     { return _low_battery_sleep_interval_min; }
  unsigned long veryLowBatterySleepIntervalMin() const { return _very_low_battery_sleep_interval_min; }

private:
  Config();

  const char*   _wifi_ssid;
  const char*   _wifi_password;
  String        _nvs_ssid;      // NVS overlay (empty = use ENV_ fallback)
  String        _nvs_password;
  unsigned long _wifi_timeout_ms;
  unsigned      _http_client_tcp_timeout_ms;

  String        _owm_api_key;
  String        _owm_endpoint;
  String        _owm_onecall_version;

  String        _lat;
  String        _lon;
  String        _city_string;

  const char*   _timezone;
  const char*   _time_format;
  const char*   _hour_format;
  const char*   _date_format;
  const char*   _refresh_time_format;
  const char*   _ntp_server_1;
  const char*   _ntp_server_2;
  unsigned long _ntp_timeout_ms;

  long          _sleep_duration_min;
  int           _bed_time;
  int           _wake_time;

  int           _hourly_graph_max;

  uint32_t      _max_battery_voltage;
  uint32_t      _warn_battery_voltage;
  uint32_t      _low_battery_voltage;
  uint32_t      _very_low_battery_voltage;
  uint32_t      _crit_low_battery_voltage;
  unsigned long _low_battery_sleep_interval_min;
  unsigned long _very_low_battery_sleep_interval_min;
};

#endif // __CONFIG_VALUE_H__
