#include <Arduino.h>

#include <KSJ_AddressableStrip.h>
#include <LedColor.h>

namespace Pins
{
    constexpr uint8_t ADDRESSABLE_LED_DATA =
        12;
}

namespace StripConfig
{
    constexpr uint16_t PIXEL_COUNT =
        9;

    constexpr uint8_t BRIGHTNESS =
        24;

    constexpr uint32_t STEP_INTERVAL_MS =
        800;
}

enum class StripStep : uint8_t
{
    Red,
    Yellow,
    Blue,
    Green,
    White,
    Individual,
    AllOff
};

KSJ::AddressableStrip strip(
    StripConfig::PIXEL_COUNT,
    Pins::ADDRESSABLE_LED_DATA
);

StripStep currentStep =
    StripStep::Red;

uint32_t previousStepMs = 0;

const char* stepName(
    StripStep step
)
{
    switch (step)
    {
        case StripStep::Red:
            return "RED";

        case StripStep::Yellow:
            return "YELLOW";

        case StripStep::Blue:
            return "BLUE";

        case StripStep::Green:
            return "GREEN";

        case StripStep::White:
            return "WHITE";

        case StripStep::Individual:
            return "INDIVIDUAL";

        case StripStep::AllOff:
            return "ALL OFF";

        default:
            return "UNKNOWN";
    }
}

void applyStep(
    StripStep step
)
{
    strip.clear();

    switch (step)
    {
        case StripStep::Red:
        {
            strip.fill(
                KSJ::LedColor::redColor()
            );

            break;
        }

        case StripStep::Yellow:
        {
            strip.fill(
                KSJ::LedColor::yellow()
            );

            break;
        }

        case StripStep::Blue:
        {
            strip.fill(
                KSJ::LedColor::blueColor()
            );

            break;
        }

        case StripStep::Green:
        {
            strip.fill(
                KSJ::LedColor::greenColor()
            );

            break;
        }

        case StripStep::White:
        {
            strip.fill(
                KSJ::LedColor::whiteColor()
            );

            break;
        }

        case StripStep::Individual:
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

            break;
        }

        case StripStep::AllOff:
        default:
        {
            strip.clear();
            break;
        }
    }

    strip.show();

    Serial.print("Strip step: ");

    Serial.println(
        stepName(step)
    );
}

void advanceStep()
{
    switch (currentStep)
    {
        case StripStep::Red:
            currentStep =
                StripStep::Yellow;
            break;

        case StripStep::Yellow:
            currentStep =
                StripStep::Blue;
            break;

        case StripStep::Blue:
            currentStep =
                StripStep::Green;
            break;

        case StripStep::Green:
            currentStep =
                StripStep::White;
            break;

        case StripStep::White:
            currentStep =
                StripStep::Individual;
            break;

        case StripStep::Individual:
            currentStep =
                StripStep::AllOff;
            break;

        case StripStep::AllOff:
        default:
            currentStep =
                StripStep::Red;
            break;
    }
}

void setup()
{
    Serial.begin(115200);
    delay(300);

    Serial.println();
    Serial.println(
        "KSJ_Output Basic_Addressable_Strip"
    );

    strip.setBrightness(
        StripConfig::BRIGHTNESS
    );

    if (!strip.begin())
    {
        Serial.println(
            "Addressable strip initialization failed."
        );

        return;
    }

    Serial.print("Data pin: ");
    Serial.println(
        strip.dataPin()
    );

    Serial.print("Pixel count: ");
    Serial.println(
        strip.pixelCount()
    );

    Serial.print("Brightness: ");
    Serial.println(
        strip.brightness()
    );

    applyStep(
        currentStep
    );
}

void loop()
{
    const uint32_t nowMs =
        millis();

    if (
        nowMs - previousStepMs <
        StripConfig::STEP_INTERVAL_MS
    )
    {
        return;
    }

    previousStepMs = nowMs;

    advanceStep();

    applyStep(
        currentStep
    );
}