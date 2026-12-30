#include "subsystems/drivetrain.hpp"

#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <algorithm>

// TODO: Set correct motor ports (negative for reverse)
// 11w (front), 11w (back), 5.5w
namespace {
    const std::vector<std::int8_t> LEFT_PORTS{-1, -1, -1};
    const std::vector<std::int8_t> RIGHT_PORTS{1, 1, 1};
}

Drivetrain::Drivetrain()
    : left_motors(LEFT_PORTS), right_motors(RIGHT_PORTS) {}

int cubicScale(int input) {
   const double scaled = (input * input * input) / (127.0 * 127.0);
   return std::clamp((int)(std::lround(scaled)), -127, 127);
}

void Drivetrain::manual(int forward, int turn) {
    const int scaledForward = cubicScale(forward);
    const int scaledTurn = cubicScale(turn);
    
    int left = scaledForward - scaledTurn;
    int right = scaledForward + scaledTurn;
    const int maxMagnitude = std::max({127, std::abs(left), std::abs(right)});

    left = (int)(std::lround(left * 127.0 / maxMagnitude));
    right = (int)(std::lround(right * 127.0 / maxMagnitude));

    left_motors.move(left);
	right_motors.move(right);
}

void Drivetrain::stop() {
	left_motors.move(0);
	right_motors.move(0);
}