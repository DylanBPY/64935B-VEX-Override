#ifndef CASCADE_TUNER_HPP
#define CASCADE_TUNER_HPP

#include "subsystems/cascade.hpp"

#include <cstdint>

class CascadeTuner {
public:
    explicit CascadeTuner(Cascade& cascade) : cascade(cascade) {}

    void update(bool tuningAllowed);

private:
    void handleTouch(int x, int y);
    void render(bool tuningAllowed);
    void drawButton(int x0, int y0, int x1, int y1, std::uint32_t color, const char* text);

    Cascade& cascade;
    Cascade::Gain selectedGain = Cascade::Gain::Kp;
    std::uint32_t lastRender = 0;
    std::int32_t lastPressCount = 0;
    bool touchErrorReported = false;
};

#endif
