#include <Arduino.h>

#include <button.h>
#include <output.h>
#include <sev_seg_display.h>
#include <multi_sev_seg_display.h>

constexpr uint8_t display_pins[]{2, 3, 4, 5, 6, 7, 8, 9};
constexpr uint8_t digit_pins[]{10, 11, 12, 13};

Button increment_button{A4};
Button decrement_button{A5};
MultiSevSegDisplay<4> display{SevSegDisplay{display_pins}, digit_pins};

float count{0};
unsigned long time{0};

void update();
void change_count_by(float by);

void setup()
{
    display.show(count);
}

void loop()
{
    update();
    if (increment_button.is_just_released())
        change_count_by(0.1);
    if (decrement_button.is_just_released())
        change_count_by(-0.1);
}

void update()
{
    increment_button.update();
    decrement_button.update();
    display.update();
}

void change_count_by(float by)
{
    count += by;
    display.show(count);
}