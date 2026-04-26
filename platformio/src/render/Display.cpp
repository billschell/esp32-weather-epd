#include "Display.h"

#include <SPI.h>
#include <Arduino.h>

#include "board/Board.h"
#include "board/BoardFactory.h"
#include "config.h"

namespace
{
  // The actual GxEPD2 driver. Large object (page buffers etc.) so it
  // lives at file scope rather than being constructed on the stack
  // inside Display. PIN_EPD_* externs are defined in
  // src/board/{XiaoS3,Firebeetle}Board.cpp with constexpr initializers,
  // so this constant-init runs safely regardless of TU order.
  #ifdef DISP_BW_V2
    DisplayDriver g_display(
      GxEPD2_750_T7(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
  #endif
  #ifdef DISP_3C_B
    DisplayDriver g_display(
      GxEPD2_750c_Z08(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
  #endif
  #ifdef DISP_7C_F
    DisplayDriver g_display(
      GxEPD2_730c_GDEY073D46(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
  #endif
  #ifdef DISP_BW_V1
    DisplayDriver g_display(
      GxEPD2_750(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
  #endif
}

Display::Display()
{
  BoardFactory::instance().powerOnDisplay();

#ifdef DRIVER_WAVESHARE
  g_display.init(115200, true, 2, false);
  // Waveshare driver wants a custom SPI pin map.
  SPI.end();
  SPI.begin(PIN_EPD_SCK, PIN_EPD_MISO, PIN_EPD_MOSI, PIN_EPD_CS);
#endif
#ifdef DRIVER_DESPI_C02
  g_display.init(115200, true, 10, false);
#endif

  g_display.setRotation(0);
  g_display.setTextSize(1);
  g_display.setTextColor(GxEPD_BLACK);
  g_display.setTextWrap(false);
  g_display.setFullWindow();
  g_display.firstPage();   // also fills screen white
}

Display::~Display()
{
  g_display.hibernate();
  BoardFactory::instance().powerOffDisplay();
}

DisplayDriver * Display::operator->() { return &g_display; }
DisplayDriver & Display::gx()         { return g_display; }
bool Display::nextPage()              { return g_display.nextPage(); }
