#include <Arduino.h>

#include <button/button.h>
#include <serial_port.h>
#include <proximity_sensor.h>
#include <time/time.h>

using ArduinoComponents::Button;
using ArduinoComponents::ProximitySensor;
using ArduinoComponents::SerialPort;
using ArduinoComponents::Time;

constexpr unsigned long baud_rate{9600};

const String connection_message{"OK"};

unsigned proximity{0};

Time time{micros};
SerialPort port{};
ProximitySensor sensor{2};
Button button1{3};
Button button2{4};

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
    update(time.get_delta());
    read_output();
    send_input();
}

void update(unsigned long delta_time)
{
    button1.update(delta_time);
    button2.update(delta_time);
    sensor.update(delta_time, proximity);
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
        proximity = input.toInt();
}
