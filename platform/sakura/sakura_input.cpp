#include <Arduino.h>

#include "input_bridge_protocol.hpp"
#include "sakura_input.hpp"


static uint8_t receivePacket[
    INPUT_BRIDGE_PACKET_SIZE
];

static uint8_t receiveIndex = 0;

static GamepadState remoteInput{};

static uint16_t remoteButtons = 0;

static uint16_t pendingPressButtons = 0;

static unsigned long
lastPacketMs = 0;


static constexpr uint16_t
EDGE_BUTTON_MASK =
    INPUT_BRIDGE_BUTTON_JUMP |
    INPUT_BRIDGE_BUTTON_INVENTORY |
    INPUT_BRIDGE_BUTTON_TOGGLE_MODE |
    INPUT_BRIDGE_BUTTON_PLACE |
    INPUT_BRIDGE_BUTTON_BREAK |
    INPUT_BRIDGE_BUTTON_RD_DOWN |
    INPUT_BRIDGE_BUTTON_RD_UP |
    INPUT_BRIDGE_BUTTON_BENCHMARK;


static float decodeAxis(
    uint8_t value)
{
    const int8_t signedValue =
        static_cast<int8_t>(value);

    return
        static_cast<float>(
            signedValue
        ) / 127.0f;
}


static void decodePacket(
    const uint8_t* packet)
{
    const uint16_t buttons =
        inputBridgeButtons(
            packet
        );

    // gameUpdate()の間に押して離された
    // ボタンも失わないようにする
    const uint16_t newPresses =
        static_cast<uint16_t>(
            buttons &
            static_cast<uint16_t>(
                ~remoteButtons
            )
        );

    pendingPressButtons |=
        newPresses &
        EDGE_BUTTON_MASK;

    remoteButtons =
        buttons;


    remoteInput =
        GamepadState{};

    remoteInput.moveX =
        decodeAxis(packet[2]);

    remoteInput.moveY =
        decodeAxis(packet[3]);

    remoteInput.lookX =
        decodeAxis(packet[4]);

    remoteInput.lookY =
        decodeAxis(packet[5]);


    remoteInput.jump =
        (buttons &
         INPUT_BRIDGE_BUTTON_JUMP) != 0;

    remoteInput.descend =
        (buttons &
         INPUT_BRIDGE_BUTTON_DESCEND) != 0;

    remoteInput.inventory =
        (buttons &
         INPUT_BRIDGE_BUTTON_INVENTORY) != 0;

    remoteInput.toggleMode =
        (buttons &
         INPUT_BRIDGE_BUTTON_TOGGLE_MODE) != 0;

    remoteInput.placeBlock =
        (buttons &
         INPUT_BRIDGE_BUTTON_PLACE) != 0;

    remoteInput.breakBlock =
        (buttons &
         INPUT_BRIDGE_BUTTON_BREAK) != 0;

    remoteInput.renderDistanceDown =
        (buttons &
         INPUT_BRIDGE_BUTTON_RD_DOWN) != 0;

    remoteInput.renderDistanceUp =
        (buttons &
         INPUT_BRIDGE_BUTTON_RD_UP) != 0;

    remoteInput.toggleBenchmark =
        (buttons &
         INPUT_BRIDGE_BUTTON_BENCHMARK) != 0;


    lastPacketMs =
        millis();
}


static void receivePcInput()
{
    while (Serial.available() > 0) {

        const uint8_t value =
            static_cast<uint8_t>(
                Serial.read()
            );

        if (receiveIndex == 0 &&
            value != INPUT_BRIDGE_MAGIC) {

            continue;
        }

        receivePacket[receiveIndex++] =
            value;

        if (receiveIndex <
            INPUT_BRIDGE_PACKET_SIZE) {

            continue;
        }

        if (
            receivePacket[1] ==
                INPUT_BRIDGE_VERSION &&
            receivePacket[
                INPUT_BRIDGE_PACKET_SIZE - 1
            ] ==
                inputBridgeChecksum(
                    receivePacket
                )
        ) {
            decodePacket(
                receivePacket
            );
        }

        receiveIndex = 0;
    }
}


void sakuraInputInit()
{
    pinMode(
        PIN_SW,
        INPUT
    );
}


GamepadState readSakuraInput()
{
    receivePcInput();

    // PC側が停止した場合の
    // stuck input防止
    if (
        millis() - lastPacketMs >
        250
    ) {
        remoteInput =
            GamepadState{};

        remoteButtons = 0;
        pendingPressButtons = 0;
    }


    GamepadState input =
        remoteInput;


    // 描画中などに一瞬だけ押された
    // ボタンを1 gameUpdateだけ再現する
    const uint16_t pressed =
        pendingPressButtons;

    pendingPressButtons = 0;


    if (pressed &
        INPUT_BRIDGE_BUTTON_JUMP) {

        input.jump = true;
    }

    if (pressed &
        INPUT_BRIDGE_BUTTON_INVENTORY) {

        input.inventory = true;
    }

    if (pressed &
        INPUT_BRIDGE_BUTTON_TOGGLE_MODE) {

        input.toggleMode = true;
    }

    if (pressed &
        INPUT_BRIDGE_BUTTON_PLACE) {

        input.placeBlock = true;
    }

    if (pressed &
        INPUT_BRIDGE_BUTTON_BREAK) {

        input.breakBlock = true;
    }

    if (pressed &
        INPUT_BRIDGE_BUTTON_RD_DOWN) {

        input.renderDistanceDown = true;
    }

    if (pressed &
        INPUT_BRIDGE_BUTTON_RD_UP) {

        input.renderDistanceUp = true;
    }

    if (pressed &
        INPUT_BRIDGE_BUTTON_BENCHMARK) {

        input.toggleBenchmark = true;
    }


    // 実機PIN_SWも引き続き有効
    if (digitalRead(PIN_SW) == LOW) {
        input.jump = true;
    }


    return input;
}