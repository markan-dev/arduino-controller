#ifndef SEV_SEG_DISPLAY_COUNT_INT_DIGITS_H
#define SEV_SEG_DISPLAY_COUNT_INT_DIGITS_H

#include <Arduino.h>

namespace ArduinoComponents
{
    static size_t count_int_digits(int number)
    {
        size_t count{0};
        do
        {
            number /= 10;
            ++count;
        } while (number > 0);
        return count;
    }
}

#endif