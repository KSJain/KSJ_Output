#include "KSJ_DigitalOutputBank.h"

namespace KSJ
{

DigitalOutputBank::DigitalOutputBank(
    DigitalOutput* outputs,
    size_t outputCount
)
    : _outputs(outputs),
      _outputCount(outputCount)
{
}

void DigitalOutputBank::begin()
{
    if (_outputs == nullptr)
    {
        return;
    }

    for (
        size_t index = 0;
        index < _outputCount;
        ++index
    )
    {
        _outputs[index].begin();
    }
}

void DigitalOutputBank::onAll()
{
    if (_outputs == nullptr)
    {
        return;
    }

    for (
        size_t index = 0;
        index < _outputCount;
        ++index
    )
    {
        _outputs[index].on();
    }
}

void DigitalOutputBank::offAll()
{
    if (_outputs == nullptr)
    {
        return;
    }

    for (
        size_t index = 0;
        index < _outputCount;
        ++index
    )
    {
        _outputs[index].off();
    }
}

void DigitalOutputBank::toggleAll()
{
    if (_outputs == nullptr)
    {
        return;
    }

    for (
        size_t index = 0;
        index < _outputCount;
        ++index
    )
    {
        _outputs[index].toggle();
    }
}

bool DigitalOutputBank::set(
    size_t index,
    bool enabled
)
{
    if (!indexValid(index))
    {
        return false;
    }

    _outputs[index].set(
        enabled
    );

    return true;
}

bool DigitalOutputBank::on(
    size_t index
)
{
    return set(
        index,
        true
    );
}

bool DigitalOutputBank::off(
    size_t index
)
{
    return set(
        index,
        false
    );
}

bool DigitalOutputBank::toggle(
    size_t index
)
{
    if (!indexValid(index))
    {
        return false;
    }

    _outputs[index].toggle();

    return true;
}

bool DigitalOutputBank::isOn(
    size_t index
) const
{
    if (!indexValid(index))
    {
        return false;
    }

    return _outputs[index].isOn();
}

DigitalOutput*
DigitalOutputBank::outputAt(
    size_t index
)
{
    if (!indexValid(index))
    {
        return nullptr;
    }

    return &_outputs[index];
}

const DigitalOutput*
DigitalOutputBank::outputAt(
    size_t index
) const
{
    if (!indexValid(index))
    {
        return nullptr;
    }

    return &_outputs[index];
}

size_t DigitalOutputBank::count() const
{
    return _outputCount;
}

bool DigitalOutputBank::indexValid(
    size_t index
) const
{
    return
        _outputs != nullptr &&
        index < _outputCount;
}

}