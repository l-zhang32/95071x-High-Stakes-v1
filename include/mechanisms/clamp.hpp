#ifndef CLAMP_HPP
#define CLAMP_HPP

#include "main.h"

class Clamp {
public:
    pros::ADIDigitalOut ClampPiston;
    pros::Optical clampOptical;

    bool down = false;

    // constructor
    Clamp (int EXP_PORT, char CLP_PORT, int CLPO_PORT) : 
    ClampPiston(CLP_PORT, false), clampOptical(CLPO_PORT)
    {
        clampOptical.set_integration_time(10);
        clampOptical.set_led_pwm(100);
    }

    // control
    void clampDown() {
        down = true;
        ClampPiston.set_value(true);
    }
    void clampUp() {
        down = false;
        ClampPiston.set_value(false);
    }
    void toggle() {
        if (down) ClampPiston.set_value(false);
        else ClampPiston.set_value(true);
        down = !down;
    }

    int getProx() {
        return clampOptical.get_proximity();
    }
};

#endif