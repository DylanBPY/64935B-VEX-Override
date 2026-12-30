#include "main.h"
#include "subsystems/drivetrain.hpp"
#include "subsystems/cascade.hpp"
#include "subsystems/claw.hpp"

/*
 * Controller button mapping:
 *   Master Controller:
 *     Left Stick Y-axis: Forward/backward movement
 *     Right Stick X-axis: Turning
 *  Partner Controller:
 *     Left Stick Y-axis: manual cascade movement
 *     L2: Lower the cascade target stack count
 *     R2: Increase the cascade target stack count
 *     Down: Set goal type to alliance
 *     Left: Set goal type to neutral
 *     Up: Set goal type to midfield
 *     L1: Close claw
 *     R1: Open claw
 *     B: Arm claw (while holding)
 */

namespace {
    constexpr int STICK_DEADZONE = 5;
    pros::Controller master{pros::E_CONTROLLER_MASTER};
    pros::Controller partner{pros::E_CONTROLLER_PARTNER};
    ControllerRumble masterRumble{master};
    ControllerRumble partnerRumble{partner};
    Drivetrain drivetrain;
    Cascade cascade;
    Claw claw;
}

int deadzone(int input) {
    if (std::abs(input) < STICK_DEADZONE) {
        input = 0;
    }
    return input;
}

void initialize() {
    cascade.initialize();
    claw.initialize();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {
    while (true) {
        int forward = deadzone(master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y));
        int turn = deadzone(master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X));
        drivetrain.manual(forward, turn);
        
        if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
            cascade.levelDown();
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R2)) {
            cascade.levelUp();
        }
        
        if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            cascade.setGoalHeight(GoalHeight::Alliance);
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
            cascade.setGoalHeight(GoalHeight::Neutral);
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            cascade.setGoalHeight(GoalHeight::Midfield);
        }

        cascade.manual(deadzone(partner.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y)));
        cascade.update();
        
        if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
            claw.close();
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
            claw.open();
        }

        claw.setArmed(partner.get_digital(pros::E_CONTROLLER_DIGITAL_B));
        claw.update(partnerRumble);

        pros::delay(15);
    }
}