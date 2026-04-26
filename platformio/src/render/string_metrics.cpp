#include "string_metrics.h"

#include <algorithm>

uint16_t getStringWidth(const String &text)
{
  int16_t  x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  return w;
}

uint16_t getStringHeight(const String &text)
{
  int16_t  x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  return h;
}

void drawString(int16_t x, int16_t y, const String &text, alignment_t alignment,
                uint16_t color)
{
  int16_t  x1, y1;
  uint16_t w, h;
  display.setTextColor(color);
  display.getTextBounds(text, x, y, &x1, &y1, &w, &h);
  if (alignment == RIGHT)  x = x - w;
  if (alignment == CENTER) x = x - w / 2;
  display.setCursor(x, y);
  display.print(text);
}

/* Word-wrapped draw with optional ellipsis on truncation.
 *
 * Breaks at spaces and hyphens. On the last line we only break at spaces
 * so that the trailing "..." reads as continuation. The keepLastChar
 * flag avoids the infinite loop where a hyphen would match the same
 * split point on every iteration.
 */
void drawMultiLnString(int16_t x, int16_t y, const String &text,
                       alignment_t alignment, uint16_t max_width,
                       uint16_t max_lines, int16_t line_spacing,
                       uint16_t color)
{
  uint16_t current_line = 0;
  String textRemaining = text;

  while (current_line < max_lines && !textRemaining.isEmpty())
  {
    int16_t  x1, y1;
    uint16_t w, h;

    display.getTextBounds(textRemaining, 0, 0, &x1, &y1, &w, &h);

    int endIndex = textRemaining.length();
    String subStr = textRemaining;
    int splitAt = 0;
    int keepLastChar = 0;
    while (w > max_width && splitAt != -1)
    {
      if (keepLastChar)
      {
        subStr.remove(subStr.length() - 1);
      }

      if (current_line < max_lines - 1)
      {
        splitAt = std::max(subStr.lastIndexOf(" "),
                           subStr.lastIndexOf("-"));
      }
      else
      {
        // Last line: only space breaks, so the ellipsis attaches cleanly.
        splitAt = subStr.lastIndexOf(" ");
      }

      // splitAt == -1 means an unbroken token longer than max_width;
      // bail out of the inner loop and let the line render as-is.
      if (splitAt != -1)
      {
        endIndex = splitAt;
        subStr = subStr.substring(0, endIndex + 1);

        char lastChar = subStr.charAt(endIndex);
        if (lastChar == ' ')
        {
          keepLastChar = 0;
          subStr.remove(endIndex);
          --endIndex;
        }
        else if (lastChar == '-')
        {
          keepLastChar = 1;
        }

        if (current_line < max_lines - 1)
        {
          display.getTextBounds(subStr, 0, 0, &x1, &y1, &w, &h);
        }
        else
        {
          // Reserve room for the ellipsis if it'll fit.
          display.getTextBounds(subStr + "...", 0, 0, &x1, &y1, &w, &h);
          if (w <= max_width)
          {
            subStr = subStr + "...";
          }
        }
      }
    }

    drawString(x, y + (current_line * line_spacing), subStr, alignment, color);

    // +1 past the end, +1 past the consumed space/dash (skip 1 if we kept it)
    textRemaining = textRemaining.substring(endIndex + 2 - keepLastChar);
    ++current_line;
  }
}
