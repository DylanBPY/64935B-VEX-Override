#ifndef CLAW_HPP
#define CLAW_HPP

#include "api.h"
#include "subsystems/controller_rumble.hpp"

class Claw {
enum class State {
    OPEN,
    CLOSED,
};

public:
	Claw();
    void initialize();
	void setArmed(bool isArmed) { armed = isArmed; }
    bool isOpen() { return currentState == State::OPEN; }
	void open() { setState(State::OPEN); }
    void close() { setState(State::CLOSED); }
    void update(ControllerRumble& rumble);
	void stop();

private:
    void setState(State state);
	pros::Motor motor;
    pros::Distance distSensor;
    State currentState;
    bool armed;
};

#endif