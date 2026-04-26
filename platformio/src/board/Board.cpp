#include "Board.h"

#include <Arduino.h>
#include <driver/gpio.h>

void Board::disableBuiltinLed()
{
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  // gpio_hold_en + gpio_deep_sleep_hold_en preserve the LOW level across
  // deep sleep so the LED stays dark while the SoC is asleep.
  gpio_hold_en(static_cast<gpio_num_t>(LED_BUILTIN));
  gpio_deep_sleep_hold_en();
}
