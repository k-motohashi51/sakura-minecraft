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

    // GR-SAKURAのユーザスイッチ
    // 押下時LOW
    input.jump =
        digitalRead(PIN_SW) == LOW;

    return input;
}