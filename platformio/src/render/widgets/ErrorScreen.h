#ifndef __RENDER_WIDGETS_ERROR_SCREEN_H__
#define __RENDER_WIDGETS_ERROR_SCREEN_H__

#include <Arduino.h>
#include "render/Display.h"
#include "Widget.h"

// Full-screen error display with a 196x196 bitmap (warning icon, wifi-x,
// cloud-down, etc.) and one or two lines of message text. Used by the
// wake cycle's failure paths (wifi/ntp/api errors, low battery, etc.)
// before going back to deep sleep.
void drawError(Display& disp, const uint8_t *bitmap_196x196,
               const String &errMsgLn1, const String &errMsgLn2 = "");

class ErrorScreenWidget : public Widget
{
public:
  ErrorScreenWidget(const uint8_t *bitmap_196x196,
                    const String& errMsgLn1, const String& errMsgLn2 = "")
    : _bitmap(bitmap_196x196), _line1(errMsgLn1), _line2(errMsgLn2) {}

  void draw(Display& disp) override
  {
    drawError(disp, _bitmap, _line1, _line2);
  }

private:
  const uint8_t *_bitmap;
  String         _line1;
  String         _line2;
};

#endif // __RENDER_WIDGETS_ERROR_SCREEN_H__
