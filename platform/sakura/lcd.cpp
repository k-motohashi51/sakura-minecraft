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

static constexpr uint8_t
RSPI0_SPTI_VECTOR = 40;

static constexpr int
LCD_DMA_WORD_COUNT =
    GAME_WIDTH * 2;

// 160 words × 縦2行
// 320 × 4 bytes = 1280 bytes
static uint32_t
lcdDmaTxBuffer[LCD_DMA_WORD_COUNT];


static void buildLcdDmaLogicalRow2x(
    const Color8* row)
{
    for (int x = 0;
        x < GAME_WIDTH;
        ++x) {

        const uint16_t color =
            color8ToRgb565(row[x]);

        const uint32_t packed =
            (
                static_cast<uint32_t>(color)
                << 16
            ) |
            static_cast<uint32_t>(color);

        lcdDmaTxBuffer[x] =
            packed;

        lcdDmaTxBuffer[
            GAME_WIDTH + x
        ] = packed;
    }
}

static void dmacInitForRspi0Tx()
{
    SYSTEM.PRCR.WORD = 0xA502;
    SYSTEM.MSTPCRA.BIT.MSTPA28 = 0;
    SYSTEM.PRCR.WORD = 0xA500;

    DMAC0.DMCNT.BIT.DTE = 0;

    // SPTI0 = vector 40
    ICU.DMRSR0 =
        RSPI0_SPTI_VECTOR;

    // Source increment / Destination fixed
    DMAC0.DMAMD.WORD = 0;
    DMAC0.DMAMD.BIT.SM = 2;
    DMAC0.DMAMD.BIT.DM = 0;

    // Normal transfer / 32bit / peripheral request
    DMAC0.DMTMD.WORD = 0;
    DMAC0.DMTMD.BIT.MD = 0;
    DMAC0.DMTMD.BIT.SZ = 2;
    DMAC0.DMTMD.BIT.DCTG = 1;

    DMAC0.DMCSL.BYTE = 0;
    DMAC0.DMINT.BYTE = 0;

    DMAC0.DMDAR =
        const_cast<unsigned long*>(
            &RSPI0.SPDR.LONG
        );

    DMAC.DMAST.BIT.DMST = 1;
}

static void rspiDmaWrite32(
    uint32_t* data,
    int count)
{
    if (count <= 0) {
        return;
    }

    DMAC0.DMCNT.BIT.DTE = 0;

    // CPUへのSPTI割り込みは不要
    IEN(RSPI0, SPTI0) = 0;
    IR(RSPI0, SPTI0) = 0;

    if (count == 1) {
        RSPI0.SPDR.LONG =
            data[0];
        return;
    }

    DMAC0.DMSAR =
        &data[1];

    DMAC0.DMCRA =
        static_cast<unsigned long>(
            count - 1
        );

    // 先頭wordだけCPUで投入
    RSPI0.SPDR.LONG =
        data[0];

    // 残りをSPTI0起動のDMACへ
    DMAC0.DMCNT.BIT.DTE = 1;

    while (
        DMAC0.DMCNT.BIT.DTE != 0
    ) {
    }

    IR(RSPI0, SPTI0) = 0;
}


static void rspiBeginWriteOnly32()
{
    RSPI0.SPCR.BIT.SPE = 0;

    // 32bit
    RSPI0.SPCMD0.WORD =
        static_cast<uint16_t>(
            (RSPI0.SPCMD0.WORD &
             ~RSPI_SPB_MASK) |
            RSPI_SPB_32BIT
        );

    // LCDはMISOを使用しないので送信専用
    RSPI0.SPCR.BIT.TXMD = 1;

    // 受信完了は不要
    RSPI0.SPCR.BIT.SPRIE = 0;

    // 送信バッファ空きを使用
    RSPI0.SPCR.BIT.SPTIE = 1;

    // 最後の転送完了確認用
    RSPI0.SPCR2.BIT.SPIIE = 1;

    ICU.IR[39].BIT.IR = 0; // SPRI0
    ICU.IR[40].BIT.IR = 0; // SPTI0
    ICU.IR[41].BIT.IR = 0; // SPII0

    RSPI0.SPCR.BIT.SPE = 1;
}


