#include <Arduino.h>

#include "framebuffer.hpp"
#include "lcd.hpp"
#include "cube_test.hpp"


void setup()
{
    lcdInit();

    drawFramebufferTestPattern();

    drawCube3dTest(
        framebuffer
    );

    lcdPresentFramebuffer2x(
        framebuffer
    );
}

void loop()
{

}
