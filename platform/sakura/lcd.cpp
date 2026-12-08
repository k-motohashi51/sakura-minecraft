#include <Arduino.h>
#include <SPI.h>

#include "config.hpp"
#include "lcd.hpp"

#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8
#define TFT_BACKLIGHT 6

static volatile unsigned long
lcdPresentStartUs = 0;

static volatile unsigned long
lcdLastPresentUs = 0;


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

static constexpr unsigned long
LCD_DMA_WAIT_LIMIT = 10000000UL;

enum class LcdAsyncTransferState : uint8_t
{
    Idle,
    DmaTransfer,
    RspiIdleWait
};

enum class LcdAsyncTransferKind : uint8_t
{
    None,
    Full,
    Interlaced
};

static volatile bool
lcdDmaTransferDone = false;

static volatile bool
lcdRspiTransferDone = false;

static volatile LcdAsyncTransferState
lcdAsyncTransferState =
    LcdAsyncTransferState::Idle;

static volatile LcdAsyncTransferKind
lcdAsyncTransferKind =
    LcdAsyncTransferKind::None;

static const Color8* volatile
lcdAsyncFramebuffer = nullptr;

static volatile int
lcdAsyncCurrentY = 0;

static volatile int
lcdAsyncCurrentBuffer = 0;

static volatile int
lcdAsyncNextBuffer = 1;

static volatile unsigned long
lcdAsyncDmaInitialCount = 0;

static void lcdHandleDmac0TransferEnd();
static void lcdHandleRspi0TransferEnd();

extern "C"
void lcdDmac0TransferEndIsr()
{
    lcdHandleDmac0TransferEnd();
}

extern "C"
void lcdRspi0TransferEndIsr()
{
    lcdHandleRspi0TransferEnd();
}

// 160 words × 縦2行
// 320 × 4 bytes = 1280 bytes
static uint32_t
lcdDmaTxBuffer[2][LCD_DMA_WORD_COUNT];

static bool lcdDmaAvailable = true;

static LcdUpdateMode lcdUpdateMode =
    LcdUpdateMode::Full;

static volatile int lcdFieldParity = 0;

static bool
lcdInterlacedNeedsFullRefresh = true;

