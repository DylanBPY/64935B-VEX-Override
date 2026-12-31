#include "subsystems/cascade.hpp"
#include <algorithm>
#include <cmath>

// TODO: Set motor ports
// TODO: Tune constants
namespace {
    const std::vector<std::int8_t> MOTOR_PORTS{1, -1};
    constexpr double DEGREES_PER_INCH = 0;
    constexpr double MAX_DEGREES = 0;
    constexpr double DEFAULT_KP = 0;
    constexpr double DEFAULT_KD = 0;
    constexpr double DEFAULT_KS = 0;
    constexpr double DEFAULT_KG = 0;
    constexpr double MAX_TUNING_GAIN = 127;
    constexpr double MAX_UP_POWER = 127;
    constexpr double MAX_DOWN_POWER = -20;
    constexpr double TOLERANCE = 10;
    constexpr int MAX_STACKS = 4;
    constexpr double STACK_SIZE_IN = 6.5;
}

Cascade::Cascade()
    : motors(MOTOR_PORTS), gains{DEFAULT_KP, DEFAULT_KD, DEFAULT_KS, DEFAULT_KG} {}

void Cascade::initialize() {
    motors.set_encoder_units_all(pros::E_MOTOR_ENCODER_DEGREES);
    motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    motors.tare_position_all();
    lastPos = 0;
    telemetry = {};
}

void Cascade::stop() {
    manualPower = 0;
    setEnabled(false);
}

void Cascade::setEnabled(bool shouldEnable) {
    enabled = shouldEnable && isConfigured();
    if (!enabled) {
        manualPower = 0;
        motors.brake();
    }
}

void Cascade::setLevel(int stacks) {
    level = std::clamp(stacks, 0, MAX_STACKS);
    updateTarget();
}

void Cascade::adjustGain(Gain gain, double delta) {
    if (!std::isfinite(delta)) {
        return;
    }

    double* value = nullptr;
    switch (gain) {
        case Gain::Kp: value = &gains.kp; break;
        case Gain::Kd: value = &gains.kd; break;
        case Gain::Ks: value = &gains.ks; break;
        case Gain::Kg: value = &gains.kg; break;
    }

    if (value != nullptr) {
        *value = std::clamp(*value + delta, 0.0, MAX_TUNING_GAIN);
    }
}

double Cascade::getGain(Gain gain) const {
    switch (gain) {
        case Gain::Kp: return gains.kp;
        case Gain::Kd: return gains.kd;
        case Gain::Ks: return gains.ks;
        case Gain::Kg: return gains.kg;
    }
    return 0;
}

bool Cascade::isConfigured() const {
    return DEGREES_PER_INCH > 0 && MAX_DEGREES > 0;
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

  telemetry.position = position;
  telemetry.target = target;
  telemetry.error = target - position;
  telemetry.power = 0;

  if (!enabled || !isConfigured()) {
    motors.brake();
    return;
  }

  double power;
  if (manualPower != 0) {
    power = manualPower;
    setTargetDegrees(position); // Hold wherever the driver lets go
    
    if (position >= MAX_DEGREES && power > 0) power = 0;
    if (position <= 0 && power < 0) power = 0;
  } else {
    const double error = telemetry.error;
    const double proportional = gains.kp * error;
    const double derivative = gains.kd * -velocity;
    const double friction = std::abs(error) > TOLERANCE 
        ? std::copysign(gains.ks, error) : 0;
    const double gravity = (target > TOLERANCE || position > TOLERANCE) ? gains.kg : 0;
    power = proportional + derivative + friction + gravity;

    if (target <= 0 && position < TOLERANCE) power = 0; // Resting
  }

  power = std::clamp(power, MAX_DOWN_POWER, MAX_UP_POWER);
  telemetry.target = target;
  telemetry.error = target - position;
  telemetry.power = power;
  motors.move(static_cast<int>(power));
}