#ifndef UTILS_DELAYED_UPDATER_H
#define UTILS_DELAYED_UPDATER_H

#include <Arduino.h>

namespace ArduinoComponents
{
    class DelayedUpdater final
    {
    public:
        explicit DelayedUpdater(unsigned long delay)
            : _delay{delay},
              _time{0} {}

        DelayedUpdater() = default;

        bool can_update(unsigned long delta_time)
        {
            _time += delta_time;
            if (_time >= _delay)
            {
                _time %= _delay;
                return true;
            }
            return false;
        }

    private:
        unsigned long _delay;
        unsigned long _time;
    };
}

#endif