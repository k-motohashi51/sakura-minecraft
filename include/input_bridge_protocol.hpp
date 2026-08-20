#pragma once

#include <stdint.h>

constexpr uint8_t INPUT_BRIDGE_MAGIC =
    0xA5u;

constexpr uint8_t INPUT_BRIDGE_VERSION =
    0x01u;

constexpr uint8_t INPUT_BRIDGE_PACKET_SIZE =
    8u;

constexpr uint8_t INPUT_BRIDGE_FLAG_JUMP =
    1u << 0;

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