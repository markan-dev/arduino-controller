#ifndef OUTPUT_DIGITAL_OUTPUT_H
#define OUTPUT_DIGITAL_OUTPUT_H

#include <Arduino.h>

namespace ArduinoComponents
{
    class DigitalOutput final
    {
    public:
        explicit DigitalOutput(uint8_t pin, bool on = false)
            : _pin{pin},
              _state{false}
        {
            pinMode(pin, OUTPUT);
            if (on)
                turn_on();
            else
                turn_off();
        }

        DigitalOutput() = default;

        void turn_on()
        {
            digitalWrite(_pin, HIGH);
            _state = true;
        }

        void turn_off()
        {
            digitalWrite(_pin, LOW);
            _state = false;
        }

        void toggle()
        {
            if (_state)
                turn_off();
            else
                turn_on();
        }

    private:
        uint8_t _pin;
        bool _state;
    };
}

#endif
