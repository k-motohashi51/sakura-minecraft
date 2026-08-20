#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>

#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

#include "input.hpp"
#include "input_bridge_protocol.hpp"
#include "sdl_input.hpp"


static uint8_t encodeAxis(
    float value)
{
    value =
        std::clamp(
            value,
            -1.0f,
            1.0f
        );

    const int encoded =
        static_cast<int>(
            std::lround(
                value * 127.0f
            )
        );

    return static_cast<uint8_t>(
        static_cast<int8_t>(
            encoded
        )
    );
}


static bool writeAll(
    int fd,
    const uint8_t* data,
    size_t size)
{
    while (size > 0) {

        const ssize_t written =
            write(
                fd,
                data,
                size
            );

        if (written <= 0) {
            return false;
        }

        data += written;
        size -=
            static_cast<size_t>(
                written
            );
    }

    return true;
}


static int openSerial(
    const char* path)
{
    const int fd =
        open(
            path,
            O_WRONLY |
            O_NOCTTY
        );

    if (fd < 0) {
        return -1;
    }

    termios options{};

    if (tcgetattr(
            fd,
            &options) != 0) {

        close(fd);
        return -1;
    }

    cfmakeraw(
        &options
    );

    cfsetispeed(
        &options,
        B115200
    );

    cfsetospeed(
        &options,
        B115200
    );

    if (tcsetattr(
            fd,
            TCSANOW,
            &options) != 0) {

        close(fd);
        return -1;
    }

    return fd;
}


int main(
    int argc,
    char** argv)
{
    if (argc != 2) {
        std::printf(
            "usage: controller_bridge "
            "/dev/cu.usbmodem...\n"
        );

        return 1;
    }

    const int serialFd =
        openSerial(
            argv[1]
        );

    if (serialFd < 0) {
        std::perror(
            "open serial"
        );

        return 1;
    }

    if (!SDL_Init(
            SDL_INIT_GAMEPAD)) {

        std::printf(
            "SDL Init error: %s\n",
            SDL_GetError()
        );

        close(serialFd);
        return 1;
    }

    int count = 0;

    SDL_JoystickID* ids =
        SDL_GetGamepads(
            &count
        );

    if (!ids ||
        count == 0) {

        std::printf(
            "No gamepad found\n"
        );

        SDL_free(ids);
        SDL_Quit();
        close(serialFd);

        return 1;
    }

    SDL_Gamepad* pad =
        SDL_OpenGamepad(
            ids[0]
        );

    SDL_free(ids);

    if (!pad) {
        std::printf(
            "Open gamepad error: %s\n",
            SDL_GetError()
        );

        SDL_Quit();
        close(serialFd);

        return 1;
    }

    std::printf(
        "Controller: %s\n",
        SDL_GetGamepadName(pad)
    );

    std::printf(
        "Serial: %s\n",
        argv[1]
    );

    bool running = true;

    while (running) {

        SDL_Event event;

        while (SDL_PollEvent(
            &event)) {

            if (event.type ==
                SDL_EVENT_QUIT) {

                running = false;
            }
        }

        const GamepadState input =
            readGamepad(pad);

        uint8_t packet[
            INPUT_BRIDGE_PACKET_SIZE
        ]{};

        packet[0] =
            INPUT_BRIDGE_MAGIC;

        packet[1] =
            INPUT_BRIDGE_VERSION;

        packet[2] =
            encodeAxis(
                input.moveX
            );

        packet[3] =
            encodeAxis(
                input.moveY
            );

        packet[4] =
            encodeAxis(
                input.lookX
            );

        packet[5] =
            encodeAxis(
                input.lookY
            );

        uint16_t buttons = 0;

        if (input.jump) {
            buttons |=
                INPUT_BRIDGE_BUTTON_JUMP;
        }

        if (input.descend) {
            buttons |=
                INPUT_BRIDGE_BUTTON_DESCEND;
        }

        if (input.inventory) {
            buttons |=
                INPUT_BRIDGE_BUTTON_INVENTORY;
        }

        if (input.toggleMode) {
            buttons |=
                INPUT_BRIDGE_BUTTON_TOGGLE_MODE;
        }

        if (input.placeBlock) {
            buttons |=
                INPUT_BRIDGE_BUTTON_PLACE;
        }

        if (input.breakBlock) {
            buttons |=
                INPUT_BRIDGE_BUTTON_BREAK;
        }

        if (input.renderDistanceDown) {
            buttons |=
                INPUT_BRIDGE_BUTTON_RD_DOWN;
        }

        if (input.renderDistanceUp) {
            buttons |=
                INPUT_BRIDGE_BUTTON_RD_UP;
        }

        if (input.toggleBenchmark) {
            buttons |=
                INPUT_BRIDGE_BUTTON_BENCHMARK;
        }

        packet[6] =
            static_cast<uint8_t>(
                buttons & 0xFFu
            );

        packet[7] =
            static_cast<uint8_t>(
                (buttons >> 8) & 0xFFu
            );

        packet[8] =
            inputBridgeChecksum(
                packet
            );

        if (!writeAll(
                serialFd,
                packet,
                sizeof(packet))) {

            std::perror(
                "serial write"
            );

            break;
        }

        // 約30Hz
        SDL_Delay(33);
    }

    SDL_CloseGamepad(pad);
    SDL_Quit();

    close(serialFd);

    return 0;
}