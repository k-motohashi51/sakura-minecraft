#include "usb_input_receiver.hpp"

#include <cstdio>
#include <cstring>

using Event = UsbInputReceiver::Event;

static bool expect(UsbInputReceiver& receiver, const uint8_t* bytes, size_t count,
                   uint32_t now, Event last)
{
    for (size_t i = 0; i < count; ++i) {
        const Event expected = i + 1 == count ? last : Event::None;
        if (receiver.receive(bytes[i], now) != expected) {
            std::fprintf(stderr, "Unexpected event at byte %zu (0x%02x)\n", i, bytes[i]);
            return false;
        }
    }
    return true;
}

static bool text(UsbInputReceiver& receiver, const char* bytes, uint32_t now, Event last)
{
    return expect(receiver, reinterpret_cast<const uint8_t*>(bytes), std::strlen(bytes), now, last);
}

int main()
{
    UsbInputReceiver receiver;
    uint8_t packet[INPUT_BRIDGE_PACKET_SIZE] = {
        INPUT_BRIDGE_MAGIC, INPUT_BRIDGE_VERSION, 'R', 'E', 'B', 'O', 'O', 'T', 0
    };
    packet[8] = inputBridgeChecksum(packet);

    // 改行で終わる独立したコマンドだけが再起動を要求できる。
    if (!text(receiver, "REBOOT_", 10, Event::None) ||
        !text(receiver, "FIRMWARE\r", 20, Event::Reboot) ||
        !text(receiver, "\n", 20, Event::None) ||
        !text(receiver, "xREBOOT_FIRMWARE\nREBOOT_FIRMWARE!\nREBOOT\n", 30, Event::None)) return 1;

    // パケットは分割して受信でき、ペイロードをテキスト扱いしない。
    if (!expect(receiver, packet, 3, 40, Event::None) ||
        !expect(receiver, packet + 3, sizeof(packet) - 3, 50, Event::Gamepad) ||
        std::memcmp(receiver.packet(), packet, sizeof(packet)) != 0 ||
        !text(receiver, "_FIRMWARE\n", 50, Event::None)) return 1;

    // 壊れたフレームの直後にも次の正規フレームを受信できる。
    packet[8] ^= 1;
    if (!expect(receiver, packet, sizeof(packet), 60, Event::None)) return 1;
    packet[8] ^= 1;
    if (!expect(receiver, packet, sizeof(packet), 60, Event::Gamepad)) return 1;
    packet[1] += 1;
    packet[8] = inputBridgeChecksum(packet);
    if (!expect(receiver, packet, sizeof(packet), 60, Event::None)) return 1;

    // bridge がパケットの途中で切れても、次の IDE セッションを受け付ける。
    if (!expect(receiver, packet, 2, 70, Event::None) ||
        !text(receiver, "REBOOT_FIRMWARE\n", 400, Event::Reboot) ||
        !text(receiver, "REBOOT_", 410, Event::None) ||
        !text(receiver, "FIRMWARE\n", 800, Event::None)) return 1;
    return 0;
}
