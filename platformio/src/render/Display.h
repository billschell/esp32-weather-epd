#ifndef __RENDER_DISPLAY_H__
#define __RENDER_DISPLAY_H__

#include <GxEPD2_BW.h>
#include <GxEPD2_3C.h>
#include <GxEPD2_7C.h>

#include "config.h"  // DISP_BW_V2 / DISP_3C_B / DISP_7C_F / DISP_BW_V1

// Display panel pixel dimensions used by widget layout math.
#if defined(DISP_BW_V2) || defined(DISP_3C_B) || defined(DISP_7C_F)
  #define DISP_WIDTH  800
  #define DISP_HEIGHT 480
#endif
#ifdef DISP_BW_V1
  #define DISP_WIDTH  640
  #define DISP_HEIGHT 384
#endif

// Concrete GxEPD2 driver type for the active panel. Selected at compile
// time by the panel macros above so widget code can refer to
// DisplayDriver without a #ifdef ladder.
#ifdef DISP_BW_V2
  using DisplayDriver = GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT>;
#endif
#ifdef DISP_3C_B
  using DisplayDriver = GxEPD2_3C<GxEPD2_750c_Z08, GxEPD2_750c_Z08::HEIGHT / 2>;
#endif
#ifdef DISP_7C_F
  using DisplayDriver = GxEPD2_7C<GxEPD2_730c_GDEY073D46, GxEPD2_730c_GDEY073D46::HEIGHT / 4>;
#endif
#ifdef DISP_BW_V1
  using DisplayDriver = GxEPD2_BW<GxEPD2_750, GxEPD2_750::HEIGHT>;
#endif

#ifndef ACCENT_COLOR
  #define ACCENT_COLOR GxEPD_BLACK
#endif

// RAII handle on the e-paper display. Constructing a Display powers on
// the panel rail (via Board) and initializes the GxEPD2 driver into a
// known drawing state with the first page selected; destroying it
// hibernates the controller (lowest standby current) and powers the
// rail back off.
//
// Construct one Display per render pass, in scope, in setup(). Pass it
// by reference to widget draw functions, which call drawing primitives
// via operator-> (e.g. `disp->setFont(...)`, `disp->print(text)`). The
// underlying GxEPD2 driver is also reachable as a reference via gx().
//
// The actual driver instance is large (page buffers etc.) and lives at
// file scope inside Display.cpp; Display itself is a tiny handle.
class Display
{
public:
  Display();
  ~Display();

  Display(const Display&)            = delete;
  Display& operator=(const Display&) = delete;

  // operator-> makes `disp->setFont(...)` work, identical surface area
  // to the original `display.setFont(...)` calls.
  DisplayDriver * operator->();
  DisplayDriver & gx();

  // Convenience forwarder for the GxEPD2 page loop in setup().
  bool nextPage();
};

#endif // __RENDER_DISPLAY_H__
