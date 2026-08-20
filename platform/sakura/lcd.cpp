#include <Arduino.h>
#include <SPI.h>

#include "config.hpp"
#include "lcd.hpp"

#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8

static constexpr uint16_t
RSPI_SPB_MASK = 0x0F00u;

static constexpr uint16_t
RSPI_SPB_8BIT = 0x0700u;

static constexpr uint16_t
RSPI_SPB_32BIT = 0x0200u;


static void rspiSetDataLength(
    uint16_t spb)
{
    RSPI0.SPCR.BIT.SPE = 0;

    RSPI0.SPCMD0.WORD =
        static_cast<uint16_t>(
            (RSPI0.SPCMD0.WORD &
             ~RSPI_SPB_MASK) |
            spb
        );

    RSPI0.SPCR.BIT.SPE = 1;
}


static inline void rspiTransfer32(
    uint32_t data)
{
    st_rspi_spsr spsr;

    spsr.BYTE =
        RSPI0.SPSR.BYTE;

    if (spsr.BIT.OVRF == 1) {

        spsr.BIT.OVRF = 0;
        spsr.BIT.b7 = 1;
        spsr.BIT.b5 = 1;

        RSPI0.SPSR.BYTE =
            spsr.BYTE;
    }

    RSPI0.SPDR.LONG =
        data;

    while (
        ICU.IR[39].BIT.IR == 0
    ) {
    }

    ICU.IR[39].BIT.IR = 0;

    volatile uint32_t received =
        RSPI0.SPDR.LONG;

    (void)received;
}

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
    // 横向き 320x240
    tftCommand(0x36);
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

void lcdInit()
{
    pinMode(TFT_CS, OUTPUT);
    pinMode(TFT_DC, OUTPUT);
    pinMode(TFT_RST, OUTPUT);

    digitalWrite(TFT_CS, HIGH);
    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_RST, HIGH);

    SPI.begin();

    // // GR-SAKURA: 約6MHz
    // SPI.setClockDivider(SPI_CLOCK_DIV8);
    // // GR-SAKURA: 約12MHz
    // SPI.setClockDivider(SPI_CLOCK_DIV4);
    // GR-SAKURA: 約24MHz
    SPI.setClockDivider(SPI_CLOCK_DIV2);
    SPI.setBitOrder(MSBFIRST);
    SPI.setDataMode(SPI_MODE0);

    tftInit();
}

void lcdPresentFramebuffer2x(
    const Color8* framebuffer)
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

    // 1回のRSPI転送を
    // 8bit -> 32bitへ変更
    rspiSetDataLength(
        RSPI_SPB_32BIT
    );

    for (int y = 0;
        y < GAME_HEIGHT;
        ++y) {

        const Color8* row =
            &framebuffer[
                y * GAME_WIDTH
            ];

        // 縦2倍
        for (int repeatY = 0;
            repeatY < 2;
            ++repeatY) {

            for (int x = 0;
                x < GAME_WIDTH;
                ++x) {

                const uint16_t color =
                    color8ToRgb565(
                        row[x]
                    );

                // RGB565を横に2ピクセル並べる
                //
                // [HIGH LOW][HIGH LOW]
                //
                const uint32_t packed =
                    (
                        static_cast<uint32_t>(
                            color
                        ) << 16
                    ) |
                    static_cast<uint32_t>(
                        color
                    );

                rspiTransfer32(
                    packed
                );
            }
        }
    }

    digitalWrite(TFT_CS, HIGH);

    // command送信用に8bitへ戻す
    rspiSetDataLength(
        RSPI_SPB_8BIT
    );
}
