#include "main.h"
#include "subsystems/drivetrain.hpp"
#include "subsystems/claw.hpp"

/*
 * Controller button mapping:
 *   Master Controller:
 *     Left Stick Y-axis: Forward/backward movement
 *     Right Stick X-axis: Turning
 *  Partner Controller:
 *     R1: Arm claw (while holding)
 */

namespace {
    pros::Controller master{pros::E_CONTROLLER_MASTER};
    pros::Controller partner{pros::E_CONTROLLER_PARTNER};
    ControllerRumble masterRumble{master};
    ControllerRumble partnerRumble{partner};
    Drivetrain drivetrain;
    Claw claw;
}

void initialize() {
    claw.initialize();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
	drivetrain.stop();
    claw.stop();
}

void opcontrol() {
    while (true) {
        int forward = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int turn = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        drivetrain.manual(forward, turn);
        
        claw.setArmed(partner.get_digital(pros::E_CONTROLLER_DIGITAL_R1));
        claw.update(partnerRumble);

        pros::delay(20);
    }

    drivetrain.stop();
    claw.stop();
    masterRumble.stopContinuous();
    partnerRumble.stopContinuous();
}
