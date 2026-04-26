#include "LocationDate.h"
#include "_common.h"

/* This function is responsible for drawing the city string and date
 * information in the top right corner.
 */
void drawLocationDate(Display& disp, const String &city, const String &date)
{
  // location, date
  disp->setFont(&FONT_16pt8b);
  drawString(disp, DISP_WIDTH - 2, 23, city, RIGHT, ACCENT_COLOR);
  disp->setFont(&FONT_12pt8b);
  drawString(disp, DISP_WIDTH - 2, 30 + 4 + 17, date, RIGHT);
  return;
} // end drawLocationDate
