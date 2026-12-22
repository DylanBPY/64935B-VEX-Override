#include "subsystems/controller_rumble.hpp"

#include <cstdio>
#include <cstring>

ControllerRumble::ControllerRumble(pros::Controller controller)
	: controller(controller) {}

void ControllerRumble::continuous() {
	const std::uint32_t now = pros::millis();
	if (continuousActive && now - lastContinuousUpdate < 50) {
		return;
	}

	const std::int32_t result = controller.rumble("--------");
	if (result == 1) {
		continuousActive = true;
		lastContinuousUpdate = now;
	} else {
		logFailure("continuous", result);
	}
}

void ControllerRumble::stopContinuous() {
	if (!continuousActive) {
		return;
	}

	const std::int32_t result = controller.rumble("        ");
	if (result == 1) {
		continuousActive = false;
	} else {
		logFailure("stopContinuous", result);
	}
}

void ControllerRumble::shortRumble() {
	sendPattern(".", "shortRumble");
}

void ControllerRumble::longRumble() {
	sendPattern("-", "longRumble");
}

void ControllerRumble::sendPattern(const char* pattern, const char* operation) {
	const std::int32_t result = controller.rumble(pattern);
	if (result == 1) {
		continuousActive = false;
	} else {
		logFailure(operation, result);
	}
}

void ControllerRumble::logFailure(const char* operation, std::int32_t result) {
	const int errorCode = errno;
	const std::uint32_t now = pros::millis();
	if (hasLoggedError && now - lastErrorLog < 1000) {
		return;
	}

	std::printf(
		"ERROR: Controller rumble %s failed: result=%d, errno=%d (%s)\n",
		operation, (int)(result), errorCode,
		std::strerror(errorCode));
	lastErrorLog = now;
	hasLoggedError = true;
}
