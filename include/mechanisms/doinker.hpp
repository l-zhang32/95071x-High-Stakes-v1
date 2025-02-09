#ifndef DOINKER_HPP
#define DOINKER_HPP

#include "main.h"

class Doinker {
public:
    pros::ADIDigitalOut DoinkerPiston;
    bool down = false;

    // constructor
    Doinker (int EXP_PORT, char DNK_PORT) : 
    DoinkerPiston(DNK_PORT, false)
    {}

    // control
    void doinkerDown() {
        DoinkerPiston.set_value(true);
        down = true;
    }

    void doinkerUp() {
        DoinkerPiston.set_value(false);
        down = false;
    }

    void doinkerToggle() {
        if (down) doinkerUp();
        else doinkerDown();
    }
};

#endif