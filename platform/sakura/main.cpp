#include <Arduino.h>
#include <SPI.h>

#include "config.hpp"
#include "framebuffer.hpp"

#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8

static void tftCommand(uint8_t command)
{
    digitalWrite(TFT_DC, LOW);
    digitalWrite(TFT_CS, LOW);

    SPI.transfer(command);

    digitalWrite(TFT_CS, HIGH);
}

static void tftData(uint8_t data)
{
    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_CS, LOW);

    SPI.transfer(data);

    digitalWrite(TFT_CS, HIGH);
}

static void tftData16(uint16_t data)
{
    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_CS, LOW);

    SPI.transfer(data >> 8);
    SPI.transfer(data & 0xFF);

    digitalWrite(TFT_CS, HIGH);
}

static void tftReset()
{
    digitalWrite(TFT_RST, HIGH);
    delay(10);

    digitalWrite(TFT_RST, LOW);
    delay(20);

    digitalWrite(TFT_RST, HIGH);
    delay(150);
}

static void tftInit()
{
    tftReset();

    // Software reset
    tftCommand(0x01);
    delay(150);

    // Power control 1
    tftCommand(0xC0);
    tftData(0x23);

    // Power control 2
    tftCommand(0xC1);
    tftData(0x10);

    // VCOM control 1
    tftCommand(0xC5);
    tftData(0x3E);
    tftData(0x28);

    // VCOM control 2
    tftCommand(0xC7);
    tftData(0x86);

    // Memory Access Control
    tftCommand(0x36);
//    tftData(0x48);
    tftData(0x28);

    // 16-bit RGB565
    tftCommand(0x3A);
    tftData(0x55);

    // Frame rate
    tftCommand(0xB1);
    tftData(0x00);
    tftData(0x18);

    // Display function control
    tftCommand(0xB6);
    tftData(0x08);
    tftData(0x82);
    tftData(0x27);

    // Gamma function disable
    tftCommand(0xF2);
    tftData(0x00);

    // Gamma curve
    tftCommand(0x26);
    tftData(0x01);

    // Sleep out
    tftCommand(0x11);
    delay(150);

    // Display on
    tftCommand(0x29);
    delay(50);
}

static void tftSetAddressWindow(
    uint16_t x0,
    uint16_t y0,
    uint16_t x1,
    uint16_t y1)
{
    // Column address
    tftCommand(0x2A);

    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_CS, LOW);

    SPI.transfer(x0 >> 8);
    SPI.transfer(x0 & 0xFF);
    SPI.transfer(x1 >> 8);
    SPI.transfer(x1 & 0xFF);

    digitalWrite(TFT_CS, HIGH);

    // Page address
    tftCommand(0x2B);

    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_CS, LOW);

    SPI.transfer(y0 >> 8);
    SPI.transfer(y0 & 0xFF);
    SPI.transfer(y1 >> 8);
    SPI.transfer(y1 & 0xFF);

    digitalWrite(TFT_CS, HIGH);

    // Memory write
    tftCommand(0x2C);
}

static void tftFillScreen(uint16_t color)
{
    tftSetAddressWindow(
        0,
        0,
        319,
        239
    );

    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_CS, LOW);

    uint8_t highByte = color >> 8;
    uint8_t lowByte  = color & 0xFF;

    for (uint32_t i = 0; i < 320UL * 240UL; ++i) {
        SPI.transfer(highByte);
        SPI.transfer(lowByte);
    }

    digitalWrite(TFT_CS, HIGH);
}

static void tftPresentFramebuffer2x()
{
    // 160x120
    //   ↓ 2倍
    // 320x240
    tftSetAddressWindow(
        0,
        0,
        319,
        239
    );

    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_CS, LOW);

    for (int y = 0; y < GAME_HEIGHT; ++y) {

        const uint8_t* row =
            &framebuffer[
                y * GAME_WIDTH
            ];

        // 1行をLCDへ2回送る
        for (int repeatY = 0;
             repeatY < 2;
             ++repeatY) {

            for (int x = 0;
                 x < GAME_WIDTH;
                 ++x) {

                uint8_t paletteIndex =
                    row[x] & 0x0F;

                uint16_t color =
                    FRAMEBUFFER_PALETTE[
                        paletteIndex
                    ];

                uint8_t highByte =
                    static_cast<uint8_t>(
                        color >> 8
                    );

                uint8_t lowByte =
                    static_cast<uint8_t>(
                        color & 0xFF
                    );

                // 横方向も2倍
                SPI.transfer(highByte);
                SPI.transfer(lowByte);

                SPI.transfer(highByte);
                SPI.transfer(lowByte);
            }
        }
    }

    digitalWrite(TFT_CS, HIGH);
}

void setup()
{
    pinMode(TFT_CS, OUTPUT);
    pinMode(TFT_DC, OUTPUT);
    pinMode(TFT_RST, OUTPUT);

    digitalWrite(TFT_CS, HIGH);
    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_RST, HIGH);

    SPI.begin();

    // 96MHz CPUに対してGR-SAKURAのSPIでは
    // DIV8 = 約6MHz
    SPI.setClockDivider(SPI_CLOCK_DIV8);
    SPI.setBitOrder(MSBFIRST);
    SPI.setDataMode(SPI_MODE0);

    tftInit();

    drawFramebufferTestPattern();
    tftPresentFramebuffer2x();
}

void loop()
{

}
