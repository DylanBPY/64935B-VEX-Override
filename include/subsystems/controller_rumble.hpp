#ifndef CONTROLLER_RUMBLE_HPP
#define CONTROLLER_RUMBLE_HPP

#include "api.h"

#include <cstdint>

class ControllerRumble {
public:
	explicit ControllerRumble(pros::Controller controller);

	void continuous();
	void stopContinuous();
	void shortRumble();
	void longRumble();

private:
	void sendPattern(const char* pattern);

	pros::Controller controller;
	std::uint32_t lastContinuousUpdate = 0;
	bool continuousActive = false;
};

#endif
