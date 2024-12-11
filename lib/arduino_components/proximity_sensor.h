#ifndef PROXIMITY_SENSOR_H
#define PROXIMITY_SENSOR_H

#include <Arduino.h>

#include "output/digital_output.h"
#include "time/interval.h"

namespace ArduinoComponents
{
    class ProximitySensor final
    {
    public:
        explicit ProximitySensor(
            uint8_t led_pin,
            unsigned max_proximity = 255U,
            unsigned frequency_change_step = 25U,
            unsigned long time_step = 100000UL)
            : _max_proximity{max_proximity},
              _frequency_change_step{frequency_change_step},
              _time_step{time_step},
              _can_set_duration{true},
              _led{led_pin},
              _interval{0} {}
        ProximitySensor() = default;

        void update(unsigned long time_delta, unsigned proximity)
        {
            _interval.update(time_delta);
            if (_interval.timeout() and (_can_set_duration = not _can_set_duration))
            {
                _interval.set_duration(
                    proximity / _frequency_change_step * _time_step);
            }

            if (proximity >= _max_proximity)
                _led.turn_off();
            else if (proximity < _frequency_change_step)
                _led.turn_on();
            else if (_interval.timeout())
                _led.toggle();
        }

    private:
        unsigned _max_proximity;
        unsigned _frequency_change_step;
        unsigned long _time_step;
        bool _can_set_duration;
        DigitalOutput _led;
        Interval _interval;
    };
}

#endif