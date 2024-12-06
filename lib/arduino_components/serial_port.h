#ifndef SERIAL_PORT_H
#define SERIAL_PORT_H

#include <Arduino.h>

namespace ArduinoComponents
{
    class SerialPort final
    {
    public:
        explicit SerialPort(char value_separator = ';')
            : _value_separator{value_separator},
              _buffer{} {}

        void connect(unsigned long baud) const { Serial.begin(baud); }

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
                    return flush_buffer();
                else
                    _buffer += c;
            }
            return "";
        }

    private:
        char _value_separator;
        String _buffer;

        template <typename T, typename... Args>
        void write_separed_fields(T field, Args... rest) const
        {
            Serial.print(field);
            if constexpr (sizeof...(rest) > 0)
            {
                Serial.print(_value_separator);
                write_separed_fields(rest...);
            }
        }

        String flush_buffer()
        {
            const String buffer{_buffer};
            _buffer = "";
            return buffer;
        }
    };
}

#endif