static void buildLcdDmaLogicalRow2x(
    uint32_t* dst,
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

        dst[x] =
            packed;

        dst[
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

    // DMAC0転送終了割り込み
    DMAC0.DMINT.BIT.DTIE = 1;

    IR(DMAC, DMAC0I) = 0;

    // 優先度は中程度で開始
    IPR(DMAC, DMAC0I) = 5;

    IEN(DMAC, DMAC0I) = 1;

    DMAC0.DMDAR =
        const_cast<unsigned long*>(
            &RSPI0.SPDR.LONG
        );

    DMAC.DMAST.BIT.DMST = 1;
}

static void rspiDmaStart32(
    uint32_t* data)
{
    DMAC0.DMCNT.BIT.DTE = 0;

    // DMACを転送可能にするまで
    // SPTI0を止める
    IEN(RSPI0, SPTI0) = 0;
    IR(RSPI0, SPTI0) = 0;

    // 先頭wordはCPUで送るので、
    // DMAは2word目から
    DMAC0.DMSAR =
        &data[1];

    DMAC0.DMCRA =
        static_cast<unsigned long>(
            LCD_DMA_WORD_COUNT - 1
        );

    lcdAsyncDmaInitialCount =
        static_cast<unsigned long>(
            LCD_DMA_WORD_COUNT - 1
        );

    lcdDmaTransferDone = false;
    IR(DMAC, DMAC0I) = 0;

    lcdAsyncTransferState =
        LcdAsyncTransferState::DmaTransfer;

    // DMAを先に転送可能状態にする
    DMAC0.DMCNT.BIT.DTE = 1;

    // 現在動作確認できている順番を維持
    IEN(RSPI0, SPTI0) = 1;

    RSPI0.SPCR.BIT.SPE = 1;
    RSPI0.SPCR.BIT.SPTIE = 1;

    // 最初のwordをCPUで投入
    // 以降はSPTI0を契機にDMACが送る
    RSPI0.SPDR.LONG =
        data[0];
}


static void rspiDisableDmaRequest32()
{
    RSPI0.SPCR.BIT.SPTIE = 0;

    IEN(RSPI0, SPTI0) = 0;
    IR(RSPI0, SPTI0) = 0;
}


static void rspiBeginWriteOnly32(
    bool startImmediately)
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

    // DMAC経路ではDMAC設定後に有効化する
    RSPI0.SPCR.BIT.SPTIE =
        startImmediately ? 1 : 0;

    RSPI0.SPCR2.BIT.SPIIE = 0;
    IEN(RSPI0, SPII0) = 0;
    IR(RSPI0, SPII0) = 0;

    ICU.IR[39].BIT.IR = 0; // SPRI0
    ICU.IR[40].BIT.IR = 0; // SPTI0
    ICU.IR[41].BIT.IR = 0; // SPII0

    if (startImmediately) {
        RSPI0.SPCR.BIT.SPE = 1;
    }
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


static void rspiArmIdleInterrupt32()
{
    // 最後のデータを投入し終わった後で
    // 初めてRSPI idle割り込みを有効化する
    lcdRspiTransferDone = false;

    RSPI0.SPCR2.BIT.SPIIE = 0;
    IEN(RSPI0, SPII0) = 0;
    IR(RSPI0, SPII0) = 0;

    IPR(RSPI0, SPII0) = 5;
    IEN(RSPI0, SPII0) = 1;
    RSPI0.SPCR2.BIT.SPIIE = 1;
}


static void rspiRestoreWriteOnly32()
{
    RSPI0.SPCR2.BIT.SPIIE = 0;
    IEN(RSPI0, SPII0) = 0;
    IR(RSPI0, SPII0) = 0;

    RSPI0.SPCR.BIT.SPE = 0;

    // 通常のSPI.transfer()用に戻す
    RSPI0.SPCR.BIT.TXMD = 0;
    RSPI0.SPCR.BIT.SPRIE = 1;
    RSPI0.SPCR.BIT.SPTIE = 0;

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


static bool rspiEndWriteOnly32()
{
    rspiArmIdleInterrupt32();

    unsigned long waitCount =
        LCD_DMA_WAIT_LIMIT;

    while (
        !lcdRspiTransferDone &&
        waitCount > 0
    ) {
        --waitCount;
    }

    const bool idleReached =
        lcdRspiTransferDone;

    if (!idleReached) {
        digitalWrite(
            PIN_LED3,
            HIGH
        );
    }

    rspiRestoreWriteOnly32();

    return idleReached;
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
    pinMode(PIN_LED0, OUTPUT);
    pinMode(PIN_LED1, OUTPUT);
    pinMode(PIN_LED2, OUTPUT);
    pinMode(PIN_LED3, OUTPUT);

    digitalWrite(PIN_LED0, LOW);
    digitalWrite(PIN_LED1, LOW);
    digitalWrite(PIN_LED2, LOW);
    digitalWrite(PIN_LED3, LOW);

    pinMode(TFT_CS, OUTPUT);
    pinMode(TFT_DC, OUTPUT);
    pinMode(TFT_RST, OUTPUT);
    pinMode(TFT_BACKLIGHT, OUTPUT);

    digitalWrite(TFT_CS, HIGH);
    digitalWrite(TFT_DC, HIGH);
    digitalWrite(TFT_RST, HIGH);

    digitalWrite(TFT_BACKLIGHT, HIGH);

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

static void lcdPresentFramebufferFull2xSync(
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

    rspiBeginWriteOnly32(true);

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


static void lcdPresentFramebufferFull2xSyncMeasured(
    const Color8* framebuffer)
{
    lcdPresentStartUs =
        micros();

    lcdPresentFramebufferFull2xSync(
        framebuffer
    );

    lcdLastPresentUs =
        micros() -
        lcdPresentStartUs;
}

static void lcdStartLogicalRow2x(
    uint32_t* txBuffer,
    int y)
{
    const int lcdY =
        y * 2;

    tftSetAddressWindow(
        0,
        static_cast<uint16_t>(
            lcdY
        ),
        319,
        static_cast<uint16_t>(
            lcdY + 1
        )
    );

    digitalWrite(
        TFT_DC,
        HIGH
    );

    digitalWrite(
        TFT_CS,
        LOW
    );

    // RSPIを32bit DMAC用に設定。
    // まだSPEは開始しない。
    rspiBeginWriteOnly32(
        false
    );

    // ここからDMAが走り始める。
    // この関数は完了を待たず戻る。
    rspiDmaStart32(
        txBuffer
    );
}

static void lcdFinishDmaTransfer32()
{
    rspiRestoreWriteOnly32();

    digitalWrite(
        TFT_CS,
        HIGH
    );
}


static void lcdStartFullTransfer2x(
    const Color8* framebuffer)
{
    lcdPresentStartUs =
        micros();

    lcdAsyncTransferKind =
        LcdAsyncTransferKind::Full;

    lcdAsyncFramebuffer =
        framebuffer;

    lcdAsyncCurrentY = 0;
    lcdAsyncCurrentBuffer = 0;
    lcdAsyncNextBuffer = 1;

    buildLcdDmaLogicalRow2x(
        lcdDmaTxBuffer[0],
        framebuffer
    );

    if (GAME_HEIGHT > 1) {
        buildLcdDmaLogicalRow2x(
            lcdDmaTxBuffer[1],
            &framebuffer[
                GAME_WIDTH
            ]
        );
    }

    // Fullは全画面を1つのMemory Writeとして送る。
    // 行境界でもaddress windowとCSは維持し、
    // SPII0でidleを確認してから次行を開始する。
    tftSetAddressWindow(
        0,
        0,
        319,
        239
    );

    digitalWrite(
        TFT_DC,
        HIGH
    );

    digitalWrite(
        TFT_CS,
        LOW
    );

    rspiBeginWriteOnly32(
        false
    );

    rspiDmaStart32(
        lcdDmaTxBuffer[0]
    );
}


static void lcdHandleDmac0TransferEnd()
{
    lcdDmaTransferDone = true;

    if (lcdAsyncTransferState !=
        LcdAsyncTransferState::DmaTransfer) {
        return;
    }

    // Normal transfer完了後にDTEだけを再有効化しても、
    // RX63Nでは次のSPTI0要求が発生せず、D1/D2が示す
    // "DMAC timeout / 0word transfer"になった。
    // そのためFull / InterlacedともSPII0で実際のidleを
    // 確認し、次区間の先頭wordをCPUで再投入する。
    rspiDisableDmaRequest32();

    lcdAsyncTransferState =
        LcdAsyncTransferState::RspiIdleWait;

    rspiArmIdleInterrupt32();
}


static void lcdHandleRspi0TransferEnd()
{
    lcdRspiTransferDone = true;

    // idle状態のまま再度割り込み続けるのを防ぐ
    RSPI0.SPCR2.BIT.SPIIE = 0;
    IEN(RSPI0, SPII0) = 0;

    if (lcdAsyncTransferState !=
        LcdAsyncTransferState::RspiIdleWait) {
        return;
    }

    if (lcdAsyncTransferKind ==
        LcdAsyncTransferKind::Full) {

        const int nextY =
            lcdAsyncCurrentY + 1;

        if (nextY < GAME_HEIGHT) {
            const int completedBuffer =
                lcdAsyncCurrentBuffer;

            lcdAsyncCurrentBuffer =
                lcdAsyncNextBuffer;

            lcdAsyncNextBuffer =
                completedBuffer;

            lcdAsyncCurrentY =
                nextY;

            // SPII0によりSPDRとシフトレジスタの
            // 両方が空と確定している。address windowと
            // CSはそのままで、初回と同じCPU先頭word +
            // DMAC 319wordの手順で次行を起動する。
            IR(RSPI0, SPII0) = 0;

            rspiDmaStart32(
                lcdDmaTxBuffer[
                    lcdAsyncCurrentBuffer
                ]
            );

            const int followingY =
                nextY + 1;

            if (followingY < GAME_HEIGHT) {
                const Color8* framebuffer =
                    lcdAsyncFramebuffer;

                buildLcdDmaLogicalRow2x(
                    lcdDmaTxBuffer[
                        lcdAsyncNextBuffer
                    ],
                    &framebuffer[
                        followingY *
                        GAME_WIDTH
                    ]
                );
            }

            return;
        }

        lcdFinishDmaTransfer32();

        lcdLastPresentUs =
            micros() -
            lcdPresentStartUs;

        lcdAsyncFramebuffer =
            nullptr;

        lcdAsyncTransferKind =
            LcdAsyncTransferKind::None;

        lcdAsyncTransferState =
            LcdAsyncTransferState::Idle;

        return;
    }

    lcdFinishDmaTransfer32();

    const int nextY =
        lcdAsyncCurrentY + 2;

    if (nextY >= GAME_HEIGHT) {
        lcdLastPresentUs =
            micros() -
            lcdPresentStartUs;

        lcdFieldParity ^= 1;

        lcdAsyncFramebuffer =
            nullptr;

        lcdAsyncTransferKind =
            LcdAsyncTransferKind::None;

        lcdAsyncTransferState =
            LcdAsyncTransferState::Idle;

        return;
    }

    const int completedBuffer =
        lcdAsyncCurrentBuffer;

    lcdAsyncCurrentBuffer =
        lcdAsyncNextBuffer;

    lcdAsyncNextBuffer =
        completedBuffer;

    lcdAsyncCurrentY =
        nextY;

    // 次行は前の行のDMA中に準備済み。
    // 先にDMAを起動し、その間にさらに
    // 次の行をping-pong bufferへ構築する。
    lcdStartLogicalRow2x(
        lcdDmaTxBuffer[
            lcdAsyncCurrentBuffer
        ],
        nextY
    );

    const int followingY =
        nextY + 2;

    if (followingY < GAME_HEIGHT) {
        const Color8* framebuffer =
            lcdAsyncFramebuffer;

        buildLcdDmaLogicalRow2x(
            lcdDmaTxBuffer[
                lcdAsyncNextBuffer
            ],
            &framebuffer[
                followingY *
                GAME_WIDTH
            ]
        );
    }
}


static void lcdStartInterlacedTransfer2x(
    const Color8* framebuffer)
{
    lcdPresentStartUs =
        micros();

    lcdAsyncTransferKind =
        LcdAsyncTransferKind::Interlaced;

    lcdAsyncFramebuffer =
        framebuffer;

    lcdAsyncCurrentY =
        lcdFieldParity;

    lcdAsyncCurrentBuffer = 0;
    lcdAsyncNextBuffer = 1;

    buildLcdDmaLogicalRow2x(
        lcdDmaTxBuffer[0],
        &framebuffer[
            lcdAsyncCurrentY *
            GAME_WIDTH
        ]
    );

    const int nextY =
        lcdAsyncCurrentY + 2;

    if (nextY < GAME_HEIGHT) {
        buildLcdDmaLogicalRow2x(
            lcdDmaTxBuffer[1],
            &framebuffer[
                nextY *
                GAME_WIDTH
            ]
        );
    }

    lcdStartLogicalRow2x(
        lcdDmaTxBuffer[0],
        lcdAsyncCurrentY
    );
}


static void lcdPresentFramebufferInterlaced2x(
    const Color8* framebuffer)
{
    if (lcdInterlacedNeedsFullRefresh) {
        lcdPresentFramebufferFull2xSyncMeasured(
            framebuffer
        );

        lcdInterlacedNeedsFullRefresh =
            false;

        lcdFieldParity = 0;

        return;
    }

    // DMACで問題が起きた場合は
    // 従来の全画面転送へfallback
    if (!lcdDmaAvailable) {
        lcdPresentFramebufferFull2xSyncMeasured(
            framebuffer
        );
        return;
    }

    lcdStartInterlacedTransfer2x(
        framebuffer
    );
}


static bool lcdAbortAsyncTransfer()
{
    const LcdAsyncTransferState state =
        lcdAsyncTransferState;

    if (state ==
        LcdAsyncTransferState::Idle) {
        return true;
    }

    const unsigned long remaining =
        DMAC0.DMCRA & 0xFFFFUL;

    const bool sptiPending =
        IR(RSPI0, SPTI0) != 0;

    noInterrupts();

    DMAC0.DMCNT.BIT.DTE = 0;
    rspiDisableDmaRequest32();

    RSPI0.SPCR2.BIT.SPIIE = 0;
    IEN(RSPI0, SPII0) = 0;
    IR(RSPI0, SPII0) = 0;

    rspiRestoreWriteOnly32();

    digitalWrite(
        TFT_CS,
        HIGH
    );

    lcdAsyncFramebuffer = nullptr;
    lcdAsyncTransferKind =
        LcdAsyncTransferKind::None;
    lcdAsyncTransferState =
        LcdAsyncTransferState::Idle;

    interrupts();

    lcdDmaAvailable = false;

    if (state ==
        LcdAsyncTransferState::DmaTransfer) {

        // LED0: DMAC完了待ちtimeout
        digitalWrite(
            PIN_LED0,
            HIGH
        );

        // LED1: 1wordもDMAされていない
        if (remaining ==
            lcdAsyncDmaInitialCount) {

            digitalWrite(
                PIN_LED1,
                HIGH
            );
        }

        // LED2: SPTI0要求あり
        if (sptiPending) {
            digitalWrite(
                PIN_LED2,
                HIGH
            );
        }
    } else {
        // LED3: RSPI idle待ちtimeout
        digitalWrite(
            PIN_LED3,
            HIGH
        );
    }

    return false;
}


bool lcdWaitForPresentComplete()
{
    unsigned long waitCount =
        LCD_DMA_WAIT_LIMIT;

    while (
        lcdAsyncTransferState !=
            LcdAsyncTransferState::Idle &&
        waitCount > 0
    ) {
        --waitCount;
    }

    if (lcdAsyncTransferState ==
        LcdAsyncTransferState::Idle) {
        return true;
    }

    return lcdAbortAsyncTransfer();
}


void lcdPresentFramebuffer2x(
    const Color8* framebuffer)
{
    // Full / Interlacedとも通常は非同期。
    // 多重起動はせず、呼び出し側がbufferを
    // 再利用する前に完了を待つ。
    if (lcdAsyncTransferState !=
        LcdAsyncTransferState::Idle) {
        return;
    }

    if (lcdUpdateMode ==
        LcdUpdateMode::Full) {

        if (lcdDmaAvailable) {
            lcdStartFullTransfer2x(
                framebuffer
            );
        } else {
            lcdPresentFramebufferFull2xSyncMeasured(
                framebuffer
            );
        }

        return;
    }

    lcdPresentFramebufferInterlaced2x(
        framebuffer
    );
}

void lcdSetUpdateMode(
    LcdUpdateMode mode)
{
    if (lcdUpdateMode == mode) {
        return;
    }

    lcdWaitForPresentComplete();

    lcdUpdateMode = mode;

    switch (mode) {

    case LcdUpdateMode::Full:
        // Fullではparityは使用しない。
        break;

    case LcdUpdateMode::Interlaced:
        // Fullから戻った直後は
        // LCD全体を現在のframebufferで同期してから
        // 偶奇更新を開始する。
        lcdFieldParity = 0;
        lcdInterlacedNeedsFullRefresh =
            true;
        break;
    }
}

LcdUpdateMode lcdGetUpdateMode()
{
    return lcdUpdateMode;
}


unsigned long lcdGetLastPresentUs()
{
    return lcdLastPresentUs;
}


unsigned long lcdGetDmaBufferBytes()
{
    return static_cast<unsigned long>(
        sizeof(lcdDmaTxBuffer)
    );
}
