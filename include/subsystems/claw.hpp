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
    void toggleArmed() { armed = !armed; }
    bool isOpen() { return currentState == State::OPEN; }
	void open() { armed = false; setState(State::OPEN); }
    void close() { armed = false; setState(State::CLOSED); }
    void update(ControllerRumble& rumble);
	void stop();

private:
    void setState(State state);
	pros::Motor motor;
    pros::Distance distSensor;
    State currentState = State::OPEN;
    bool armed = false;
};

#endif