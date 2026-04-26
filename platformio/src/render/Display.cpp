#include "Display.h"

#include <SPI.h>
#include <Arduino.h>

#include "board/Board.h"
#include "board/BoardFactory.h"
#include "config.h"

// Concrete display instance. Pin args come from the file-scope PIN_EPD_*
// externs defined in src/board/{XiaoS3,Firebeetle}Board.cpp; constexpr
// initializers there make these constant-initialized values, so the
// static-init order doesn't matter even though display lives in a
// different translation unit.
#ifdef DISP_BW_V2
  GxEPD2_BW<GxEPD2_750_T7, GxEPD2_750_T7::HEIGHT> display(
    GxEPD2_750_T7(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
#endif
#ifdef DISP_3C_B
  GxEPD2_3C<GxEPD2_750c_Z08, GxEPD2_750c_Z08::HEIGHT / 2> display(
    GxEPD2_750c_Z08(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
#endif
#ifdef DISP_7C_F
  GxEPD2_7C<GxEPD2_730c_GDEY073D46, GxEPD2_730c_GDEY073D46::HEIGHT / 4> display(
    GxEPD2_730c_GDEY073D46(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
#endif
#ifdef DISP_BW_V1
  GxEPD2_BW<GxEPD2_750, GxEPD2_750::HEIGHT> display(
    GxEPD2_750(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY));
#endif

void initDisplay()
{
  BoardFactory::instance().powerOnDisplay();
#ifdef DRIVER_WAVESHARE
  display.init(115200, true, 2, false);
  // Waveshare driver wants a custom SPI pin map.
  SPI.end();
  SPI.begin(PIN_EPD_SCK, PIN_EPD_MISO, PIN_EPD_MOSI, PIN_EPD_CS);
#endif
#ifdef DRIVER_DESPI_C02
  display.init(115200, true, 10, false);
#endif

  display.setRotation(0);
  display.setTextSize(1);
  display.setTextColor(GxEPD_BLACK);
  display.setTextWrap(false);
  display.setFullWindow();
  display.firstPage(); // paged drawing mode (also fills screen white)
}

void powerOffDisplay()
{
  display.hibernate();   // controller deep sleep, lowest standby current
  BoardFactory::instance().powerOffDisplay();
}
