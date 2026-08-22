#pragma once

#include "color8.hpp"


struct RuntimeUiPerformanceMetrics
{
    unsigned long renderUs = 0;
    unsigned long lcdUs = 0;
    unsigned long waitUs = 0;
    unsigned long frameUs = 0;
};


void runtimeUiRenderPerformanceHud(
    Color8* framebuffer,
    const RuntimeUiPerformanceMetrics& metrics
);
