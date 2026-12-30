#include "subsystems/controller_rumble.hpp"

#include <cstdio>
#include <cstring>

ControllerRumble::ControllerRumble(pros::Controller controller)
	: controller(controller) {}

void ControllerRumble::sensorDetected() {
	sensorActive = true;
}

void ControllerRumble::stopSensor() {
	sensorActive = false;
}

void ControllerRumble::shortRumble() {
	confirmationUntil = pros::millis() + 250;
	sendPattern(".", "shortRumble");
}

void ControllerRumble::longRumble() {
	confirmationUntil = pros::millis() + 500;
	sendPattern("-", "longRumble");
}

void ControllerRumble::confirm() {
	const std::uint32_t now = pros::millis();
	confirmationUntil = now + 250;
	sendPattern(".", "confirm");
}

void ControllerRumble::update() {
	const std::uint32_t now = pros::millis();

	if (confirmationUntil != 0) {
		if (now >= confirmationUntil) {
			confirmationUntil = 0;
			sensorRumbling = false;
		} else {
			return;
		}
	}

	if (sensorActive) {
		if (!sensorRumbling || now - lastSensorUpdate >= 100) {
			if (sendPattern("--------", "sensorDetected")) {
				sensorRumbling = true;
				lastSensorUpdate = now;
			}
		}
	} else if (sensorRumbling) {
		if (sendPattern("        ", "stopSensor")) {
			sensorRumbling = false;
		}
	}
}

void ControllerRumble::stop() {
	sensorActive = false;
	confirmationUntil = 0;
	if (sensorRumbling) {
		sendPattern("        ", "stop");
		sensorRumbling = false;
	}
}

bool ControllerRumble::sendPattern(const char* pattern, const char* operation) {
	const std::int32_t result = controller.rumble(pattern);
	if (result == 1) {
		return true;
	}
	logFailure(operation, result);
	return false;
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
