#ifndef __RENDER_TEXT_UTILS_H__
#define __RENDER_TEXT_UTILS_H__

#include <time.h>
#include <Arduino.h>

// Date and refresh-time formatting (uses Config strftime patterns).
void getDateStr(String &s, tm *timeInfo);
void getRefreshTimeStr(String &s, bool timeSuccess, tm *timeInfo);

// String-in-place transformations used by alert rendering.
void toTitleCase(String &text);
void truncateExtraAlertInfo(String &text);

#endif // __RENDER_TEXT_UTILS_H__
