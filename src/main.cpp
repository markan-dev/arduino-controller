#include <Arduino.h>

#include <button.h>
#include <output.h>
#include <sev_seg_display.h>
#include <multi_sev_seg_display.h>

constexpr uint8_t display_pins[]{2, 3, 4, 5, 6, 7, 8, 9};
constexpr uint8_t digit_pins[]{10, 11, 12, 13};

Button button{A5};
MultiSevSegDisplay<4> display{SevSegDisplay{display_pins}, digit_pins};

float count{-10};

void setup()
{
    Serial.begin(9600);
    display.display_number(count);
}

void loop()
{
    button.update();
    display.update();
    if (button.is_just_released())
    {
        ++count;
        display.display_number(count);
    }
}
