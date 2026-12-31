#ifndef CASCADE_HPP
#define CASCADE_HPP

#include "api.h"

struct CascadeTelemetry {
    double position = 0;
    double target = 0;
    double error = 0;
    double power = 0;
};

// GoalHeight type = height (inches)
namespace GoalHeight {
    constexpr double Alliance = 3.25;
    constexpr double Neutral = 5.77;
    constexpr double Midfield = 8.77;
}

class Cascade {
public:
    enum class Gain {
        Kp,
        Kd,
        Ks,
        Kg
    };

    Cascade();
    
    void initialize();
    void update();
    void stop();
    void setEnabled(bool enabled);
    void setGoalHeight(double goal) { goalHeight = goal; updateTarget(); }
    void levelUp() { setLevel(level + 1); }
    void levelDown() { setLevel(level - 1); }
    void toFloor() { setLevel(0); }
    void setLevel(int stacks);
    void manual(int power) { manualPower = power; }
    void adjustGain(Gain gain, double delta);
    double getGain(Gain gain) const;
    CascadeTelemetry getTelemetry() const { return telemetry; }
    int getLevel() const { return level; }
    bool isEnabled() const { return enabled; }
    bool isConfigured() const;

 private:
    void updateTarget();
    void setTargetDegrees(double degrees);

    struct Gains {
        double kp = 0;
        double kd = 0;
        double ks = 0;
        double kg = 0;
    };

    pros::MotorGroup motors;
    double goalHeight = GoalHeight::Alliance;
    int level = 0;
    double target = 0;
    double lastPos = 0;
    int manualPower = 0;
    bool enabled = false;
    Gains gains;
    CascadeTelemetry telemetry;
};

#endif