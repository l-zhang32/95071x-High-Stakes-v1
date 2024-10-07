#ifndef LIFT_HPP
#define LIFT_HPP

#include "main.h"

class Lift {
public:
    double target = 0;

    pros::Motor LFTLMotor;
    pros::Motor LFTRMotor;
    pros::Rotation LFTLRotation;
    pros::Rotation LFTRRotation;

    // constructor
    Lift (int LFTL_PORT, int LFTR_PORT, int LFTLRot_PORT, int LFTRRot_PORT) : 
    LFTLMotor(LFTL_PORT, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::counts), 
    LFTRMotor(-LFTR_PORT, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::counts), 
    LFTLRotation(LFTLRot_PORT), 
    LFTRRotation(LFTRRot_PORT)
    {
        LFTLRotation.set_position(0);
        LFTRRotation.set_position(0);
        LFTLRotation.set_reversed(true);
        // INTMotor.set_voltage_limit(600);
    }

    // telemetry
    double getAvgTemp() {
        return (LFTLMotor.get_temperature()+LFTRMotor.get_temperature())/2;
    }

    int getMaxTemp() {
        return fmax(LFTLMotor.get_temperature(), LFTRMotor.get_temperature());
    }

    int getVelocity() {
        return (LFTLMotor.get_actual_velocity()+LFTRMotor.get_actual_velocity())/2;
    }

    int getPosition() {
        return (LFTLRotation.get_position()+LFTRRotation.get_position())/2;
    }

    // control
    void moveVelocity(double velocity) {
        velocity = fmin(fmax(velocity, -200), 200);

        LFTLMotor.move_velocity(velocity);
        LFTRMotor.move_velocity(velocity);
    }

    void stop() {
        moveVelocity(0);
    }

    void hold() {
        LFTLMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
        LFTRMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
    }
    
    void coast() {
        LFTLMotor.set_brake_mode(MOTOR_BRAKE_COAST);
        LFTRMotor.set_brake_mode(MOTOR_BRAKE_COAST);
    }
    
};

#endif