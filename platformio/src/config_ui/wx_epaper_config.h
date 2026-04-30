/*
 * wx_epaper_config.h
 * -------------------
 * Renders the "Configuration Mode" screen on an 800×480 e-paper display.
 * Layout: Step-flow — black header bar, three icon columns, footer with QR code.
 *
 *  ┌─────────────────────────────────────────────────────────────────────────┐
 *  │ E-PAPER WEATHER DISPLAY          CONFIGURATION MODE                     │  ← black bar
 *  ├─────────────────┬────────────────────┬────────────────────────────────  │
 *  │   (wifi arcs)   │    (globe icon)    │      (check circle)              │
 *  │      [1]        │        [2]         │           [3]                    │
 *  │   Join Wi-Fi    │   Open browser     │       Save & done                │
 *  │   WX-XXXX       │   192.168.4.1      │     Device restarts              │
 *  ├─────────────────────────────────────────────────────────────────────────┤
 *  │  Or scan QR code to open setup page...                  ┌──────────┐   │
 *  │  (after joining the Wi-Fi network above)                │  QR CODE │   │
 *  │                                                         └──────────┘   │
 *  └─────────────────────────────────────────────────────────────────────────┘
 *
 * Dependencies (install via Arduino Library Manager)
 *   • GxEPD2          (ZinggJM)             Display driver + Adafruit GFX
 *   • qrcodegen       (Project Nayuki)      QR code generation
 *     → Copy qrcodegen.h + qrcodegen.c into your sketch folder.
 *     → Download from: https://github.com/nayuki/QR-Code-generator/tree/master/c
 *
 * Adafruit GFX fonts used (bundled with GxEPD2 / Adafruit GFX library)
 *   FreeSans9pt7b, FreeSansBold12pt7b, FreeSansBold18pt7b, FreeMonoBold12pt7b
 *
 * Usage example
 * -------------
 *   #include "wx_epaper_config.h"
 *
 *   // In AP setup:
 *   String apName = "WX-" + String((uint32_t)ESP.getEfuseMac(), HEX).substring(0, 4);
 *   apName.toUpperCase();
 *   drawConfigScreen(display, apName.c_str(), "192.168.4.1");
 *
 * Tested display
 *   GDEW075T7  800×480  (GxEPD2_750_T7)  — adjust DISPLAY_W/H if yours differs.
 */

#pragma once

#include <Arduino.h>
#include <GxEPD2_GFX.h>
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>

extern "C" {
  #include "qrcodegen.h"
}

// ── Display geometry ──────────────────────────────────────────────────────────

static const int DISPLAY_W  = 800;
static const int DISPLAY_H  = 480;

// Header bar
static const int HDR_H      = 62;

// Footer bar (contains QR code)
static const int FTR_Y      = 358;
static const int FTR_H      = DISPLAY_H - FTR_Y;   // 122 px

// Step area sits between header and footer
static const int STEP_Y     = HDR_H;
static const int STEP_H     = FTR_Y - HDR_H;       // 296 px

// Column layout: three equal columns separated by narrow arrow gutters
// Total 800 px → 3 × 248 px cols + 2 × 28 px gutters
static const int COL_W      = 248;
static const int GUTTER_W   = 28;
static const int COL0_X     = 0;
static const int COL1_X     = COL_W + GUTTER_W;            // 276
static const int COL2_X     = 2 * (COL_W + GUTTER_W);      // 552
static const int COL0_CX    = COL_W / 2;                   // 124
static const int COL1_CX    = COL1_X + COL_W / 2;          // 400
static const int COL2_CX    = COL2_X + COL_W / 2;          // 676

// Icon vertical centre (inside step area)
static const int ICON_CY    = STEP_Y + 88;   // 150

// Numbered circle centre
static const int NUM_CY     = STEP_Y + 168;  // 230

// Text baselines
static const int HEAD_Y     = STEP_Y + 218;  // 280
static const int DETAIL_Y   = STEP_Y + 250;  // 312

