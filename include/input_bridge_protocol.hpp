#pragma once

#include <stdint.h>

constexpr uint8_t INPUT_BRIDGE_MAGIC =
    0xA5u;

constexpr uint8_t INPUT_BRIDGE_VERSION =
    0x03u;

constexpr uint8_t INPUT_BRIDGE_PACKET_SIZE =
    9u;


// button bits
constexpr uint16_t INPUT_BRIDGE_BUTTON_JUMP =
    1u << 0;

constexpr uint16_t INPUT_BRIDGE_BUTTON_DESCEND =
    1u << 1;

constexpr uint16_t INPUT_BRIDGE_BUTTON_INVENTORY =
    1u << 2;

constexpr uint16_t INPUT_BRIDGE_BUTTON_TOGGLE_MODE =
    1u << 3;

constexpr uint16_t INPUT_BRIDGE_BUTTON_PLACE =
    1u << 4;

constexpr uint16_t INPUT_BRIDGE_BUTTON_BREAK =
    1u << 5;

constexpr uint16_t INPUT_BRIDGE_BUTTON_RD_DOWN =
    1u << 6;

constexpr uint16_t INPUT_BRIDGE_BUTTON_RD_UP =
    1u << 7;

constexpr uint16_t INPUT_BRIDGE_BUTTON_SETTINGS =
    1u << 8;


inline uint8_t inputBridgeChecksum(
    const uint8_t* packet)
{
    uint8_t checksum = 0;

    for (uint8_t i = 0;
         i < INPUT_BRIDGE_PACKET_SIZE - 1;
         ++i) {

        checksum ^= packet[i];
    }

    return checksum;
}


inline uint16_t inputBridgeButtons(
    const uint8_t* packet)
{
    return
        static_cast<uint16_t>(packet[6]) |
        (
            static_cast<uint16_t>(packet[7])
            << 8
        );
}
