# KSJ_Output

Reusable physical-output abstractions for Arduino-compatible embedded systems.

KSJ_Output allows applications to express logical intent without repeatedly managing raw GPIO polarity.

```cpp
output.on();
output.off();

ledBank.on(2);
ledBank.offAll();
```

The same digital-output abstraction can later represent an LED, relay input, MOSFET gate, fan request, pump request, or another binary actuator.

---

# Current Release

**v0.2.0**

---

# Features

* Logical ON and OFF states
* Active-high output support
* Active-low output support
* Safe OFF state during initialization
* Output state inspection
* Individual output toggling
* Multiple-output bank
* Indexed bank access
* Whole-bank ON, OFF, and toggle operations
* Bounds checking for bank indexes
* No hidden dynamic allocation

---

# Supported Outputs

| Output                  | Status            |
| ----------------------- | ----------------- |
| Ordinary LED            | Supported         |
| Multiple ordinary LEDs  | Supported         |
| Active-high relay input | Supported         |
| Active-low relay input  | Supported         |
| MOSFET gate signal      | Supported         |
| Addressable RGB LEDs    | Next              |
| PWM brightness          | Planned           |
| Servo                   | Future KSJ_Motion |
| Stepper motor           | Future KSJ_Motion |

---

# Digital Output

```cpp
KSJ::DigitalOutput onboardLed(
    2,
    true
);

onboardLed.begin();

onboardLed.on();
onboardLed.off();
onboardLed.toggle();
```

The second constructor argument defines electrical polarity.

```cpp
KSJ::DigitalOutput activeLowRelay(
    14,
    false
);
```

The application still uses logical behavior:

```cpp
activeLowRelay.on();
activeLowRelay.off();
```

KSJ_Output translates that intent into the correct electrical level.

---

# Digital Output Bank

```cpp
KSJ::DigitalOutput leds[]
{
    KSJ::DigitalOutput(13, true),
    KSJ::DigitalOutput(14, true),
    KSJ::DigitalOutput(32, true),
    KSJ::DigitalOutput(33, true)
};

KSJ::DigitalOutputBank bank(
    leds,
    4
);

bank.begin();

bank.on(0);
bank.toggle(1);
bank.offAll();
```

The bank does not allocate or own the output array.

The application controls the storage lifetime, and the bank provides safe indexed access.

---

# Example Status Vocabulary

The `Basic_LED_Bank` example uses this sequence:

```text
GREEN
YELLOW
BLUE
RED
ALL ON
ALL OFF
```

These colors can later represent:

| Color  | Suggested Meaning               |
| ------ | ------------------------------- |
| Green  | Healthy or ready                |
| Yellow | Warning or maintenance          |
| Blue   | Activity, water, or information |
| Red    | Fault or alarm                  |

The library does not assign those meanings. Products decide what each output represents.

---

# Design Boundary

KSJ_Output applies physical state.

It does not decide what should happen.

```text
KSJ_Control
    │
    ▼
Logical decision
    │
    ▼
KSJ_Output
    │
    ▼
GPIO state
    │
    ▼
LED / relay / MOSFET
```

This separation keeps control policy independent from electrical hardware.

---

# Safety

* Every digital output begins in its logical OFF state.
* Confirm whether relay modules are active-high or active-low.
* Never power pumps, motors, solenoids, or large lighting loads directly from an ESP32 GPIO.
* Use an appropriate transistor, MOSFET, relay driver, flyback diode, and external supply.
* Share ground between the ESP32 and external driver circuits when required.
* Treat output activation as a request until real hardware feedback confirms the result.

---

# Examples

## Basic Digital Output

Demonstrates one reusable digital output using the ESP32 onboard LED.

## Basic LED Bank

Demonstrates four independently controlled LEDs followed by whole-bank activation and shutdown.

---

# Roadmap

## Current

* Digital output abstraction
* Active-high and active-low operation
* Multi-output digital bank
* Safe indexed access
* Physical four-LED example

## Next

* Addressable WS2812-compatible LEDs
* Relay hardware example
* PWM output
* Dimmable ordinary LEDs
* Output-state callbacks

## Future

* Current sensing
* Fault-aware outputs
* Runtime metrics
* Remote outputs through KSJ_Comms

---

# Philosophy

One logical API.

Many physical implementations.

Safe startup behavior.

Explicit electrical polarity.

Small reusable outputs that compose into larger systems.

---

# License

MIT
