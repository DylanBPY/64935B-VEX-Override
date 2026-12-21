#include "subsystems/drivetrain.hpp"

// TODO: Set correct motor ports
Drivetrain::Drivetrain() : left_motors_({1, -2, 3}), right_motors_({-4, 5, -6}) {}

double cubicScale(int input) {
    // 127^2 = 16129.0 (constrain to [-127, 127])
    return (input * input * input) / 16129.0;
}

void Drivetrain::manual(int forward, int turn) {
    double scaledForward = cubicScale(forward);
    double scaledTurn = cubicScale(turn);

	left_motors_.move(scaledForward - scaledTurn);
	right_motors_.move(scaledForward + scaledTurn);
}

void Drivetrain::stop() {
	left_motors_.move(0);
	right_motors_.move(0);
}