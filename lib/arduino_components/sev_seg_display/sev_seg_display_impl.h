#ifndef SEV_SEG_DISPLAY_SEV_SEG_DISPLAY_IMPL_H
#define SEV_SEG_DISPLAY_SEV_SEG_DISPLAY_IMPL_H

#include <Arduino.h>

#include "constants.h"
#include "output/digital_output.h"
#include "sev_seg_display.h"

namespace ArduinoComponents
{
    constexpr size_t pins_count{8};
    constexpr size_t dot_led_index{7};
    constexpr size_t dash_led_index{6};

    class SevSegDisplayImpl final : public SevSegDisplay
    {
    public:
        explicit SevSegDisplayImpl(const uint8_t display_pins[pins_count])
        {
            for (size_t i{0}; i < pins_count; ++i)
                _leds[i] = DigitalOutput{display_pins[i]};
        }

        SevSegDisplayImpl() = default;

        void clear() override
        {
            for (size_t i{0}; i < pins_count; ++i)
                _leds[i].turn_off();
        }

        void show(unsigned digit, bool dot = false) override
        {
            clear();
            show_segments(digit_segments[digit % 10]);
            if (dot)
                _leds[dot_led_index].turn_on();
        }

        void show_dash() override
        {
            clear();
            _leds[dash_led_index].turn_on();
        }

    private:
        DigitalOutput _leds[pins_count];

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