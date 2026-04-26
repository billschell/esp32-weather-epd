#ifndef __RENDER_WIDGETS_WIDGET_H__
#define __RENDER_WIDGETS_WIDGET_H__

class Display;

// Common base class for everything that draws a region of the e-paper.
// A Layout collects Widgets and calls draw() on each one per page of
// the GxEPD2 paged-rendering loop.
//
// Concrete widgets hold the data they need to render as members
// (typically `const T&` references into the long-lived API response
// structs that live in main.cpp). Constructing a widget binds it to
// its data; draw() is then called multiple times per render (once per
// GxEPD2 page) and must produce the same output every call.
class Widget
{
public:
  virtual ~Widget() = default;
  virtual void draw(Display& disp) = 0;
};

#endif // __RENDER_WIDGETS_WIDGET_H__
