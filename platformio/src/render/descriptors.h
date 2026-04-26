#ifndef __RENDER_DESCRIPTORS_H__
#define __RENDER_DESCRIPTORS_H__

#include <WiFi.h>     // for wl_status_t

// Lookup helpers that return pointers to localized text strings (the TXT_*
// macros from _locale.h). Centralized so the bitmap selectors and widgets
// can stay focused on layout rather than string mapping.

const char *getUVIdesc(unsigned int uvi);
const char *getWiFidesc(int rssi);
const char *getCompassPointNotation(int windDeg);
const char *getHttpResponsePhrase(int code);
const char *getWifiStatusPhrase(wl_status_t status);

#endif // __RENDER_DESCRIPTORS_H__
