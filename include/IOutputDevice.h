#pragma once

namespace KSJ
{

class IOutputDevice
{
public:
    virtual ~IOutputDevice() = default;

    virtual void begin() = 0;

    virtual void on() = 0;
    virtual void off() = 0;
    virtual void toggle() = 0;

    virtual void set(bool enabled) = 0;

    virtual bool isOn() const = 0;
};

}