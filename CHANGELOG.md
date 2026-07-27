# Changelog

All notable changes to KSJ_Output are documented here.

## 0.2.0

### Added

- Added `DigitalOutputBank`
- Added support for controlling multiple ordinary LEDs
- Added indexed `on`, `off`, `set`, and `toggle` operations
- Added whole-bank `onAll`, `offAll`, and `toggleAll` operations
- Added `AddressableStrip`
- Added WS2812 and NeoPixel-compatible output support
- Added RGB and RGBW color representation
- Added per-pixel color control
- Added whole-strip and partial-strip filling
- Added brightness control
- Added access to the underlying Adafruit NeoPixel implementation
- Added `Basic_LED_Bank` example
- Added `Basic_Addressable_Strip` example

## 0.1.1

- Added reusable digital output abstraction
- Added active-high and active-low support
- Added logical `on`, `off`, `set`, and `toggle`
- Added `Basic_Digital_Output` example

## 0.1.0

- Added `IOutputDevice` interface
- Added active-high and active-low digital output support
- Added logical `on`, `off`, `set`, and `toggle` operations
- Added output-state inspection
- Added `Basic_Digital_Output` example
- Validated using the ESP32 onboard LED