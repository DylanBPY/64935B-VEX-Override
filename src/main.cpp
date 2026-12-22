#include "main.h"
#include "drivetrain.hpp"

namespace {
    Drivetrain drivetrain;
}

void initialize() {}

void disabled() {}

void competition_initialize() {}

void autonomous() {
	drivetrain.stop();
}

void opcontrol() {
    pros::Controller master =  pros::Controller(pros::E_CONTROLLER_MASTER);
    pros::Controller partner = pros::Controller(pros::E_CONTROLLER_PARTNER);

    while (true) {
        int forward = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int turn = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        drivetrain.manual(forward, turn);

        pros::delay(20);
    }
}
