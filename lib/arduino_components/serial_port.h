#ifndef SERIAL_PORT_H
#define SERIAL_PORT_H

#include <Arduino.h>

namespace ArduinoComponents
{
    constexpr char field_separator{';'};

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
            write_separed_fields(args...);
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

        template <typename T, typename... Args>
        void write_separed_fields(T field, Args... rest) const
        {
            Serial.print(field);
            if constexpr (sizeof...(rest) > 0)
            {
                Serial.print(field_separator);
                write_separed_fields(rest...);
            }
        }
    };
}

#endif