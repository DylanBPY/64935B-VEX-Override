#include "subsystems/cascade.hpp"
#include <algorithm>
#include <cmath>

// TODO: Set motor ports
// TODO: Tune constants
namespace {
    const std::vector<std::int8_t> MOTOR_PORTS{1, -1};
    constexpr double DEGREES_PER_INCH = 0;
    constexpr double MAX_DEGREES = 0;
    constexpr double KP = 0; // Proportional
    constexpr double KD = 0; // Derivative
    constexpr double KS = 0; // Stattic friction
    constexpr double KG = 0; // Gravity
    constexpr double MAX_UP_POWER = 127;
    constexpr double MAX_DOWN_POWER = -20;
    constexpr double TOLERANCE = 10;
    constexpr int MAX_STACKS = 4;
    constexpr double STACK_SIZE_IN = 6.5;
}

Cascade::Cascade()
    : motors(MOTOR_PORTS) {}

void Cascade::initialize() {
    motors.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);
    motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    motors.tare_position_all();
}

void Cascade::stop() {
    manualPower = 0;
    motors.brake();
}

void Cascade::setLevel(int stacks) {
    level = std::clamp(stacks, 0, MAX_STACKS);
    updateTarget();
}

void Cascade::updateTarget() {
    double targetDegrees = 0; // 0 degrees at level 0
    if (level != 0) {
        targetDegrees = (level * STACK_SIZE_IN + goalHeight) * DEGREES_PER_INCH;
    }
    setTargetDegrees(targetDegrees);
}

void Cascade::setTargetDegrees(double degrees) {
    target = std::clamp(degrees, 0.0, MAX_DEGREES);
}

void Cascade::update() {
  const double position = (motors.get_position(0) + motors.get_position(1)) / 2.0;
  const double velocity = position - lastPos;
  lastPos = position;

  double power;
  if (manualPower != 0) {
    power = manualPower;
    setTargetDegrees(position); // Hold wherever the driver lets go
    
    if (position >= MAX_DEGREES && power > 0) power = 0;
    if (position <= 0 && power < 0) power = 0;
  } else {
    const double error = target - position;
    const double proportional = KP * error;
    const double derivative = KD * -velocity;
    const double friction = std::abs(error) > TOLERANCE 
        ? std::copysign(KS, error) : 0;
    const double gravity = (target > TOLERANCE || position > TOLERANCE) ? KG : 0;
    power = proportional + derivative + friction + gravity;

    if (target <= 0 && position < TOLERANCE) power = 0; // Resting
  }

  motors.move(static_cast<int>(std::clamp(power, MAX_DOWN_POWER, MAX_UP_POWER)));
}