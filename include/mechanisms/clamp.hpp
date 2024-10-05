#ifndef CLAMP_HPP
#define CLAMP_HPP

#include "main.h"

class Clamp {
public:
    pros::ADIDigitalOut ClampPiston1;
    pros::ADIDigitalOut ClampPiston2;

    // constructor
    Clamp (int EXP_PORT, char CLP1_PORT, char CLP2_PORT) : 
    ClampPiston1(CLP1_PORT, false), ClampPiston2(CLP2_PORT, false)
    {}

    // control
    void clampDown() {
        ClampPiston1.set_value(true);
        ClampPiston2.set_value(true);
    }

    void clampUp() {
        ClampPiston1.set_value(false);
        ClampPiston2.set_value(false);
    }
};

#endif