// QR code in footer
static const int QR_SIZE    = 110;
static const int QR_X       = DISPLAY_W - QR_SIZE - 20;    // 670
static const int QR_Y       = FTR_Y + 6;                   // 364

// ── Internal drawing helpers ──────────────────────────────────────────────────

// Centre a string horizontally within [leftX, leftX+width].
// Returns the cursor X to pass to setCursor().
static int16_t _centreX(GxEPD2_GFX& d, const char* str, int leftX, int colWidth) {
  int16_t x1, y1; uint16_t tw, th;
  d.getTextBounds(str, 0, 0, &x1, &y1, &tw, &th);
  return leftX + (colWidth - (int16_t)tw) / 2 - x1;
}

// Thick horizontal line (draws 3 stacked lines for weight)
static void _thickHLine(GxEPD2_GFX& d, int x, int y, int w, uint16_t color) {
  for (int dy = 0; dy < 3; dy++) d.drawLine(x, y + dy, x + w - 1, y + dy, color);
}

// Thick vertical line
static void _thickVLine(GxEPD2_GFX& d, int x, int y, int h, uint16_t color) {
  for (int dx = 0; dx < 2; dx++) d.drawLine(x + dx, y, x + dx, y + h - 1, color);
}

// ── Icon primitives ───────────────────────────────────────────────────────────

// WiFi arcs centred at (cx, cy); arcs open upward; fits in ~80×60 bounding box.
static void _drawWifiIcon(GxEPD2_GFX& d, int cx, int cy) {
  // Dot at centre-bottom of the arc system
  int dotY = cy + 26;
  d.fillCircle(cx, dotY, 6, GxEPD_BLACK);

  // Three concentric arc outlines — draw as full circles then white-clip bottom
  int radii[3] = {18, 31, 44};
  for (int i = 0; i < 3; i++) {
    int r = radii[i];
    d.drawCircle(cx, dotY, r,     GxEPD_BLACK);
    d.drawCircle(cx, dotY, r + 1, GxEPD_BLACK);  // slightly bolder
  }
  // Erase lower hemisphere (below the dot) with a white rect
  d.fillRect(cx - 48, dotY + 1, 96, 50, GxEPD_WHITE);
}

// Globe icon centred at (cx, cy); fits in ~68×68 bounding box.
static void _drawGlobeIcon(GxEPD2_GFX& d, int cx, int cy) {
  int r = 32;
  // Outer circle
  d.drawCircle(cx, cy, r,     GxEPD_BLACK);
  d.drawCircle(cx, cy, r + 1, GxEPD_BLACK);

  // Vertical centre line (prime meridian)
  d.drawLine(cx, cy - r, cx, cy + r, GxEPD_BLACK);

  // Two flanking longitude arcs — approximate with smaller circles,
  // clipped to the globe by filling outside with white.
  // Left arc: full circle of radius r at (cx-12, cy), keep only the right half
  d.drawCircle(cx - 12, cy, r, GxEPD_BLACK);
  d.fillRect(cx - 12 - r - 2, cy - r - 2, r + 14, 2 * r + 4, GxEPD_WHITE); // clip left
  d.fillCircle(cx, cy, r - 1, GxEPD_WHITE);                                  // restore interior

  // Redo outer circle after interior fill
  d.drawCircle(cx, cy, r,     GxEPD_BLACK);
  d.drawCircle(cx, cy, r + 1, GxEPD_BLACK);

  // Horizontal latitude lines at 1/3 and 2/3 of globe height
  int latOffsets[2] = {-14, 14};
  for (int i = 0; i < 2; i++) {
    int ly = cy + latOffsets[i];
    // Chord length at this latitude
    int chord = (int)sqrt((float)(r * r - latOffsets[i] * latOffsets[i]));
    d.drawLine(cx - chord, ly, cx + chord, ly, GxEPD_BLACK);
  }
  // Equator
  d.drawLine(cx - r, cy, cx + r, cy, GxEPD_BLACK);
}

