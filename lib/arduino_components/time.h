#ifndef TIME_H
#define TIME_H

namespace ArduinoComponents
{
    class Time final
    {
    public:
        explicit Time(unsigned long (&get_time)())
            : _time{0},
              _get_time_fun{get_time} {}

        unsigned long get_delta()
        {
            const unsigned long old_time{_time};
            _time = _get_time_fun();
            return _time - old_time;
        }

    private:
        unsigned long _time;
        unsigned long (&_get_time_fun)();
    };
}

#endif