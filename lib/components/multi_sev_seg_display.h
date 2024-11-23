#ifndef MULTI_SEV_SEG_DISPLAY_H
#define MULTI_SEV_SEG_DISPLAY_H

#include "output.h"
#include "sev_seg_display.h"

enum class CharType
{
    empty,
    digit,
    dash,
};

struct Char
{
    CharType type;
    bool has_dot;
    uint8_t value;

    void clear()
    {
        type = CharType::empty;
        has_dot = false;
        value = 0;
    }
};

template <size_t N>
class MultiSevSegDisplay final
{
public:
    explicit MultiSevSegDisplay(SevSegDisplay &&display, const uint8_t digit_pins[N])
        : _display{display},
          _char_index{0}
    {
        for (size_t i{0}; i < N; ++i)
        {
            _digits[i] = Output{digit_pins[i], true};
            _displayed_chars[i] = Char{};
        }
    }

    void display_number(float number)
    {
        size_t i{0};
        if (number < 0)
        {
            _displayed_chars[i++].type = CharType::dash;
            number = -number;
        }
        const unsigned int_part{count_int_digits(number)};
        if (int_part > N)
        {
            clear();
            return;
        }
        number *= pow(10, N - int_part - i);
        unsigned int_number{static_cast<unsigned>(number + 0.5)};
        const unsigned decimal_part{count_int_digits(int_number / static_cast<unsigned>(pow(10, int_part) + 0.5))};
        for (unsigned i{0}; i < decimal_part; ++i)
        {
            if (int_number % 10 != 0)
                break;
            int_number /= 10;
        }
        const unsigned visible_digits{count_int_digits(int_number)};
        size_t dot_index{N - 1 - visible_digits + int_part};
        for (; i < N - visible_digits; ++i)
            _displayed_chars[i].clear();

        unsigned reader{static_cast<unsigned>(pow(10, visible_digits - 1) + 0.5)};
        for (; i < N; ++i)
        {
            const uint8_t value{static_cast<uint8_t>(int_number / reader)};
            _displayed_chars[i].type = CharType::digit;
            _displayed_chars[i].value = value;
            _displayed_chars[i].has_dot = i == dot_index and i < N - 1;
            int_number -= reader * value;
            reader /= 10;
        }
    }

    void update()
    {
        const Char character{_displayed_chars[_char_index]};
        switch (character.type)
        {
        case CharType::dash:
            _display.display_dash();
            blink_digit();
            break;
        case CharType::digit:
            _display.display_digit(character.value, character.has_dot);
            blink_digit();
            break;
        default:
            _display.clear();
            blink_digit();
            break;
        }
        _char_index = (_char_index + 1) % N;
    }

    void clear()
    {
        for (size_t i{0}; i < N; ++i)
        {
            _digits[i].turn_on();
            _displayed_chars[i].clear();
        }
        _char_index = 0;
    }

private:
    void blink_digit()
    {
        _digits[_char_index].turn_off();
        delay(1);
        _digits[_char_index].turn_on();
    }

    unsigned count_int_digits(int number) const
    {
        unsigned count{0};
        do
        {
            number /= 10;
            ++count;
        } while (number > 0);
        return count;
    }

    SevSegDisplay _display;
    Output _digits[N];
    Char _displayed_chars[N];
    size_t _char_index;
};

#endif