#pragma once

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#include "LedColor.h"

namespace KSJ
{

class AddressableStrip
{
public:
    AddressableStrip(
        uint16_t pixelCount,
        uint8_t dataPin,
        neoPixelType pixelType =
            NEO_GRB + NEO_KHZ800
    );

    bool begin();

    void clear();

    bool setPixel(
        uint16_t index,
        const LedColor& color
    );

    bool setPixel(
        uint16_t index,
        uint8_t red,
        uint8_t green,
        uint8_t blue
    );

    void fill(
        const LedColor& color
    );

    void fill(
        const LedColor& color,
        uint16_t firstPixel,
        uint16_t pixelCount
    );

    void show();

    void setBrightness(
        uint8_t brightness
    );

    uint8_t brightness() const;

    uint16_t pixelCount() const;

    uint8_t dataPin() const;

    bool isInitialized() const;

    Adafruit_NeoPixel& native();

    const Adafruit_NeoPixel& native() const;

private:
    bool indexValid(
        uint16_t index
    ) const;

    uint32_t nativeColor(
        const LedColor& color
    ) const;

    Adafruit_NeoPixel _strip;

    uint16_t _pixelCount;
    uint8_t _dataPin;
    uint8_t _brightness;

    bool _initialized;
};

}