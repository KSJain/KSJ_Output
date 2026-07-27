# KSJ_Output

Reusable physical-output abstractions for Arduino-compatible embedded systems.

KSJ_Output lets applications express logical output intent without repeatedly managing raw GPIO polarity or addressable LED driver details.

```cpp
output.on();
output.off();

ledBank.on(2);

strip.setPixel(
    0,
    KSJ::LedColor::blueColor()
);

strip.show();
```

The same library can support ordinary LEDs, status banks, relay inputs, MOSFET signals, and WS2812-compatible addressable lighting.

---

# Current Release

**v0.3.0**

---

# Features

## Digital Outputs

* Logical ON and OFF states
* Active-high output support
* Active-low output support
* Safe OFF state during initialization
* Output state inspection
* Toggle support

## Digital Output Banks

* Multiple independent GPIO outputs
* Indexed ON, OFF, SET, and TOGGLE
* Whole-bank ON, OFF, and TOGGLE
* Safe bounds checking
* No hidden dynamic allocation

## Addressable LEDs

* WS2812 and NeoPixel-compatible strips
* RGB and RGBW color representation
* Per-pixel color control
* Whole-strip color fill
* Partial-strip color fill
* Global brightness control
* Buffered updates through `show()`
* Access to the underlying Adafruit NeoPixel object when needed

---

# Supported Outputs

| Output                  | Status            |
| ----------------------- | ----------------- |
| Ordinary digital LED    | Supported         |
| Multiple digital LEDs   | Supported         |
| Active-high relay input | Supported         |
| Active-low relay input  | Supported         |
| MOSFET gate signal      | Supported         |
| WS2812 / NeoPixel strip | Supported         |
| RGBW addressable strip  | Supported         |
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

The second constructor argument defines the electrical polarity.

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

KSJ_Output translates that logical intent into the appropriate electrical level.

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

The application owns the output array.

`DigitalOutputBank` provides safe indexed access without hidden heap allocation.

---

# Addressable Strip

```cpp
KSJ::AddressableStrip strip(
    9,
    4
);

strip.setBrightness(24);

if (strip.begin())
{
    strip.setPixel(
        0,
        KSJ::LedColor::redColor()
    );

    strip.setPixel(
        1,
        KSJ::LedColor::yellow()
    );

    strip.setPixel(
        2,
        KSJ::LedColor::blueColor()
    );

    strip.setPixel(
        3,
        KSJ::LedColor::greenColor()
    );

    strip.show();
}
```

Pixel changes remain buffered until `show()` is called.

This allows several pixels to update together.

---

# Addressable LED Wiring

```text
External regulated 5V
├── strip 5V
└── power supply positive

ESP32 GND
├── strip GND
└── external supply GND

ESP32 data GPIO
│
330–470 Ω resistor
│
strip DIN
```

Use the strip's `DIN` connection, not `DOUT`.

A common ground is required between the ESP32 and the external LED power supply.

Do not power a substantial addressable strip through an ESP32 GPIO or 3.3 V pin.

For early testing:

* Use a short strip
* Use low brightness
* Confirm power polarity
* Confirm data direction
* Confirm common ground

---

# LedColor

Built-in readable colors include:

```cpp
KSJ::LedColor::off();
KSJ::LedColor::redColor();
KSJ::LedColor::yellow();
KSJ::LedColor::blueColor();
KSJ::LedColor::greenColor();
KSJ::LedColor::whiteColor();
```

Custom colors are also supported:

```cpp
KSJ::LedColor customColor(
    40,
    12,
    90
);
```

---

# Example Sequences

## Basic LED Bank

The physical four-LED example follows the Prototype Box arrangement:

```text
RED
YELLOW
BLUE
GREEN
ALL ON
ALL OFF
```

## Basic Addressable Strip

The tested nine-pixel strip example runs:

```text
RED
YELLOW
BLUE
GREEN
WHITE
INDIVIDUAL
ALL OFF
```

The `INDIVIDUAL` step demonstrates independent per-pixel colors.

---

# Design Boundary

KSJ_Output applies requested physical state.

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
GPIO or pixel data
    │
    ▼
LED / relay / MOSFET / strip
```

This keeps control policy independent from electrical hardware.

---

# Safety

* Outputs begin in a logical OFF state.
* Confirm whether relay modules are active-high or active-low.
* Never power pumps, motors, solenoids, relays, or large lighting loads directly from an ESP32 GPIO.
* Use appropriate transistors, MOSFETs, relay drivers, and flyback protection.
* Use a regulated external supply for addressable LED strips.
* Share ground between the ESP32 and external supply.
* Keep brightness low during initial strip tests.
* Treat output activation as a request until hardware feedback confirms the result.

---

# Examples

## Basic_Digital_Output

Demonstrates one reusable digital output using the ESP32 onboard LED.

## Basic_LED_Bank

Demonstrates four independent GPIO LEDs followed by whole-bank activation and shutdown.

## Basic_Addressable_Strip

Demonstrates a physically tested nine-pixel addressable strip with:

* Whole-strip colors
* Brightness control
* Per-pixel colors
* Buffered updates
* Safe all-off state

---

# Roadmap

## Current

* Digital output abstraction
* Active-high and active-low operation
* Multi-output digital bank
* Addressable RGB and RGBW strip support
* Physical ordinary-LED validation
* Physical nine-pixel addressable-strip validation

## Next

* Relay hardware example
* PWM output
* Dimmable ordinary LEDs
* Output-state callbacks
* Addressable LED status patterns
* Non-blocking animations

## Future

* Current sensing
* Fault-aware outputs
* Output runtime metrics
* Remote outputs through KSJ_Comms

---

# Philosophy

One logical API.

Many physical implementations.

Safe startup behavior.

Explicit electrical polarity.

Buffered addressable updates.

Small reusable outputs that compose into larger systems.

---

# License

MIT