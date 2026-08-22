#include <cstdio>

#include "runtime_ui.hpp"
#include "graphics.hpp"


void runtimeUiRenderPerformanceHud(
    Color8* framebuffer,
    const RuntimeUiPerformanceMetrics& metrics)
{
    char timingText[32];

    std::snprintf(
        timingText,
        sizeof(timingText),
        "R:%lu LCD:%lu",
        metrics.renderUs / 1000,
        metrics.lcdUs / 1000
    );

    drawText(
        framebuffer,
        2,
        42,
        timingText,
        COLOR8_WHITE
    );

    std::snprintf(
        timingText,
        sizeof(timingText),
        "W:%lu F:%lu",
        metrics.waitUs / 1000,
        metrics.frameUs / 1000
    );

    drawText(
        framebuffer,
        2,
        50,
        timingText,
        COLOR8_WHITE
    );
}
