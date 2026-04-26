#include "Layout.h"

#include <Arduino.h>   // Serial for the overflow log

void Layout::add(Widget& widget)
{
  if (_count >= MAX_WIDGETS)
  {
    Serial.println("[Layout] add() ignored: MAX_WIDGETS reached");
    return;
  }
  _widgets[_count++] = &widget;
}

void Layout::render(Display& disp)
{
  for (int i = 0; i < _count; ++i)
  {
    _widgets[i]->draw(disp);
  }
}
