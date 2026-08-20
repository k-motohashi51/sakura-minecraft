#include <Arduino.h>

#include "sakura_input.hpp"


void sakuraInputInit()
{
    pinMode(
        PIN_SW,
        INPUT
    );
}


GamepadState readSakuraInput()
{
    GamepadState input{};

    input.jump =
        digitalRead(PIN_SW) == LOW;

    while (Serial.available() > 0) {
        const int value = Serial.read();

        if (value == 0x55) {
            input.jump = true;
        }
    }

    return input;
}