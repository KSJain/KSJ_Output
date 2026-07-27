#pragma once

#include <Arduino.h>

#include "KSJ_DigitalOutput.h"

namespace KSJ
{

class DigitalOutputBank
{
public:
    DigitalOutputBank(
        DigitalOutput* outputs,
        size_t outputCount
    );

    void begin();

    void onAll();
    void offAll();
    void toggleAll();

    bool set(
        size_t index,
        bool enabled
    );

    bool on(
        size_t index
    );

    bool off(
        size_t index
    );

    bool toggle(
        size_t index
    );

    bool isOn(
        size_t index
    ) const;

    DigitalOutput* outputAt(
        size_t index
    );

    const DigitalOutput* outputAt(
        size_t index
    ) const;

    size_t count() const;

private:
    bool indexValid(
        size_t index
    ) const;

    DigitalOutput* _outputs;
    size_t _outputCount;
};

}