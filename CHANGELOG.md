# Changelog

All notable changes to KSJ_Output are documented here.

## 0.3.0

### Added

* Added `AddressableStrip`
* Added `LedColor`
* Added WS2812 and NeoPixel-compatible strip support
* Added RGB and RGBW color representation
* Added per-pixel color control
* Added whole-strip color filling
* Added partial-strip color filling
* Added global brightness control
* Added buffered updates through `show()`
* Added access to the underlying Adafruit NeoPixel implementation
* Added `Basic_Addressable_Strip` example

### Verified

* Nine-pixel addressable strip initialization
* Whole-strip red output
* Whole-strip yellow output
* Whole-strip blue output
* Whole-strip green output
* Whole-strip white output
* Independent per-pixel colors
* Whole-strip shutdown
* Serial output matched physical strip behavior
* Existing `Basic_LED_Bank` example still builds
* Existing `Basic_Digital_Output` example still builds

## 0.2.0

### Added

* Added `DigitalOutputBank`
* Added control of multiple ordinary digital outputs
* Added indexed `on`, `off`, `set`, and `toggle` operations
* Added `onAll`, `offAll`, and `toggleAll`
* Added output-count inspection
* Added safe output lookup through `outputAt`
* Added bounds checking for invalid indexes
* Added `Basic_LED_Bank` example
* Added four-LED physical validation

### Verified

* Individual red LED activation
* Individual yellow LED activation
* Individual blue LED activation
* Individual green LED activation
* Whole-bank activation
* Whole-bank shutdown
* Existing `Basic_Digital_Output` compatibility

## 0.1.1

### Added

* Added `IOutputDevice`
* Added `DigitalOutput`
* Added active-high and active-low operation
* Added logical `on`, `off`, `set`, and `toggle`
* Added state inspection
* Added `Basic_Digital_Output` example
* Validated using the ESP32 onboard LED
