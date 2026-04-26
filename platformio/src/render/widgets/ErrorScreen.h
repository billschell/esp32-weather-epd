#ifndef __RENDER_WIDGETS_ERROR_SCREEN_H__
#define __RENDER_WIDGETS_ERROR_SCREEN_H__

#include <Arduino.h>
#include "render/Display.h"

// Full-screen error display with a 196x196 bitmap (warning icon, wifi-x,
// cloud-down, etc.) and one or two lines of message text. Used by the
// wake cycle's failure paths (wifi/ntp/api errors, low battery, etc.)
// before going back to deep sleep.
void drawError(Display& disp, const uint8_t *bitmap_196x196,
               const String &errMsgLn1, const String &errMsgLn2 = "");

#endif // __RENDER_WIDGETS_ERROR_SCREEN_H__
