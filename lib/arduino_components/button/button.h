#ifndef BUTTON_BUTTON_H
#define BUTTON_BUTTON_H

#include <Arduino.h>

#include "utils/delayed_updater.h"

namespace ArduinoComponents
{
    class Button final
    {
    public:
        explicit Button(uint8_t pin, unsigned long update_delay = 10000UL)
            : _pin{pin},
              _delayed_updater{DelayedUpdater{update_delay}},
              _pressed{false},
              _just_pressed{false}
        {
            pinMode(pin, INPUT_PULLUP);
        }

        Button() = default;

        void update(unsigned long delta_time)
        {
            if (_delayed_updater.can_update(delta_time))
                update_flags();
            else
                clear_just_flags();
        }

        bool is_pressed() const { return _pressed; }

        bool is_just_pressed() const { return _just_pressed; }

        bool is_just_released() const { return _just_released; }

    private:
        uint8_t _pin;
        DelayedUpdater _delayed_updater;
        bool _pressed;
        bool _just_pressed;
        bool _just_released;

        void update_flags()
        {
            const bool old_pressed{_pressed};
            _pressed = digitalRead(_pin) == LOW;
            _just_pressed = _pressed and not old_pressed;
            _just_released = not _pressed and old_pressed;
        }

        void clear_just_flags()
        {
            _just_pressed = false;
            _just_released = false;
        }
    };
}

#endif