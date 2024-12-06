#ifndef SEV_SEG_DISPLAY_MULTI_SEV_SEG_DISPLAY_H
#define SEV_SEG_DISPLAY_MULTI_SEV_SEG_DISPLAY_H

#include "count_int_digits.h"
#include "output/digital_output.h"
#include "sev_seg_display.h"
#include "utils/delayed_updater.h"

namespace ArduinoComponents
{
    enum class CharType
    {
        empty,
        digit,
        dash,
    };

    struct Char
    {
        CharType type;
        unsigned value;
        bool has_dot;
    };

    template <size_t N>
    class MultiSevSegDisplay final
    {
    public:
        explicit MultiSevSegDisplay(
            SevSegDisplay &display,
            const uint8_t digit_pins[N],
            unsigned long update_delay = 2000UL)
            : _display{display},
              _char_index{0},
              _delayed_updater{update_delay}
        {
            clear();
            for (size_t i{0}; i < N; ++i)
                _digits[i] = DigitalOutput{digit_pins[i], true};
        }

        MultiSevSegDisplay() = default;

        void show(int number)
        {
            clear();
            set_displayed_chars(number);
        }

        void show(float number, size_t precision = 1)
        {
            clear();
            fill_with_digits(precision + 1, 0);
            add_dot(from_end(precision));
            set_displayed_chars(
                static_cast<int>(round(number * pow(10, precision))));
        }

        void update(unsigned long delta_time)
        {
            if (_delayed_updater.can_update(delta_time))
            {
                _digits[_char_index].turn_on();
                _char_index = (_char_index + 1) % N;
                show_char(_displayed_chars[_char_index]);
                _digits[_char_index].turn_off();
            }
        }

        void clear()
        {
            for (size_t i{0}; i < N; ++i)
                _displayed_chars[i] = Char{};
        }

        void add_dot(size_t index)
        {
            if (char_index_is_valid(index))
                _displayed_chars[index].has_dot = true;
        }

        void remove_dot(size_t index)
        {
            if (char_index_is_valid(index))
                _displayed_chars[index].has_dot = false;
        }

    private:
        SevSegDisplay &_display;
        DigitalOutput _digits[N];
        Char _displayed_chars[N];
        size_t _char_index;
        DelayedUpdater _delayed_updater;

        size_t from_end(size_t index) const
        {
            return N - 1 - index;
        }

        bool char_index_is_valid(size_t index) const
        {
            return index >= 0 and index < N;
        }

        void add_dash(size_t index)
        {
            if (char_index_is_valid(index))
                _displayed_chars[index].type = CharType::dash;
        }

        void fill_with_digits(size_t length, unsigned digit)
        {
            for (size_t i{0}; i < length and i < N; ++i)
                set_digit(from_end(i), digit);
        }

        void set_displayed_chars(int number)
        {
            int number_reader{abs(number)};
            const size_t digits{count_int_digits(number_reader)};
            for (size_t i{0}; i < digits and i < N; ++i, number_reader /= 10)
                set_digit(from_end(i), number_reader % 10);
            if (number < 0)
                add_dash(0);
        }

        void set_digit(size_t index, unsigned digit)
        {
            _displayed_chars[index].type = CharType::digit;
            _displayed_chars[index].value = digit;
        }

        void show_char(const Char &character)
        {
            switch (character.type)
            {
            case CharType::dash:
                _display.show_dash();
                break;
            case CharType::digit:
                _display.show(character.value, character.has_dot);
                break;
            default:
                _display.clear();
                break;
            }
        }
    };
}

#endif