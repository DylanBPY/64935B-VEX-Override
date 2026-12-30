#include "subsystems/cascade.hpp"
#include "api.h"







// SANITY CHECK AND IMPLEMENT IN MAIN










// TODO: Set motor ports
// TODO: Tune constants
namespace {
    const std::vector<std::int8_t> MOTOR_PORTS{1, -1};
    constexpr int DEGREES_PER_INCH = 0;
    constexpr double MAX_DEGREES = 0;
    constexpr double KP = 0;
    constexpr double KD = 0;
    constexpr double KS = 0;
    constexpr double MAX_UP_POWER = 127;
    constexpr double MAX_DOWN_POWER = -20;
    constexpr double TOLERANCE = 15;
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

void Cascade::setLevel(int stacks) {
    level = std::clamp(stacks, 0, MAX_STACKS);
    updateTarget();
}

void Cascade::updateTarget() {
    setTargetDegrees((level * STACK_SIZE_IN + goalHeight) * DEGREES_PER_INCH);
}

void Cascade::setTargetDegrees(double degrees) {
    target = std::clamp(degrees, 0.0, MAX_DEGREES);
}

void Cascade::update() {
  const double position = motors.get_position();
  const double velocity = position - lastPos;
  lastPos = position;

  double power;
  if (manualPower != 0) {
    power = manualPower;
    setTargetDegrees(position); // Hold wherever the driver lets go
    if (position >= MAX_DEGREES && power > 0) power = KS;
    if (position <= 0 && power < 0) power = 0;
  } else {
    power = KP * (target - position) - KD * velocity + KS;
    if (target <= 0 && position < TOLERANCE) power = 0; // Resting
  }

  motors.move(static_cast<int>(std::clamp(power, MAX_DOWN_POWER, MAX_UP_POWER)));
}