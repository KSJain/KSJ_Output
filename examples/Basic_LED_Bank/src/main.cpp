#include <Arduino.h>

#include <KSJ_DigitalOutput.h>
#include <KSJ_DigitalOutputBank.h>

namespace Pins
{
    constexpr uint8_t LED_RED = 13;
    constexpr uint8_t LED_YELLOW = 14;
    constexpr uint8_t LED_GREEN = 32;
    constexpr uint8_t LED_BLUE = 33;
}

namespace Timing
{
    constexpr uint32_t STEP_INTERVAL_MS =
        700;
}

enum class LedIndex : size_t
{
    Red = 0,
    Yellow,
    Green,
    Blue
};

enum class TestStep : uint8_t
{
    Green,
    Yellow,
    Blue,
    Red,
    AllOn,
    AllOff
};

KSJ::DigitalOutput leds[]
{
    KSJ::DigitalOutput(
        Pins::LED_RED,
        true
    ),

    KSJ::DigitalOutput(
        Pins::LED_YELLOW,
        true
    ),

    KSJ::DigitalOutput(
        Pins::LED_GREEN,
        true
    ),

    KSJ::DigitalOutput(
        Pins::LED_BLUE,
        true
    )
};

constexpr size_t LED_COUNT =
    sizeof(leds) /
    sizeof(leds[0]);

KSJ::DigitalOutputBank ledBank(
    leds,
    LED_COUNT
);

TestStep currentStep =
    TestStep::Green;

uint32_t previousStepMs = 0;

const char* stepName(
    TestStep step
)
{
    switch (step)
    {
        case TestStep::Green:
            return "GREEN";

        case TestStep::Yellow:
            return "YELLOW";

        case TestStep::Blue:
            return "BLUE";

        case TestStep::Red:
            return "RED";

        case TestStep::AllOn:
            return "ALL ON";

        case TestStep::AllOff:
            return "ALL OFF";

        default:
            return "UNKNOWN";
    }
}

void printBankState()
{
    Serial.println(
        "------------------------"
    );

    Serial.print("GREEN:  ");
    Serial.println(
        ledBank.isOn(
            static_cast<size_t>(
                LedIndex::Green
            )
        )
            ? "ON"
            : "OFF"
    );

    Serial.print("YELLOW: ");
    Serial.println(
        ledBank.isOn(
            static_cast<size_t>(
                LedIndex::Yellow
            )
        )
            ? "ON"
            : "OFF"
    );

    Serial.print("BLUE:   ");
    Serial.println(
        ledBank.isOn(
            static_cast<size_t>(
                LedIndex::Blue
            )
        )
            ? "ON"
            : "OFF"
    );

    Serial.print("RED:    ");
    Serial.println(
        ledBank.isOn(
            static_cast<size_t>(
                LedIndex::Red
            )
        )
            ? "ON"
            : "OFF"
    );

    Serial.println(
        "------------------------"
    );
}

void applyStep(
    TestStep step
)
{
    ledBank.offAll();

    switch (step)
    {
        case TestStep::Green:
        {
            ledBank.on(
                static_cast<size_t>(
                    LedIndex::Green
                )
            );

            break;
        }

        case TestStep::Yellow:
        {
            ledBank.on(
                static_cast<size_t>(
                    LedIndex::Yellow
                )
            );

            break;
        }

        case TestStep::Blue:
        {
            ledBank.on(
                static_cast<size_t>(
                    LedIndex::Blue
                )
            );

            break;
        }

        case TestStep::Red:
        {
            ledBank.on(
                static_cast<size_t>(
                    LedIndex::Red
                )
            );

            break;
        }

        case TestStep::AllOn:
        {
            ledBank.onAll();
            break;
        }

        case TestStep::AllOff:
        default:
        {
            ledBank.offAll();
            break;
        }
    }

    Serial.println();

    Serial.print("LED step: ");
    Serial.println(
        stepName(step)
    );

    printBankState();
}

void advanceStep()
{
    switch (currentStep)
    {
        case TestStep::Green:
            currentStep =
                TestStep::Yellow;
            break;

        case TestStep::Yellow:
            currentStep =
                TestStep::Blue;
            break;

        case TestStep::Blue:
            currentStep =
                TestStep::Red;
            break;

        case TestStep::Red:
            currentStep =
                TestStep::AllOn;
            break;

        case TestStep::AllOn:
            currentStep =
                TestStep::AllOff;
            break;

        case TestStep::AllOff:
        default:
            currentStep =
                TestStep::Green;
            break;
    }
}

void setup()
{
    Serial.begin(115200);
    delay(300);

    Serial.println();
    Serial.println(
        "KSJ_Output Basic_LED_Bank"
    );

    ledBank.begin();

    Serial.print("LED count: ");
    Serial.println(
        ledBank.count()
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
        Timing::STEP_INTERVAL_MS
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