// Circled checkmark centred at (cx, cy); fits in ~68×68 bounding box.
static void _drawCheckIcon(GxEPD2_GFX& d, int cx, int cy) {
  int r = 32;
  d.drawCircle(cx, cy, r,     GxEPD_BLACK);
  d.drawCircle(cx, cy, r + 1, GxEPD_BLACK);

  // Checkmark: two lines forming a ✓
  // Short leg: lower-left to middle
  d.drawLine(cx - 14, cy + 2,  cx - 2, cy + 16, GxEPD_BLACK);
  d.drawLine(cx - 13, cy + 2,  cx - 1, cy + 16, GxEPD_BLACK);  // thicker
  // Long leg: middle to upper-right
  d.drawLine(cx - 2,  cy + 16, cx + 16, cy - 12, GxEPD_BLACK);
  d.drawLine(cx - 1,  cy + 16, cx + 17, cy - 12, GxEPD_BLACK);  // thicker
}

// Filled circle with a digit label, centred at (cx, cy).
static void _drawNumberCircle(GxEPD2_GFX& d, int cx, int cy, char digit) {
  int r = 17;
  d.fillCircle(cx, cy, r, GxEPD_BLACK);

  char buf[2] = {digit, '\0'};
  d.setFont(&FreeSansBold12pt7b);
  d.setTextColor(GxEPD_WHITE);
  int16_t tx = _centreX(d, buf, cx - r, 2 * r);
  int16_t x1, y1; uint16_t tw, th;
  d.getTextBounds(buf, 0, 0, &x1, &y1, &tw, &th);
  d.setCursor(tx, cy - y1 - (int16_t)th / 2);
  d.print(buf);
  d.setTextColor(GxEPD_BLACK);
}

// Arrow glyph (›) centred in a gutter column.
static void _drawArrow(GxEPD2_GFX& d, int gutterLeftX, int cy) {
  const char* arrow = ">";
  d.setFont(&FreeSansBold18pt7b);
  d.setTextColor(GxEPD_BLACK);
  int16_t tx = _centreX(d, arrow, gutterLeftX, GUTTER_W);
  int16_t x1, y1; uint16_t tw, th;
  d.getTextBounds(arrow, 0, 0, &x1, &y1, &tw, &th);
  d.setCursor(tx, cy - y1 - (int16_t)th / 2);
  d.print(arrow);
}

// ── QR code renderer ──────────────────────────────────────────────────────────

static void _drawQR(GxEPD2_GFX& d, const char* text, int x, int y, int totalPx) {
  // static: keeps ~7.8 KB of QR scratch buffers out of the task stack
  static uint8_t qrBuffer[qrcodegen_BUFFER_LEN_MAX];
  static uint8_t tempBuf[qrcodegen_BUFFER_LEN_MAX];

  bool ok = qrcodegen_encodeText(
    text, tempBuf, qrBuffer,
    qrcodegen_Ecc_MEDIUM,
    qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX,
    qrcodegen_Mask_AUTO, true
  );
  if (!ok) return;

  int mods    = qrcodegen_getSize(qrBuffer);
  int cell    = totalPx / mods;
  int actual  = cell * mods;

  // White background with 1-module quiet zone (already included in actual size)
  d.fillRect(x, y, totalPx, totalPx, GxEPD_WHITE);

  for (int row = 0; row < mods; row++) {
    for (int col = 0; col < mods; col++) {
      if (qrcodegen_getModule(qrBuffer, col, row)) {
        d.fillRect(x + col * cell, y + row * cell, cell, cell, GxEPD_BLACK);
      }
    }
  }
}

// ── Main public function ──────────────────────────────────────────────────────

/*
 * drawConfigScreen()
 * ------------------
 * Call once after entering AP mode. Performs a full display refresh.
 *
 * @param display   Reference to your GxEPD2 display object (any variant).
 * @param apName    Wi-Fi AP SSID, e.g. "WX-A4F2". Max ~20 chars for legibility.
 * @param apUrl     URL string, typically "192.168.4.1" (no "http://").
 */
