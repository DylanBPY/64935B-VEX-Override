#include "subsystems/controller_rumble.hpp"
#include <iostream>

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
        std::cout << "ERROR: controller rumble returned zero status code in continuous()\n";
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
        std::cout << "ERROR: controller rumble returned zero status code in stopContinuous()\n";
    }
}

void ControllerRumble::shortRumble() {
	sendPattern(".");
}

void ControllerRumble::longRumble() {
	sendPattern("-");
}

void ControllerRumble::sendPattern(const char* pattern) {
	const std::int32_t result = controller.rumble(pattern);
	if (result == 1) {
		continuousActive = false;
	} else {
        std::cout << "ERROR: controller rumble returned zero status code in sendPattern()\n";
    }
}
