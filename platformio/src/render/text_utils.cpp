#include "text_utils.h"

#include "_locale.h"
#include "_strftime.h"
#include "config/Config.h"

void getDateStr(String &s, tm *timeInfo)
{
  char buf[48] = {};
  _strftime(buf, sizeof(buf), Config::instance().dateFormat(), timeInfo);
  s = buf;

  // %e prefixes single-digit day with a space (" 1"); collapse to single.
  s.replace("  ", " ");
}

void getRefreshTimeStr(String &s, bool timeSuccess, tm *timeInfo)
{
  if (!timeSuccess)
  {
    s = TXT_UNKNOWN;
    return;
  }

  char buf[48] = {};
  _strftime(buf, sizeof(buf), Config::instance().refreshTimeFormat(), timeInfo);
  s = buf;
  s.replace("  ", " ");
}

/* Capitalize the first letter of every word.
 *   "severe thunderstorm warning" -> "Severe Thunderstorm Warning"
 *   "SEVERE THUNDERSTORM WARNING" -> "Severe Thunderstorm Warning"
 */
void toTitleCase(String &text)
{
  text.setCharAt(0, toUpperCase(text.charAt(0)));

  for (int i = 1; i < text.length(); ++i)
  {
    if (text.charAt(i - 1) == ' '
     || text.charAt(i - 1) == '-'
     || text.charAt(i - 1) == '(')
    {
      text.setCharAt(i, toUpperCase(text.charAt(i)));
    }
    else
    {
      text.setCharAt(i, toLowerCase(text.charAt(i)));
    }
  }
}

/* Truncate at the first ',', '.' or '(' and trim trailing whitespace.
 *   "Severe Thunderstorm Warning, (Starting At 10 Pm)"
 *     -> "Severe Thunderstorm Warning"
 */
void truncateExtraAlertInfo(String &text)
{
  if (text.isEmpty()) return;

  int i = 1;
  int lastChar = i;
  while (i < text.length()
      && text.charAt(i) != ','
      && text.charAt(i) != '.'
      && text.charAt(i) != '(')
  {
    if (text.charAt(i) != ' ')
    {
      lastChar = i + 1;
    }
    ++i;
  }

  text = text.substring(0, lastChar);
}
