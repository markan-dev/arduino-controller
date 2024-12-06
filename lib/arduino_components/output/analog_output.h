#ifndef OUTPUT_ANALOG_OUTPUT
#define OUTPUT_ANALOG_OUTPUT

#include <Arduino.h>

namespace ArduinoComponents
{
    class DigitalOutput
    {
    public:
        explicit DigitalOutput(uint8_t pin, int value = 0) : _pin{pin}
        {
            pinMode(pin, OUTPUT);
            analogWrite(pin, value);
        }

        void set_value(int value) const { analogWrite(_pin, value); }

        DigitalOutput() = default;

    private:
        uint8_t _pin;
    };
}

#endif