#include "subsystems/cascade_tuner.hpp"

#include <cstdio>

namespace {
    constexpr std::uint32_t BLACK = 0x00000000;
    constexpr std::uint32_t WHITE = 0x00FFFFFF;
    constexpr std::uint32_t BLUE = 0x000050A0;
    constexpr std::uint32_t GREEN = 0x00006020;
    constexpr std::uint32_t RED = 0x00A02020;
    constexpr std::uint32_t RENDER_INTERVAL_MS = 200;

    double gainStep(Cascade::Gain gain) {
        switch (gain) {
            case Cascade::Gain::Kp:
            case Cascade::Gain::Kd:
                return 0.05;
            case Cascade::Gain::Ks:
            case Cascade::Gain::Kg:
                return 1.0;
        }
        return 0.05;
    }

    const char* gainName(Cascade::Gain gain) {
        switch (gain) {
            case Cascade::Gain::Kp: return "KP";
            case Cascade::Gain::Kd: return "KD";
            case Cascade::Gain::Ks: return "KS";
            case Cascade::Gain::Kg: return "KG";
        }
        return "?";
    }

    void reportScreenError(const char* operation, std::uint32_t result) {
        if (result == static_cast<std::uint32_t>(PROS_ERR)) {
            std::printf("Cascade tuner screen error: %s\n", operation);
        }
    }
}

void CascadeTuner::update(bool tuningAllowed) {
    const pros::screen_touch_status_s_t touch = pros::screen::touch_status();
    if (touch.touch_status == pros::E_TOUCH_ERROR) {
        if (!touchErrorReported) {
            std::printf("Cascade tuner could not read Brain screen touch input\n");
            touchErrorReported = true;
        }
    } else {
        touchErrorReported = false;
    }

    if (touch.touch_status == pros::E_TOUCH_PRESSED &&
        touch.press_count != lastPressCount) {
        lastPressCount = touch.press_count;
        if (tuningAllowed && cascade.isConfigured()) {
            handleTouch(touch.x, touch.y);
        }
    }

    const std::uint32_t now = pros::millis();
    if (now - lastRender >= RENDER_INTERVAL_MS) {
        render(tuningAllowed);
        lastRender = now;
    }
}

void CascadeTuner::handleTouch(int x, int y) {
    if (y >= 200 && x >= 350) {
        if (cascade.isEnabled()) {
            cascade.stop();
        } else if (cascade.isConfigured()) {
            cascade.setEnabled(true);
        }
        return;
    }

    if (y >= 65 && y < 100) {
        if (x < 120) {
            selectedGain = Cascade::Gain::Kp;
        } else if (x < 240) {
            selectedGain = Cascade::Gain::Kd;
        } else if (x < 360) {
            selectedGain = Cascade::Gain::Ks;
        } else {
            selectedGain = Cascade::Gain::Kg;
        }
        return;
    }

    if (y >= 105 && y < 145) {
        cascade.adjustGain(selectedGain, x < 240 ? -gainStep(selectedGain) : gainStep(selectedGain));
        return;
    }

    if (y >= 150 && y < 195) {
        if (x < 240) {
            cascade.levelDown();
        } else {
            cascade.levelUp();
        }
    }
}

void CascadeTuner::drawButton(
    int x0,
    int y0,
    int x1,
    int y1,
    std::uint32_t color,
    const char* text
) {
    reportScreenError("set pen", pros::screen::set_pen(color));
    reportScreenError("fill button", pros::screen::fill_rect(x0, y0, x1, y1));
    reportScreenError("set text pen", pros::screen::set_pen(WHITE));
    pros::screen::print(pros::E_TEXT_MEDIUM, x0 + 8, y0 + 12, "%s", text);
}

void CascadeTuner::render(bool tuningAllowed) {
    reportScreenError("set background", pros::screen::set_eraser(BLACK));
    reportScreenError("erase screen", pros::screen::erase());
    reportScreenError("set text pen", pros::screen::set_pen(WHITE));

    const CascadeTelemetry data = cascade.getTelemetry();
    pros::screen::print(pros::E_TEXT_MEDIUM, 8, 5, "CASCADE TUNER");
    pros::screen::print(
        pros::E_TEXT_MEDIUM, 8, 28,
        "POS %.0f  TGT %.0f  ERR %.0f  PWR %.0f",
        data.position, data.target, data.error, data.power
    );

    if (!cascade.isConfigured()) {
        pros::screen::print(pros::E_TEXT_MEDIUM, 8, 48, "Set DEGREES_PER_INCH and MAX_DEGREES in cascade.cpp first");
    } else if (!tuningAllowed) {
        pros::screen::print(pros::E_TEXT_MEDIUM, 8, 48, "Tuning locked while field control is connected");
    } else {
        pros::screen::print(pros::E_TEXT_MEDIUM, 8, 48, "RAM only: select gain, +/-; level buttons test target steps");
    }

    const Cascade::Gain gains[] = {
        Cascade::Gain::Kp,
        Cascade::Gain::Kd,
        Cascade::Gain::Ks,
        Cascade::Gain::Kg
    };
    const int gainX[] = {5, 125, 245, 365};
    for (int i = 0; i < 4; ++i) {
        const bool selected = gains[i] == selectedGain;
        drawButton(
            gainX[i],
            65,
            gainX[i] + 110,
            100,
            selected ? BLUE : 0x00303030,
            ""
        );
        pros::screen::print(
            pros::E_TEXT_MEDIUM,
            gainX[i] + 10,
            75,
            "%s %.2f",
            gainName(gains[i]),
            cascade.getGain(gains[i])
        );
    }

    drawButton(5, 105, 230, 145, BLUE, "-  DECREASE");
    drawButton(250, 105, 475, 145, BLUE, "+  INCREASE");
    drawButton(5, 150, 230, 195, BLUE, "LEVEL -");
    drawButton(250, 150, 475, 195, BLUE, "LEVEL +");
    drawButton(
        350,
        200,
        475,
        238,
        cascade.isEnabled() ? RED : GREEN,
        cascade.isEnabled() ? "LIFT STOP" : "LIFT ENABLE"
    );

    pros::screen::print(
        pros::E_TEXT_MEDIUM, 8, 210,
        "Selected %s  Step %.2f  Level %d",
        gainName(selectedGain), gainStep(selectedGain), cascade.getLevel()
    );
}
