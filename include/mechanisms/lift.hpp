#ifndef LIFT_HPP
#define LIFT_HPP

#include "main.h"

class Lift {
public:
    double target = 0;
    bool reset = false;

    pros::Motor LFTMotor;
    pros::Rotation LFTRotation;
    // pros::Distance LFTOptical;
    // pros::Rotation LFTRRotation;

    // constructor
    Lift (int LFT_PORT, int LFTRot_PORT) : 
    LFTMotor(LFT_PORT, pros::v5::MotorGears::red, pros::v5::MotorEncoderUnits::counts), 
    LFTRotation(LFTRot_PORT)
    // , LFTOptical(LFTO_PORT)
    {
        LFTRotation.set_position(0);
        LFTRotation.set_reversed(true);
        LFTMotor.set_voltage_limit(20000);
        // LFTMotor.set_current_limit(2500);

        LFTRotation.set_data_rate(10);
    }

    // telemetry
    double getAvgTemp() {
        return LFTMotor.get_temperature();
    }

    int getMaxTemp() {
        return LFTMotor.get_temperature();
    }

    double getVelocity() {
        return LFTMotor.get_actual_velocity();
    }

    int getPosition() {
        return LFTRotation.get_position();
    }

    bool hasRing() {
        return false;
        // return LFTOptical.get_distance() < 10;
    }

    double connected() {
        return LFTMotor.get_position();
    }

    // control
    void moveVelocity(double velocity) {
        velocity = fmin(fmax(velocity, -100), 100);

        LFTMotor.move_velocity(velocity);
    }
    void moveVoltage(double voltage) {
        voltage = fmin(fmax(voltage, -20000), 20000);

        LFTMotor.move_voltage(voltage);
    }

    void stop() {
        moveVelocity(0);
    }

    void resetPosition(int pos = 0) {
        LFTRotation.set_position(pos);
    }

    void hold() {
        LFTMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
    }
    
    void coast() {
        LFTMotor.set_brake_mode(MOTOR_BRAKE_COAST);
    }
    
};

#endif