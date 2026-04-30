#include <Arduino.h>

// Xiao S3 user buttons wired to GND; INPUT_PULLUP means LOW = pressed.
static constexpr struct { uint8_t pin; const char* label; } BUTTONS[] = {
    { 2, "Button 1 (GPIO2 / D1)" },
    { 3, "Button 2 (GPIO3 / D2)" },
    { 5, "Button 3 (GPIO5 / D4)" },
};
static constexpr int NUM_BUTTONS = sizeof(BUTTONS) / sizeof(BUTTONS[0]);

static bool lastPressed[NUM_BUTTONS];

void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println("\n=== Button Test ===");
    for (int i = 0; i < NUM_BUTTONS; i++) {
        pinMode(BUTTONS[i].pin, INPUT_PULLUP);
        lastPressed[i] = (digitalRead(BUTTONS[i].pin) == LOW);
        Serial.printf("  %-28s initially %s\n",
                      BUTTONS[i].label,
                      lastPressed[i] ? "PRESSED" : "released");
    }
    Serial.println("Press any button to see transitions.\n");
}

void loop()
{
    for (int i = 0; i < NUM_BUTTONS; i++) {
        bool pressed = (digitalRead(BUTTONS[i].pin) == LOW);
        if (pressed != lastPressed[i]) {
            Serial.printf("%s: %s\n",
                          BUTTONS[i].label,
                          pressed ? "PRESSED" : "released");
            lastPressed[i] = pressed;
        }
    }
    delay(10);  // simple debounce
}
