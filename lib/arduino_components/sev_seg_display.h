#ifndef SEV_SEG_DISPLAY_H
#define SEV_SEG_DISPLAY_H

#include <Arduino.h>

#include "output.h"

namespace ArduinoComponents
{
    constexpr size_t pins_count{8};
    constexpr size_t digits_count{10};
    constexpr size_t dot_led_index{7};
    constexpr size_t dash_led_index{6};

    constexpr uint8_t digit_segments[digits_count]{
        0b1111110,
        0b0110000,
        0b1101101,
        0b1111001,
        0b0110011,
        0b1011011,
        0b1011111,
        0b1110000,
        0b1111111,
        0b1111011,
    };

    class SevSegDisplay final
    {
    public:
        explicit SevSegDisplay(const uint8_t display_pins[pins_count])
        {
            for (size_t i{0}; i < pins_count; ++i)
                _leds[i] = Output{display_pins[i]};
        }

        void clear()
        {
            for (size_t i{0}; i < pins_count; ++i)
                _leds[i].turn_off();
        }

        void show(unsigned digit, bool dot = false)
        {
            clear();
            show_segments(digit_segments[digit % 10]);
            if (dot)
                _leds[dot_led_index].turn_on();
        }

        void show_dash()
        {
            clear();
            _leds[dash_led_index].turn_on();
        }

    private:
        Output _leds[pins_count];

        void show_segments(const uint8_t segments)
        {
            uint8_t read_bit{1 << (pins_count - 2)};
            for (size_t i{0}; i < pins_count - 1; ++i, read_bit >>= 1)
                if (segments & read_bit)
                    _leds[i].turn_on();
        }
    };
}

#endif