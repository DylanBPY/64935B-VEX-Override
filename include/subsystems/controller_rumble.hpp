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
	void sendPattern(const char* pattern, const char* operation);
	void logFailure(const char* operation, std::int32_t result);

	pros::Controller controller;
	std::uint32_t lastContinuousUpdate = 0;
	std::uint32_t lastErrorLog = 0;
	bool continuousActive = false;
	bool hasLoggedError = false;
};

#endif
