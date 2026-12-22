#include "subsystems/drivetrain.hpp"

// 11w (front), 11w (back), 5.5w
#define LEFT_PORTS {-1, -1, -1}
#define RIGHT_PORTS {1, 1, 1}

// TODO: Set correct motor ports (negative for reverse)
Drivetrain::Drivetrain()
    : left_motors(LEFT_PORTS), right_motors(RIGHT_PORTS) {}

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