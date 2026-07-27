# KSJ_Output v0.3.0

KSJ_Output now supports addressable RGB and RGBW LED strips.

This release introduces `AddressableStrip` and `LedColor`, expanding the library beyond ordinary GPIO outputs and multi-output LED banks.

## Added

* WS2812 and NeoPixel-compatible strip support
* RGB and RGBW color representation
* Per-pixel color control
* Whole-strip and partial-strip color fills
* Global brightness control
* Buffered updates through `show()`
* Access to the native Adafruit NeoPixel object
* `Basic_Addressable_Strip` example

## Physically Verified

A nine-pixel addressable strip successfully completed:

```text
RED
YELLOW
BLUE
GREEN
WHITE
INDIVIDUAL
ALL OFF
```

Serial output corresponded with the physical strip behavior.

## Compatibility

The following examples were also retained:

* `Basic_Digital_Output`
* `Basic_LED_Bank`
* `Basic_Addressable_Strip`

This release establishes the lighting foundation for Prototype Box status feedback, environmental indicators, and future RAMU interaction patterns.
