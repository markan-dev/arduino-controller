#ifndef CHECKBOX_H
#define CHECKBOX_H

#include "button.h"

class CheckBox final
{
public:
    explicit CheckBox(uint8_t pin)
        : _button{pin},
          _toggled{false},
          _just_toggled_on{false},
          _just_toggled_off{false} {}

    CheckBox() = default;

    void update()
    {
        _button.update();
        if (_button.is_just_released())
        {
            _toggled = not _toggled;
            if (_toggled)
                _just_toggled_on = true;
            else
                _just_toggled_off = true;
        }
        else
        {
            _just_toggled_on = false;
            _just_toggled_off = false;
        }
    }

    bool set_toggled(bool toggled)
    {
        _toggled = toggled;
    }

    bool is_toggled() const
    {
        return _toggled;
    }

    bool is_just_toggled_on() const
    {
        return _just_toggled_on;
    }

    bool is_just_toggled_off() const
    {
        return _just_toggled_off;
    }

private:
    Button _button;
    bool _toggled;
    bool _just_toggled_on;
    bool _just_toggled_off;
};

#endif