#include "KSJ_DigitalOutput.h"

namespace KSJ
{

DigitalOutput::DigitalOutput(
    uint8_t pin,
    bool activeHigh
)
    : _pin(pin),
      _activeHigh(activeHigh),
      _isOn(false),
      _initialized(false)
{
}

void DigitalOutput::begin()
{
    pinMode(
        _pin,
        OUTPUT
    );

    _initialized = true;

    off();
}

void DigitalOutput::on()
{
    set(true);
}

void DigitalOutput::off()
{
    set(false);
}

void DigitalOutput::toggle()
{
    set(!_isOn);
}

void DigitalOutput::set(
    bool enabled
)
{
    _isOn = enabled;

    if (!_initialized)
    {
        return;
    }

    writeState();
}

bool DigitalOutput::isOn() const
{
    return _isOn;
}

uint8_t DigitalOutput::pin() const
{
    return _pin;
}

bool DigitalOutput::isActiveHigh() const
{
    return _activeHigh;
}

void DigitalOutput::writeState()
{
    const bool electricalHigh =
        _activeHigh
            ? _isOn
            : !_isOn;

    digitalWrite(
        _pin,
        electricalHigh
            ? HIGH
            : LOW
    );
}

}