#ifndef OUTPUT_H
#define OUTPUT_H

#include <Arduino.h>

namespace ArduinoComponents
{
    class Output final
    {
    public:
        explicit Output(uint8_t pin, bool on = false) : _pin{pin}
        {
            pinMode(pin, OUTPUT);
            if (on)
                turn_on();
            else
                turn_off();
        }

        Output() = default;

        void turn_on() { digitalWrite(_pin, HIGH); }

        void turn_off() { digitalWrite(_pin, LOW); }

    private:
        uint8_t _pin;
    };
}

#endif
