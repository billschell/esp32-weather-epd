#ifndef __RENDER_LAYOUT_H__
#define __RENDER_LAYOUT_H__

#include "widgets/Widget.h"

class Display;

// Composes a render pass from a list of Widgets. Widgets are added by
// reference (Layout does not own them; construct widgets as locals
// alongside the Layout in main.cpp) so we can stay off the heap, which
// matters more on the ESP32 than the small ergonomic cost.
//
// Usage:
//     Display disp;
//     CurrentConditionsWidget current(...);
//     ForecastWidget forecast(...);
//     Layout layout;
//     layout.add(current);
//     layout.add(forecast);
//     do {
//       layout.render(disp);
//     } while (disp.nextPage());
//
// Phase 6 will let BootMode select between alternate Layouts (e.g.
// minimal, hourly-focused) by registering a different set of widgets.
class Layout
{
public:
  // Number of widgets a single render pass can hold. Bumped if a
  // future layout exceeds it.
  static constexpr int MAX_WIDGETS = 16;

  // Append a widget. Caller owns the widget; it must outlive this Layout.
  void add(Widget& widget);

  // Call draw() on each widget in insertion order. Invoked once per
  // GxEPD2 page inside the do/while(nextPage()) loop.
  void render(Display& disp);

private:
  Widget* _widgets[MAX_WIDGETS] = {};
  int     _count                = 0;
};

#endif // __RENDER_LAYOUT_H__
