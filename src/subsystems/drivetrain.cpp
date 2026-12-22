#include "subsystems/drivetrain.hpp"

// TODO: Set correct motor ports (negative for reverse)
Drivetrain::Drivetrain()
    : left_motors({1, -2, 3}), right_motors({-4, 5, -6}) {}

double cubicScale(int input) {
    // 127^2 = 16129.0 (constrain to [-127, 127])
    return (input * input * input) / 16129.0;
}

void Drivetrain::manual(int forward, int turn) {
    double scaledForward = cubicScale(forward);
    double scaledTurn = cubicScale(turn);

	left_motors.move(scaledForward - scaledTurn);
	right_motors.move(scaledForward + scaledTurn);
}

void Drivetrain::stop() {
	left_motors.move(0);
	right_motors.move(0);
}