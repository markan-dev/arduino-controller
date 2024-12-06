#include <Arduino.h>

#include <button/button.h>
#include <serial_port.h>
#include <sev_seg_display/multi_sev_seg_display.h>
#include <sev_seg_display/sev_seg_display_impl.h>
#include <time.h>

using ArduinoComponents::Button;
using ArduinoComponents::MultiSevSegDisplay;
using ArduinoComponents::SerialPort;
using ArduinoComponents::SevSegDisplayImpl;
using ArduinoComponents::Time;

constexpr uint8_t display_pins[]{2, 3, 4, 5, 6, 7, 8, 9};
constexpr uint8_t digit_pins[]{10, 11, 12, 13};
constexpr unsigned long baud_rate{9600};

const String connection_message{"OK"};

Time time_getter{micros};
SerialPort port{};
Button button1{A5};
Button button2{A4};
SevSegDisplayImpl _digit_display{display_pins};
MultiSevSegDisplay<4> display{_digit_display, digit_pins};

void update(unsigned long delta_time);
void send_input();
void read_output();

void setup()
{
    port.connect(baud_rate);
    port.write_line(connection_message);
}

void loop()
{
    update(time_getter.get_delta());
    read_output();
    send_input();
}

void update(unsigned long delta_time)
{
    button1.update(delta_time);
    button2.update(delta_time);
    display.update(delta_time);
}

void send_input()
{
    if (button1.is_just_pressed())
        port.write_line("button1", true);
    if (button1.is_just_released())
        port.write_line("button1", false);
    if (button2.is_just_pressed())
        port.write_line("button2", true);
    if (button2.is_just_released())
        port.write_line("button2", false);
}

void read_output()
{
    const String input{port.read_line()};
    if (input.length() > 0)
        display.show(static_cast<int>(input.toInt()));
}
