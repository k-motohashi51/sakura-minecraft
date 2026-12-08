#pragma once

#include "input_bridge_protocol.hpp"

class UsbInputReceiver {
public:
    enum class Event { None, Gamepad, Reboot };

    // コントローラー入力を解除する時間を過ぎたら、途中の受信も破棄する。
    static constexpr uint32_t inputTimeoutMs = 250;

    Event receive(uint8_t byte, uint32_t now)
    {
        if (now - lastByteMs_ > inputTimeoutMs) {
            packetSize_ = 0;
            commandSize_ = 0;
        }
        lastByteMs_ = now;

        if (packetSize_ != 0 || byte == INPUT_BRIDGE_MAGIC) {
            commandSize_ = 0;
            packet_[packetSize_++] = byte;
            if (packetSize_ == INPUT_BRIDGE_PACKET_SIZE) {
                packetSize_ = 0;
                if (packet_[1] == INPUT_BRIDGE_VERSION &&
                    packet_[INPUT_BRIDGE_PACKET_SIZE - 1] == inputBridgeChecksum(packet_)) {
                    return Event::Gamepad;
                }
            }
            return Event::None;
        }

        static constexpr char command[] = "REBOOT_FIRMWARE";
        if (byte == '\r' || byte == '\n') {
            const bool complete = commandSize_ == sizeof(command) - 1;
            commandSize_ = 0;
            return complete ? Event::Reboot : Event::None;
        }
        if (commandSize_ < sizeof(command) - 1 && byte == command[commandSize_]) {
            ++commandSize_;
        } else {
            commandSize_ = sizeof(command); // 改行までこの行を無視する。
        }
        return Event::None;
    }

    const uint8_t* packet() const { return packet_; }

private:
    uint8_t packet_[INPUT_BRIDGE_PACKET_SIZE]{};
    uint8_t packetSize_ = 0;
    uint8_t commandSize_ = 0;
    uint32_t lastByteMs_ = 0;
};
