#ifndef INTAKE_HPP
#define INTAKE_HPP

#include "main.h"

class Intake {
public:
    pros::Motor INTMotor;

    double target = 0;

    // constructor
    Intake (int INT_PORT) : 
    INTMotor(-INT_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts)
    {
        INTMotor.set_voltage_limit(12000);
        INTMotor.set_current_limit(2500);
    }

    // telemetry

    double getTemperature() {
        return INTMotor.get_temperature();
    }

    int getVelocity() {
        return INTMotor.get_actual_velocity();
    }

    // bool stalled() {
    //     return fabs(INTMotor.get_actual_velocity()) < 20;
    // }

    // control
    void moveVelocity(double velocity) {
        velocity = fmin(fmax(velocity, -600), 500);

        INTMotor.move_velocity(velocity);
    }

    // void updateVelocity() {
    //     velocity += sign(target - velocity) * fmin(60, fabs(target - velocity));
    // }

    // void updateVelocity(double t) {
    //     velocity += sign(t - velocity) * fmin(60, fabs(t - velocity));
    // }
    
};

#endif