#include "subsystems/controller_rumble.hpp"
#include "subsystems/claw.hpp"

#include <cmath>
#include <cstdio>

// TODO: Set correct motor and distance sensor ports
// TODO: Tune DIST_LIMIT based on testing
namespace {
    constexpr int DISTANCE_PORT = 1;
    constexpr int MOTOR_PORT = 1;
    constexpr int DIST_LIMIT = 75;
}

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
    bool homed = false;
    while (pros::millis() - startTime < 1000) { // 1 second timeout
        int vel = motor.get_actual_velocity();
        int current = motor.get_current_draw();

        // Below 5 RPM and above 1A current
        if (std::abs(vel) < 5 && current > 1000) { 
            stallCount++;
        } else {
            stallCount = 0;
        }

        if (stallCount >= 3) {
            homed = true;
            break;
        }

        pros::delay(10);
    }

    motor.move_voltage(0);
    pros::delay(50); // Wait for the motor to release tension

    if (!homed) {
        std::printf(
            "ERROR: Claw homing failed: homed=%d, stall=%d/3, elapsed=%u ms\n",
            homed, stallCount, pros::millis() - startTime);
    }

    motor.tare_position();
    motor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    currentState = State::OPEN;
    armed = false;
}

void Claw::update(ControllerRumble& rumble) {
    const int distance = distSensor.get();
    const bool objectNear = distance > 0 && distance < DIST_LIMIT;
    if (currentState != State::OPEN) {
        rumble.stopSensor();
        return;
    }

    if (!objectNear) {
        rumble.stopSensor();
        return;
    }

    if (armed) {
        rumble.confirm();
        setState(State::CLOSED);
        armed = false;
    } else {
        rumble.sensorDetected();
    }
}

void Claw::stop() {
    motor.brake();
}