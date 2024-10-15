#ifndef DOINKER_HPP
#define DOINKER_HPP

#include "main.h"

class Doinker {
public:
    pros::ADIDigitalOut DoinkerPiston;

    // constructor
    Doinker (int EXP_PORT, char CLP_PORT) : 
    DoinkerPiston(CLP_PORT, false)
    {}

    // control
    void doinkerDown() {
        DoinkerPiston.set_value(true);
    }

    void doinkerUp() {
        DoinkerPiston.set_value(false);
    }
};

#endif