#include <Arduino.h>

#include "framebuffer.hpp"
#include "lcd.hpp"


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