void drawConfigScreen(GxEPD2_GFX& display, const char* apName, const char* apUrl) {

  // Build full URL for QR code
  char qrUrl[64];
  snprintf(qrUrl, sizeof(qrUrl), "http://%s", apUrl);

  display.setRotation(0);          // landscape
  display.setFullWindow();
  display.firstPage();

  do {
    display.fillScreen(GxEPD_WHITE);

    // ── HEADER BAR ───────────────────────────────────────────────────────────

    display.fillRect(0, 0, DISPLAY_W, HDR_H, GxEPD_BLACK);

    // Left label — small, dim
    display.setFont(&FreeSans9pt7b);
    display.setTextColor(GxEPD_WHITE);
    display.setCursor(36, 40);
    display.print("E-PAPER WEATHER DISPLAY");

    // Right title — large, bold
    display.setFont(&FreeSansBold18pt7b);
    {
      const char* title = "CONFIGURATION MODE";
      int16_t tx = _centreX(display, title, 340, 460);
      display.setCursor(tx, 44);
      display.print(title);
    }

    display.setTextColor(GxEPD_BLACK);

    // ── COLUMN DIVIDERS (vertical rules) ─────────────────────────────────────

    _thickVLine(display, COL_W,           STEP_Y, STEP_H, GxEPD_BLACK);
    _thickVLine(display, COL1_X + COL_W,  STEP_Y, STEP_H, GxEPD_BLACK);

    // ── ICONS ────────────────────────────────────────────────────────────────

    _drawWifiIcon (display, COL0_CX, ICON_CY);
    _drawGlobeIcon(display, COL1_CX, ICON_CY);
    _drawCheckIcon(display, COL2_CX, ICON_CY);

    // ── NUMBER CIRCLES ───────────────────────────────────────────────────────

    _drawNumberCircle(display, COL0_CX, NUM_CY, '1');
    _drawNumberCircle(display, COL1_CX, NUM_CY, '2');
    _drawNumberCircle(display, COL2_CX, NUM_CY, '3');

    // ── STEP HEADINGS ────────────────────────────────────────────────────────

    display.setFont(&FreeSansBold12pt7b);
    display.setTextColor(GxEPD_BLACK);

    const char* heads[3]  = { "Join Wi-Fi",    "Open browser",    "Save & done"     };
    const int   colCXs[3] = { COL0_CX,         COL1_CX,           COL2_CX           };
    const int   colXs[3]  = { COL0_X,          COL1_X,            COL2_X            };

    for (int i = 0; i < 3; i++) {
      int16_t tx = _centreX(display, heads[i], colXs[i], COL_W);
      display.setCursor(tx, HEAD_Y);
      display.print(heads[i]);
    }

    // ── STEP DETAILS (monospace) ─────────────────────────────────────────────

    display.setFont(&FreeMonoBold12pt7b);

    const char* details[3] = { apName, apUrl, "auto-restart" };
    for (int i = 0; i < 3; i++) {
      int16_t tx = _centreX(display, details[i], colXs[i], COL_W);
      display.setCursor(tx, DETAIL_Y);
      display.print(details[i]);
    }

    // ── GUTTER ARROWS ────────────────────────────────────────────────────────

    _drawArrow(display, COL_W,          NUM_CY);
    _drawArrow(display, COL1_X + COL_W, NUM_CY);

    // ── FOOTER ───────────────────────────────────────────────────────────────

    _thickHLine(display, 0, FTR_Y, DISPLAY_W, GxEPD_BLACK);

    display.setFont(&FreeSans9pt7b);
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(28, FTR_Y + 36);
    display.print("Or scan QR code to open setup page directly");
    display.setCursor(28, FTR_Y + 62);
    display.print("(after joining the Wi-Fi network above)");

    // ── QR CODE ──────────────────────────────────────────────────────────────

    _drawQR(display, qrUrl, QR_X, QR_Y, QR_SIZE);

    // Thin border around QR
    display.drawRect(QR_X - 1, QR_Y - 1, QR_SIZE + 2, QR_SIZE + 2, GxEPD_BLACK);

  } while (display.nextPage());
}
