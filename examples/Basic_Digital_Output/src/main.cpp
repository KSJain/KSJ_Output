#include <Arduino.h>

#include <KSJ_DigitalOutput.h>

namespace Pins
{
    constexpr uint8_t ONBOARD_LED = 2;
}

namespace Timing
{
    constexpr uint32_t TOGGLE_INTERVAL_MS =
        1000;
}

KSJ::DigitalOutput onboardLed(
    Pins::ONBOARD_LED,
    true
);

uint32_t previousToggleMs = 0;

void setup()
{
    Serial.begin(115200);
    delay(200);

    Serial.println();
    Serial.println(
        "KSJ_Output Basic_Digital_Output"
    );

    onboardLed.begin();

    Serial.print("Output pin: ");
    Serial.println(
        onboardLed.pin()
    );

    Serial.print("Active high: ");
    Serial.println(
        onboardLed.isActiveHigh()
            ? "YES"
            : "NO"
    );

    Serial.println(
        "Onboard LED ready."
    );
}

void loop()
{
    const uint32_t nowMs =
        millis();

    if (
        nowMs - previousToggleMs <
        Timing::TOGGLE_INTERVAL_MS
    )
    {
        return;
    }

    previousToggleMs = nowMs;

    onboardLed.toggle();

    Serial.print("LED: ");
    Serial.println(
        onboardLed.isOn()
            ? "ON"
            : "OFF"
    );
}