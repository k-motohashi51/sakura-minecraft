#include <Arduino.h>

#include "input_bridge_protocol.hpp"
#include "sakura_input.hpp"


static uint8_t receivePacket[
    INPUT_BRIDGE_PACKET_SIZE
];

static uint8_t receiveIndex = 0;

static GamepadState remoteInput{};

static unsigned long
lastPacketMs = 0;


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
    remoteInput = GamepadState{};

    remoteInput.moveX =
        decodeAxis(packet[2]);

    remoteInput.moveY =
        decodeAxis(packet[3]);

    remoteInput.lookX =
        decodeAxis(packet[4]);

    remoteInput.lookY =
        decodeAxis(packet[5]);

    remoteInput.jump =
        (packet[6] &
         INPUT_BRIDGE_FLAG_JUMP) != 0;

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

    // PC側が停止したとき、
    // 最後の入力が入りっぱなしになるのを防ぐ
    if (
        millis() - lastPacketMs >
        250
    ) {
        remoteInput =
            GamepadState{};
    }

    GamepadState input =
        remoteInput;

    // PIN_SWは引き続き使用可能
    if (digitalRead(PIN_SW) == LOW) {
        input.jump = true;
    }

    return input;
}