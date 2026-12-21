#ifndef DRIVETRAIN_HPP
#define DRIVETRAIN_HPP

#include "api.h"

class Drivetrain {
public:
	Drivetrain();

	void manual(int forward, int turn);
	void stop();

private:
	pros::MotorGroup left_motors_;
	pros::MotorGroup right_motors_;
};

#endif
