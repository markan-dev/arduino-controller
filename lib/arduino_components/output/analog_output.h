#ifndef OUTPUT_ANALOG_OUTPUT
#define OUTPUT_ANALOG_OUTPUT

#include <Arduino.h>

namespace ArduinoComponents
{
    class AnalogOutput
    {
    public:
        explicit AnalogOutput(uint8_t pin, int value = 0) : _pin{pin}
        {
            pinMode(pin, OUTPUT);
            analogWrite(pin, value);
        }

        void set_value(int value) const { analogWrite(_pin, value); }

        AnalogOutput() = default;

    private:
        uint8_t _pin;
    };
}

#endif