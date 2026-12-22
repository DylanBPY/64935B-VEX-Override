#ifndef DRIVETRAIN_HPP
#define DRIVETRAIN_HPP

#include "api.h"

class Drivetrain {
public:
	Drivetrain();

	void manual(int forward, int turn);
	void stop();

private:
	pros::MotorGroup left_motors;
	pros::MotorGroup right_motors;
};

#endif