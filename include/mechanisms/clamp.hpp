#ifndef CLAMP_HPP
#define CLAMP_HPP

#include "main.h"

class Clamp {
public:
    pros::ADIDigitalOut ClampPiston;

    bool down = false;

    // constructor
    Clamp (int EXP_PORT, char CLP_PORT) : 
    ClampPiston(CLP_PORT, false)
    {}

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
};

#endif