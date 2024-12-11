#ifndef INTERVAL_H
#define INTERVAL_H

namespace ArduinoComponents
{
    class Interval
    {
    public:
        explicit Interval(unsigned long duration)
            : _time{0},
              _duration{duration},
              _timeout{false} {}
        Interval() = default;

        void update(unsigned long delta_time)
        {
            _time += delta_time;
            _timeout = _time >= _duration;
            if (_timeout)
                _time = 0;
        }

        void set_duration(unsigned long duration) { _duration = duration; }

        bool timeout() const { return _timeout; }

    private:
        unsigned long _time;
        unsigned long _duration;
        bool _timeout;
    };
}

#endif