#ifndef OUTPUT_DIGITAL_OUTPUT_H
#define OUTPUT_DIGITAL_OUTPUT_H

#include <Arduino.h>

namespace ArduinoComponents
{
    class DigitalOutput final
    {
    public:
        explicit DigitalOutput(uint8_t pin, bool on = false) : _pin{pin}
        {
            pinMode(pin, OUTPUT);
            if (on)
                turn_on();
            else
                turn_off();
        }

        DigitalOutput() = default;

        void turn_on() const { digitalWrite(_pin, HIGH); }

        void turn_off() const { digitalWrite(_pin, LOW); }

    private:
        uint8_t _pin;
    };
}

#endif
