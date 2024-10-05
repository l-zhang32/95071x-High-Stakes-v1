#ifndef CLAMP_HPP
#define CLAMP_HPP

#include "main.h"

class Clamp {
public:
    pros::ADIDigitalOut ClampPiston;

    // constructor
    Clamp (int EXP_PORT, char CLP_PORT) : 
    ClampPiston(CLP_PORT, false)
    {}

    // control
    void clampDown() {
        ClampPiston.set_value(true);
    }

    void clampUp() {
        ClampPiston.set_value(false);
    }
};

#endif