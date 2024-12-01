#ifndef SERIAL_PORT_H
#define SERIAL_PORT_H

#include <Arduino.h>

namespace ArduinoComponents
{
    class SerialPort final
    {
    public:
        explicit SerialPort() : _buffer{} {}

        void connect(unsigned long baud) const
        {
            Serial.begin(baud);
            Serial.setTimeout(0);
        }

        template <typename... Args>
        void write_line(Args... args) const
        {
            (Serial.print(args), ...);
            Serial.println();
        }

        String read_line()
        {
            while (Serial.available() > 0)
            {
                const char c{static_cast<char>(Serial.read())};
                if (c == '\n')
                {
                    const String buffer{_buffer};
                    _buffer = "";
                    return buffer;
                }
                else
                {
                    _buffer += c;
                }
            }
            return "";
        }

    private:
        String _buffer;
    };
}

#endif