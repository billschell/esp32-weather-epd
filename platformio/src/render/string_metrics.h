#ifndef __RENDER_STRING_METRICS_H__
#define __RENDER_STRING_METRICS_H__

#include <Arduino.h>

#include "Display.h"   // Display& parameter, GxEPD_BLACK default for color

// Used by drawString / drawMultiLnString to anchor the printed text
// relative to the supplied (x, y).
typedef enum alignment
{
  LEFT,
  RIGHT,
  CENTER
} alignment_t;

uint16_t getStringWidth(Display& disp, const String &text);
uint16_t getStringHeight(Display& disp, const String &text);

// Single-line draw with horizontal alignment around (x, y).
void drawString(Display& disp,
                int16_t x, int16_t y, const String &text, alignment_t alignment,
                uint16_t color = GxEPD_BLACK);

// Word-wrapped draw. Breaks at spaces (or hyphens, except on the last line),
// caps at max_lines, and appends an ellipsis on the last line if truncated.
void drawMultiLnString(Display& disp,
                       int16_t x, int16_t y, const String &text,
                       alignment_t alignment, uint16_t max_width,
                       uint16_t max_lines, int16_t line_spacing,
                       uint16_t color = GxEPD_BLACK);

#endif // __RENDER_STRING_METRICS_H__
