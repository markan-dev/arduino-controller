#ifndef SEV_SEG_DISPLAY_SEV_SEG_DISPLAY_H
#define SEV_SEG_DISPLAY_SEV_SEG_DISPLAY_H

namespace ArduinoComponents
{
    class SevSegDisplay
    {
    public:
        virtual void show(unsigned digit, bool dot) = 0;

        virtual void show_dash() = 0;

        virtual void clear() = 0;

        virtual ~SevSegDisplay() = default;
    };
}

#endif