#ifndef MULTI_SEV_SEG_DISPLAY_H
#define MULTI_SEV_SEG_DISPLAY_H

#include "output.h"
#include "sev_seg_display.h"
#include "utils/count_int_digits.h"

enum class CharType
{
    empty,
    digit,
    dash,
};

struct Char
{
    CharType type;
    uint8_t value;
    bool has_dot;
};

template <size_t N>
class MultiSevSegDisplay final
{
public:
    explicit MultiSevSegDisplay(
        SevSegDisplay &&display,
        const uint8_t digit_pins[N])
        : _display{display},
          _char_index{0}
    {
        for (size_t i{0}; i < N; ++i)
        {
            _digits[i] = Output{digit_pins[i], true};
            _displayed_chars[i] = Char{};
        }
    }

    MultiSevSegDisplay() = default;

    void show(int number)
    {
        clear();
        size_t offset{0};
        if (number < 0)
        {
            _displayed_chars[offset++].type = CharType::dash;
            number = -number;
        }
        const size_t digits{count_int_digits(number)};
        for (size_t i{0}; i < N - offset and i < digits; ++i)
        {
            const size_t char_index{N - 1 - i};
            _displayed_chars[char_index].type = CharType::digit;
            _displayed_chars[char_index].value = number % 10;
            number /= 10;
        }
    }

    void update()
    {
        const Char character{_displayed_chars[_char_index]};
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
        blink_digit();
        _char_index = (_char_index + 1) % N;
    }

    void clear()
    {
        for (size_t i{0}; i < N; ++i)
            _displayed_chars[i] = Char{};
    }

private:
    SevSegDisplay _display;
    Output _digits[N];
    Char _displayed_chars[N];
    size_t _char_index;

    void blink_digit()
    {
        _digits[_char_index].turn_off();
        delay(1);
        _digits[_char_index].turn_on();
    }
};

#endif