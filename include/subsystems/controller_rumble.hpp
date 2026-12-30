#ifndef CONTROLLER_RUMBLE_HPP
#define CONTROLLER_RUMBLE_HPP

#include "api.h"

#include <cstdint>

class ControllerRumble {
public:
	explicit ControllerRumble(pros::Controller controller);

	void sensorDetected();
	void stopSensor();
	void confirm();
	void shortRumble();
	void longRumble();
	void update();
	void stop();

private:
	bool sendPattern(const char* pattern, const char* operation);
	void logFailure(const char* operation, std::int32_t result);

	pros::Controller controller;
	std::uint32_t lastSensorUpdate = 0;
	std::uint32_t confirmationUntil = 0;
	std::uint32_t lastErrorLog = 0;
	bool sensorActive = false;
	bool sensorRumbling = false;
	bool hasLoggedError = false;
};

#endif