static inline void rspiWriteNext32(
    uint32_t data,
    bool first)
{
    if (!first) {

        // 前のデータがシフトレジスタへ移り、
        // 次の32bitを書けるまで待つ
        while (
            ICU.IR[40].BIT.IR == 0
        ) {
        }

        ICU.IR[40].BIT.IR = 0;
    }

    RSPI0.SPDR.LONG =
        data;
}


static void rspiEndWriteOnly32()
{
    // 最後の32bitが完全に出力されるまで待つ
    while (
        ICU.IR[41].BIT.IR == 0
    ) {
    }

    ICU.IR[41].BIT.IR = 0;

    RSPI0.SPCR.BIT.SPE = 0;

    // 通常のSPI.transfer()用に元へ戻す
    RSPI0.SPCR.BIT.TXMD = 0;
    RSPI0.SPCR.BIT.SPRIE = 1;
    RSPI0.SPCR.BIT.SPTIE = 0;
    RSPI0.SPCR2.BIT.SPIIE = 0;

    RSPI0.SPCMD0.WORD =
        static_cast<uint16_t>(
            (RSPI0.SPCMD0.WORD &
             ~RSPI_SPB_MASK) |
            RSPI_SPB_8BIT
        );

    ICU.IR[39].BIT.IR = 0;
    ICU.IR[40].BIT.IR = 0;
    ICU.IR[41].BIT.IR = 0;

    RSPI0.SPCR.BIT.SPE = 1;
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

    dmacInitForRspi0Tx();

    tftInit();
}

static void lcdPresentFramebufferFull2x(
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

    rspiBeginWriteOnly32();

    bool firstTransfer = true;

    for (int y = 0;
        y < GAME_HEIGHT;
        ++y) {

        const Color8* row =
            &framebuffer[
                y * GAME_WIDTH
            ];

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

                const uint32_t packed =
                    (
                        static_cast<uint32_t>(
                            color
                        ) << 16
                    ) |
                    static_cast<uint32_t>(
                        color
                    );

                rspiWriteNext32(
                    packed,
                    firstTransfer
                );

                firstTransfer = false;
            }
        }
    }

    rspiEndWriteOnly32();

    digitalWrite(TFT_CS, HIGH);
}

static void lcdPresentLogicalRow2x(
    const Color8* framebuffer,
    int y)
{
    const int lcdY = y * 2;

    tftSetAddressWindow(
        0,
        static_cast<uint16_t>(lcdY),
        319,
        static_cast<uint16_t>(lcdY + 1)
    );

    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_CS, LOW);

    rspiBeginWriteOnly32();

    bool firstTransfer = true;

    const Color8* row =
        &framebuffer[y * GAME_WIDTH];

    for (int repeatY = 0;
        repeatY < 2;
        ++repeatY) {

        for (int x = 0;
            x < GAME_WIDTH;
            ++x) {

            const uint16_t color =
                color8ToRgb565(row[x]);

            const uint32_t packed =
                (
                    static_cast<uint32_t>(color)
                    << 16
                ) |
                static_cast<uint32_t>(color);

            rspiWriteNext32(
                packed,
                firstTransfer
            );

            firstTransfer = false;
        }
    }

    rspiEndWriteOnly32();

    digitalWrite(TFT_CS, HIGH);
}

void lcdPresentFramebuffer2x(
    const Color8* framebuffer)
{
    static bool firstFrame = true;
    static int fieldParity = 0;

    if (firstFrame) {
        lcdPresentFramebufferFull2x(
            framebuffer
        );

        firstFrame = false;
        return;
    }

    for (int y = fieldParity;
        y < GAME_HEIGHT;
        y += 2) {

        lcdPresentLogicalRow2x(
            framebuffer,
            y
        );
    }

    fieldParity ^= 1;
}