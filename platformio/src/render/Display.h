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

// File-scope GxEPD2 instance, declared here as an extern so widget files
// can call display.setCursor() / display.print() etc. directly. The
// concrete instantiation (board pin args, panel-type template specialization)
// lives in Display.cpp and is selected at compile time by the panel macro.
//
// Phase 2c will wrap this in a proper Display class with init/powerOff
// in ctor/dtor. For now the extern global preserves call sites verbatim.
#ifdef DISP_BW_V2
  extern GxEPD2_BW<GxEPD2_750_T7,         GxEPD2_750_T7::HEIGHT>           display;
#endif
#ifdef DISP_3C_B
  extern GxEPD2_3C<GxEPD2_750c_Z08,       GxEPD2_750c_Z08::HEIGHT / 2>     display;
#endif
#ifdef DISP_7C_F
  extern GxEPD2_7C<GxEPD2_730c_GDEY073D46, GxEPD2_730c_GDEY073D46::HEIGHT / 4> display;
#endif
#ifdef DISP_BW_V1
  extern GxEPD2_BW<GxEPD2_750,            GxEPD2_750::HEIGHT>              display;
#endif

#ifndef ACCENT_COLOR
  #define ACCENT_COLOR GxEPD_BLACK
#endif

// Power on, init the GxEPD2 driver, and put the controller in a known
// drawing state. Called once per wake before rendering.
void initDisplay();

// Hibernate the controller for low standby current. Called after the
// last drawing pass.
void powerOffDisplay();

#endif // __RENDER_DISPLAY_H__
