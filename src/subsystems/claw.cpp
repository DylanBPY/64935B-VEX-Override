#include "subsystems/claw.hpp"

#define DISTANCE_PORT 1
#define MOTOR_PORT 1
#define DIST_LIMIT 75

Claw::Claw()
    : motor(MOTOR_PORT, pros::MotorGears::green, pros::MotorUnits::degrees),
        distSensor(DISTANCE_PORT) {}

void Claw::setState(State state) {
    currentState = state;
    switch (state) {
        case State::OPEN:
            motor.move_absolute(0, 100);
            break;
        case State::CLOSED:
            motor.move_absolute(50, 100);
            break;
    }
}

void Claw::initialize() {
    motor.move_voltage(-5000); // 5 volts reversed to push against hard stop
    pros::delay(150); // Wait for the motor to start moving

    uint32_t startTime = pros::millis();
    int stallCount = 0;
    while (pros::millis() - startTime < 1000) { // 1 second timeout
        double vel = std::abs(motor.get_actual_velocity());
        int32_t current = motor.get_current_draw();

        if (vel < 5 && current > 1000) { // Below 5 RPM and above 1A current
            stallCount++;
        } else {
            stallCount = 0;
        }

        if (stallCount >= 3) {
            break;
        }

        pros::delay(10);
    }

    motor.move_voltage(0);
    pros::delay(50); // Wait for the motor to release tension
    motor.tare_position();
    motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    currentState = State::OPEN;
    armed = false;
}

void Claw::update(ControllerRumble rumble) {
    const bool objectNear = distSensor.get() < DIST_LIMIT;
    if (currentState != State::OPEN || !objectNear) {
        rumble.stopContinuous();
        return;
    }

    if (armed) {
        rumble.stopContinuous();
        rumble.shortRumble();
        setState(State::CLOSED);
    } else {
        rumble.continuous();
    }
}

void Claw::stop() {
    motor.brake();
}