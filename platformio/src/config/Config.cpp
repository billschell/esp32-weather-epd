#include "Config.h"

#include <Preferences.h>

// ENV_* macros come from platformio.ini's sed loader (reads .env).
// A missing .env leaves them undefined and the compile fails loudly here.

Config::Config()
  : _wifi_ssid                          (ENV_WIFI_SSID),
    _wifi_password                      (ENV_WIFI_PASSWORD),
    _wifi_timeout_ms                    (10000),
    _http_client_tcp_timeout_ms         (10000),

    _owm_api_key                        (ENV_OWM_APIKEY),
    _owm_endpoint                       ("api.openweathermap.org"),
    // One Call API 3.0 requires the "One Call by Call" subscription.
    // 1,000 free calls/day; cap at 1,000 in OpenWeatherMap dashboard.
    _owm_onecall_version                ("3.0"),

    _lat                                (ENV_LAT),
    _lon                                (ENV_LON),
    _city_string                        (ENV_CITY_STRING),

    // Timezone string format documented at:
    // https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
    _timezone                           ("EST5EDT,M3.2.0,M11.1.0"),
    // strftime format reference:
    // https://man7.org/linux/man-pages/man3/strftime.3.html
    _time_format                        ("%H:%M"),         // 24-hour ex: 01:23
    _hour_format                        ("%l%P"),          // 12-hour axis: 1am
    _date_format                        ("%a, %B %e"),     // Sat, January 1
    _refresh_time_format                ("%x %H:%M"),
    _ntp_server_1                       ("pool.ntp.org"),
    _ntp_server_2                       ("time.google.com"),
    _ntp_timeout_ms                     (20000),

    // Wake interval in minutes. Aligned to nearest minute boundary, must
    // evenly divide 60. Range: [2, 60].
    _sleep_duration_min                 (15),
    // Set bed_time == wake_time to disable the overnight battery-saver.
    _bed_time                           (0),               // last update at 00:00
    _wake_time                          (6),               // first update at 06:00

    _hourly_graph_max                   (24),              // hours; range [8, 48]

    // Below LOW_BATTERY_VOLTAGE the display stops updating and the ESP32
    // deep-sleeps in longer increments. Below CRIT_LOW it hibernates
    // until the user presses RST.
    _max_battery_voltage                (4200),
    _warn_battery_voltage               (3400),
    _low_battery_voltage                (3200),
    _very_low_battery_voltage           (3100),
    _crit_low_battery_voltage           (3000),
    _low_battery_sleep_interval_min     (30),
    _very_low_battery_sleep_interval_min(120)
{
  // Overlay compile-time defaults with any values saved by the config portal.
  // Keys match what wx_config_server.h writes; absent keys leave defaults intact.
  Preferences prefs;
  prefs.begin("wx_cfg", /*readOnly=*/true);
  _nvs_ssid     = prefs.getString("ssid",        "");
  _nvs_password = prefs.getString("password",    "");
  float nvsLat  = prefs.getFloat ("latitude",    NAN);
  float nvsLon  = prefs.getFloat ("longitude",   NAN);
  String nvsKey = prefs.getString("owmApiKey",   "");
  String nvsCity= prefs.getString("screenTitle", "");
  prefs.end();

  if (!isnan(nvsLat))   _lat         = String(nvsLat,  6);
  if (!isnan(nvsLon))   _lon         = String(nvsLon,  6);
  if (nvsKey.length())  _owm_api_key = nvsKey;
  if (nvsCity.length()) _city_string = nvsCity;
}

const char* Config::wifiSsid()     const { return _nvs_ssid.length()     ? _nvs_ssid.c_str()     : _wifi_ssid; }
const char* Config::wifiPassword() const { return _nvs_password.length() ? _nvs_password.c_str() : _wifi_password; }

const Config& Config::instance()
{
  static Config inst;
  return inst;
}
