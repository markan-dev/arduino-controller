#ifndef BUTTON_CHECKBOX_H
#define BUTTON_CHECKBOX_H

#include "button.h"

namespace ArduinoComponents
{
    class CheckBox final
    {
    public:
        explicit CheckBox(uint8_t pin, unsigned long update_delay = 10000UL)
            : _button{pin, update_delay},
              _toggled{false},
              _just_toggled_on{false},
              _just_toggled_off{false} {}

        CheckBox() = default;

        void update(unsigned long delta_time)
        {
            _button.update(delta_time);
            if (_button.is_just_released())
                update_flags();
            else
                clear_just_flags();
        }

        bool set_toggled(bool toggled) { _toggled = toggled; }

        bool is_toggled() const { return _toggled; }

        bool is_just_toggled_on() const { return _just_toggled_on; }

        bool is_just_toggled_off() const { return _just_toggled_off; }

    private:
        Button _button;
        bool _toggled;
        bool _just_toggled_on;
        bool _just_toggled_off;

        void update_flags()
        {
            _toggled = not _toggled;
            if (_toggled)
                _just_toggled_on = true;
            else
                _just_toggled_off = true;
        }

        void clear_just_flags()
        {
            _just_toggled_on = false;
            _just_toggled_off = false;
        }
    };
}

#endif