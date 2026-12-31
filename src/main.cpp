#include "main.h"
#include "subsystems/controller_rumble.hpp"
#include "subsystems/drivetrain.hpp"
#include "subsystems/cascade.hpp"
#include "subsystems/cascade_tuner.hpp"
#include "subsystems/claw.hpp"
#include <cmath>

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
 *     A: Toggle claw
 *     B: Toggle claw auto-close
 */

namespace {
    constexpr int STICK_DEADZONE = 5;
    pros::Controller master{pros::E_CONTROLLER_MASTER};
    pros::Controller partner{pros::E_CONTROLLER_PARTNER};
    ControllerRumble masterRumble{master};
    ControllerRumble partnerRumble{partner};
    Drivetrain drivetrain;
    Cascade cascade;
    CascadeTuner cascadeTuner{cascade};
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

void disabled() {
    drivetrain.stop();
    cascade.stop();
    claw.stop();
    partnerRumble.stop();
    masterRumble.stop();
}

void competition_initialize() {}

void autonomous() {}

void opcontrol() {
    cascade.setEnabled(cascade.isConfigured());
    while (true) {
        int forward = deadzone(master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y));
        int turn = deadzone(master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X));
        drivetrain.manual(forward, turn);
        
        if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)) {
            cascade.levelDown();
            partnerRumble.confirm();
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R2)) {
            cascade.levelUp();
            partnerRumble.confirm();
        }
        
        if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) {
            cascade.setGoalHeight(GoalHeight::Alliance);
            partnerRumble.confirm();
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)) {
            cascade.setGoalHeight(GoalHeight::Neutral);
            partnerRumble.confirm();
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)) {
            cascade.setGoalHeight(GoalHeight::Midfield);
            partnerRumble.confirm();
        }

        cascade.manual(deadzone(partner.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y)));
        cascadeTuner.update(pros::competition::is_connected() == 0);
        cascade.update();
        
        if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)) {
            claw.close();
            partnerRumble.confirm();
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
            claw.open();
            partnerRumble.confirm();
        } else if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) {
            if (claw.isOpen()) {
                claw.close();
            } else {
                claw.open();
            }
            partnerRumble.confirm();
        }

        if (partner.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) {
            claw.toggleArmed();
            partnerRumble.confirm();
        }
        claw.update(partnerRumble);
        partnerRumble.update();

        pros::delay(15);
    }
}