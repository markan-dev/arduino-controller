#ifndef DELAYED_UPDATER_H
#define DELAYED_UPDATER_H

#include <Arduino.h>

constexpr unsigned long update_cooldown{10};

class DelayedUpdater final
{
public:
    explicit DelayedUpdater(unsigned long delay)
        : _delay{delay},
          _last_update_time{millis()} {}

    DelayedUpdater() = default;

    bool can_update()
    {
        const unsigned long now{millis()};
        if (now - _last_update_time > update_cooldown)
        {
            _last_update_time = now;
            return true;
        }
        return false;
    }

private:
    unsigned long _delay;
    unsigned long _last_update_time;
};

#endif