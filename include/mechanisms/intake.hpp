#ifndef INTAKE_HPP
#define INTAKE_HPP

#include "main.h"

class Intake {
public:
    pros::Motor INTMotor;
    pros::Motor INTFMotor;
    pros::Optical INTOpt;
    pros::ADIDigitalOut INTPiston;

    double target = 0;
    bool intakeSort = true;
    int intakeSortMode = 0;
    bool antiStall = true;

    // constructor
    Intake (int INT_PORT, int INTF_PORT, int INTO_PORT, int INTP_PORT) : 
    INTMotor(-INT_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    INTFMotor(INTF_PORT, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::counts), 
    INTOpt(INTO_PORT), INTPiston(INTP_PORT, false)
    {
        INTOpt.set_led_pwm(100);
        INTMotor.set_voltage_limit(12000);
        INTMotor.set_current_limit(2500);
        // INTMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
    }

    // telemetry

    double getTemperature() {
        return INTMotor.get_temperature();
    }

    int getVelocity() {
        return INTMotor.get_actual_velocity();
    }
    double getColor() {
        return INTOpt.get_hue();
    }

    // bool stalled() {
    //     return fabs(INTMotor.get_actual_velocity()) < 20;
    // }

    // control
    void moveVelocity(double velocity) {
        velocity = fmin(fmax(velocity, -600), 600);

        INTMotor.move_velocity(velocity);
        INTFMotor.move_velocity(velocity/3);
    }
    void moveVoltage(double voltage) {
        voltage = fmin(fmax(voltage, -12000), 12000);

        INTMotor.move_voltage(voltage);
        INTFMotor.move_voltage(voltage);
    }
    void intakeUp() {
        INTPiston.set_value(true);
    }
    void intakeDown() {
        INTPiston.set_value(false);
    }

    void hold() {
        INTMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
        INTFMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
    }
    void coast() {
        INTMotor.set_brake_mode(MOTOR_BRAKE_COAST);
        INTFMotor.set_brake_mode(MOTOR_BRAKE_COAST);
    }

    // void updateVelocity() {
    //     velocity += sign(target - velocity) * fmin(60, fabs(target - velocity));
    // }

    // void updateVelocity(double t) {
    //     velocity += sign(t - velocity) * fmin(60, fabs(t - velocity));
    // }
    
};

#endif