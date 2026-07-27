#pragma once

#include <Arduino.h>

namespace KSJ
{

struct LedColor
{
    constexpr LedColor(
        uint8_t redValue = 0,
        uint8_t greenValue = 0,
        uint8_t blueValue = 0,
        uint8_t whiteValue = 0
    )
        : red(redValue),
          green(greenValue),
          blue(blueValue),
          white(whiteValue)
    {
    }

    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t white;

    static constexpr LedColor off()
    {
        return LedColor(0, 0, 0, 0);
    }

    static constexpr LedColor redColor()
    {
        return LedColor(255, 0, 0);
    }

    static constexpr LedColor yellow()
    {
        return LedColor(255, 180, 0);
    }

    static constexpr LedColor greenColor()
    {
        return LedColor(0, 255, 0);
    }

    static constexpr LedColor blueColor()
    {
        return LedColor(0, 0, 255);
    }

    static constexpr LedColor whiteColor()
    {
        return LedColor(255, 255, 255);
    }
};

}