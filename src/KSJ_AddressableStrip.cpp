#include "KSJ_AddressableStrip.h"

namespace KSJ
{

AddressableStrip::AddressableStrip(
    uint16_t pixelCount,
    uint8_t dataPin,
    neoPixelType pixelType
)
    : _strip(
          pixelCount,
          dataPin,
          pixelType
      ),
      _pixelCount(pixelCount),
      _dataPin(dataPin),
      _brightness(255),
      _initialized(false)
{
}

bool AddressableStrip::begin()
{
    if (_pixelCount == 0)
    {
        _initialized = false;
        return false;
    }

    _strip.begin();

    _strip.setBrightness(
        _brightness
    );

    _strip.clear();
    _strip.show();

    _initialized = true;

    return true;
}

void AddressableStrip::clear()
{
    _strip.clear();
}

bool AddressableStrip::setPixel(
    uint16_t index,
    const LedColor& color
)
{
    if (!indexValid(index))
    {
        return false;
    }

    _strip.setPixelColor(
        index,
        nativeColor(color)
    );

    return true;
}

bool AddressableStrip::setPixel(
    uint16_t index,
    uint8_t red,
    uint8_t green,
    uint8_t blue
)
{
    return setPixel(
        index,
        LedColor(
            red,
            green,
            blue
        )
    );
}

void AddressableStrip::fill(
    const LedColor& color
)
{
    _strip.fill(
        nativeColor(color),
        0,
        _pixelCount
    );
}

void AddressableStrip::fill(
    const LedColor& color,
    uint16_t firstPixel,
    uint16_t pixelCount
)
{
    if (
        firstPixel >= _pixelCount ||
        pixelCount == 0
    )
    {
        return;
    }

    const uint16_t availablePixels =
        _pixelCount - firstPixel;

    const uint16_t safePixelCount =
        pixelCount < availablePixels
            ? pixelCount
            : availablePixels;

    _strip.fill(
        nativeColor(color),
        firstPixel,
        safePixelCount
    );
}

void AddressableStrip::show()
{
    if (!_initialized)
    {
        return;
    }

    _strip.show();
}

void AddressableStrip::setBrightness(
    uint8_t brightness
)
{
    _brightness = brightness;

    _strip.setBrightness(
        _brightness
    );
}

uint8_t AddressableStrip::brightness() const
{
    return _brightness;
}

uint16_t AddressableStrip::pixelCount() const
{
    return _pixelCount;
}

uint8_t AddressableStrip::dataPin() const
{
    return _dataPin;
}

bool AddressableStrip::isInitialized() const
{
    return _initialized;
}

Adafruit_NeoPixel&
AddressableStrip::native()
{
    return _strip;
}

const Adafruit_NeoPixel&
AddressableStrip::native() const
{
    return _strip;
}

bool AddressableStrip::indexValid(
    uint16_t index
) const
{
    return
        _initialized &&
        index < _pixelCount;
}

uint32_t AddressableStrip::nativeColor(
    const LedColor& color
) const
{
    return _strip.Color(
        color.red,
        color.green,
        color.blue,
        color.white
    );
}

}