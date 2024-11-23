#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

constexpr unsigned long update_cooldown{10};

class Button final
{
public:
    explicit Button(uint8_t pin)
        : _pin{pin},
          _last_update_time{millis()},
          _pressed{false},
          _just_pressed{false}

    {
        pinMode(pin, INPUT_PULLUP);
    }

    Button() = default;

    void update()
    {
        const unsigned long now{millis()};
        if (now - _last_update_time <= update_cooldown)
        {
            _just_pressed = false;
            _just_released = false;
            return;
        }
        const bool old_pressed{_pressed};
        _pressed = digitalRead(_pin) == LOW;
        _last_update_time = now;
        _just_pressed = _pressed and not old_pressed;
        _just_released = not _pressed and old_pressed;
    }

    bool is_pressed() const
    {
        return _pressed;
    }

    bool is_just_pressed() const
    {
        return _just_pressed;
    }

    bool is_just_released() const
    {
        return _just_released;
    }

private:
    uint8_t _pin;
    unsigned long _last_update_time;
    bool _pressed;
    bool _just_pressed;
    bool _just_released;
};

#endif