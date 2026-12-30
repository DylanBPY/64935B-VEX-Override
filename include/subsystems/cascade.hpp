#ifndef CASCADE_HPP
#define CASCADE_HPP

#include "api.h"

// GoalHeight type = height (inches)
namespace GoalHeight {
    constexpr double Alliance = 3.25;
    constexpr double Neutral = 5.77;
    constexpr double Midfield = 8.77;
}

class Cascade {
public:
    Cascade();
    
    void initialize();
    void update();
    void stop();
    void setGoalHeight(double goal) { goalHeight = goal; updateTarget(); }
    void levelUp() { setLevel(level + 1); }
    void levelDown() { setLevel(level - 1); }
    void toFloor() { setLevel(0); }
    void setLevel(int stacks);
    void manual(int power) { manualPower = power; }

 private:
    void updateTarget();
    void setTargetDegrees(double degrees);

    pros::MotorGroup motors;
    double goalHeight = GoalHeight::Alliance;
    int level = 0;
    double target = 0;
    double lastPos = 0;
    int manualPower = 0;
};

#endif