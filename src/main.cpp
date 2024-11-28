#include <Arduino.h>

#include <button.h>
#include <output.h>
#include <sev_seg_display.h>
#include <time_getter.h>
#include <multi_sev_seg_display.h>

using ArduinoComponents::Button;
using ArduinoComponents::MultiSevSegDisplay;
using ArduinoComponents::SevSegDisplay;
using ArduinoComponents::TimeGetter;

constexpr uint8_t display_pins[]{2, 3, 4, 5, 6, 7, 8, 9};
constexpr uint8_t digit_pins[]{10, 11, 12, 13};

TimeGetter time_getter{};
Button increment_button{A4};
Button decrement_button{A5};
MultiSevSegDisplay<4> display{SevSegDisplay{display_pins}, digit_pins};

float count{0};
unsigned long time{0};

void update(unsigned long delta_time);
void change_count_by(float by);

void setup()
{
    display.show(count);
}

void loop()
{
    update(time_getter.get_delta(micros()));
    if (increment_button.is_just_released())
        change_count_by(0.1);
    if (decrement_button.is_just_released())
        change_count_by(-0.1);
}

void update(unsigned long delta_time)
{
    increment_button.update(delta_time);
    decrement_button.update(delta_time);
    display.update(delta_time);
}

void change_count_by(float by)
{
    count += by;
    display.show(count);
}