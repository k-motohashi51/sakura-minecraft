#include <Arduino.h>

#include "framebuffer.hpp"
#include "lcd.hpp"


#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8

void setup()
{
    lcdInit();

    drawFramebufferTestPattern();

    lcdPresentFramebuffer2x(
        framebuffer,
        FRAMEBUFFER_PALETTE
    );
}

void loop()
{

}
