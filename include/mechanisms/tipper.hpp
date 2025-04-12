#ifndef TIPPER_HPP
#define TIPPER_HPP

#include "main.h"

class Tipper {
public:
    pros::ADIDigitalOut TipperPiston;

    // constructor
    Tipper (int EXP_PORT, char TIP_PORT) : 
    TipperPiston(TIP_PORT, false)
    {}

    // control
    void tipperUp() {
        // TipperPiston.set_value(true);
    }

    void tipperDown() {
        TipperPiston.set_value(false);
    }
};

#endif