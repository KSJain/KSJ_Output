#pragma once

#include <Arduino.h>

#include "IOutputDevice.h"

namespace KSJ
{

class DigitalOutput final
    : public IOutputDevice
{
public:
    explicit DigitalOutput(
        uint8_t pin,
        bool activeHigh = true
    );

    void begin() override;

    void on() override;
    void off() override;
    void toggle() override;

    void set(bool enabled) override;

    bool isOn() const override;

    uint8_t pin() const;
    bool isActiveHigh() const;

private:
    void writeState();

    uint8_t _pin;
    bool _activeHigh;
    bool _isOn;
    bool _initialized;
};

}