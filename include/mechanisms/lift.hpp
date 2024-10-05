#ifndef LIFT_HPP
#define LIFT_HPP

#include "main.h"

class Lift {
public:
    pros::Motor LFTLMotor;
    pros::Motor LFTRMotor;
    pros::Rotation LFTLRotation;
    pros::Rotation LFTRRotation;

    // constructor
    Lift (int LFTL_PORT, int LFTR_PORT, int LFTLRot_PORT, int LFTRRot_PORT) : 
    LFTLMotor(LFTL_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    LFTRMotor(-LFTR_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    LFTLRotation(LFTLRot_PORT), 
    LFTRRotation(LFTRRot_PORT)
    {
        // INTMotor.set_voltage_limit(600);
    }

    // telemetry

    double getTemperature() {
        return (LFTLMotor.get_temperature()+LFTRMotor.get_temperature())/2;
    }

    int getVelocity() {
        return (LFTLMotor.get_actual_velocity()+LFTRMotor.get_actual_velocity())/2;
    }

    int getPosition() {
        return (LFTLRotation.get_angle()-LFTRRotation.get_position())/2;
    }

    // control
    void moveVelocity(double velocity) {
        velocity = fmin(fmax(velocity, -600), 600);

        LFTLMotor.move_velocity(velocity);
        LFTRMotor.move_velocity(velocity);
    }
    
};

#endif