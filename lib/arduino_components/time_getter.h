#ifndef TIME_GETTER
#define TIME_GETTER

namespace ArduinoComponents
{
    class TimeGetter final
    {
    public:
        explicit TimeGetter(unsigned long time = 0) : _time{time} {}

        unsigned long get_delta(unsigned long current_time)
        {
            const unsigned long old_time{_time};
            _time = current_time;
            return _time - old_time;
        }

    private:
        unsigned long _time;
    };
}

#endif