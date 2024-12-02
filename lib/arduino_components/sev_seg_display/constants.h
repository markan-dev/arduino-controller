#ifndef SEV_SEG_DISPLAY_CONSTANTS_H
#define SEV_SEG_DISPLAY_CONSTANTS_H

#include <Arduino.h>

namespace ArduinoComponents
{
    constexpr uint8_t digit_segments[]{
        0b1111110,
        0b0110000,
        0b1101101,
        0b1111001,
        0b0110011,
        0b1011011,
        0b1011111,
        0b1110000,
        0b1111111,
        0b1111011,
    };
}

#endif