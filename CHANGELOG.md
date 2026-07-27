# Changelog

All notable changes to KSJ_Output are documented here.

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

* Individual green LED activation
* Individual yellow LED activation
* Individual blue LED activation
* Individual red LED activation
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
