#ifndef INTAKE_HPP
#define INTAKE_HPP

#include "main.h"

class Intake {
public:
    pros::Motor INTMotor;
    pros::Motor INTFMotor;
    pros::Optical INTOpt;
    pros::Distance INTDist;
    pros::ADIDigitalOut INTPiston;

    double conveyorTarget = 0;
    double floatingTarget = 0;
    bool intakeSort = true;
    int intakeSortMode = 0;
    bool sortRed;
    bool sortBlue;
    bool antiStall = true;
    bool down = true;

    // constructor
    Intake (int INT_PORT, int INTF_PORT, int INTO_PORT, int INTD_PORT, int INTP_PORT) : 
    INTMotor(-INT_PORT, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::counts), 
    INTFMotor(INTF_PORT, pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::counts), 
    INTOpt(INTO_PORT), INTDist(INTD_PORT), INTPiston(INTP_PORT, false)
    {
        INTOpt.set_led_pwm(100);
        INTOpt.set_integration_time(10);
        // INTMotor.set_voltage_limit(12000);
        // INTMotor.set_current_limit(2500);
        INTFMotor.set_brake_mode(MOTOR_BRAKE_HOLD);

    }

    // telemetry
    double getTemperature() {
        return INTMotor.get_temperature();
    }

    double getVelocity() {
        return INTMotor.get_actual_velocity();
    }
    double getColor() {
        return INTOpt.get_hue();
    }
    int getIntakeDist() {
        return INTDist.get_distance();
    }

    // control
    void moveVelocity(double velocity) {
        velocity = fmin(fmax(velocity, -600), 600);

        INTMotor.move_velocity(velocity/3);
        INTFMotor.move_velocity(velocity/3);
    }
    void moveVoltage(double voltage) {
        voltage = fmin(fmax(voltage, -12000), 12000);

        INTMotor.move_voltage(voltage);
        INTFMotor.move_voltage(voltage);
    }
    void moveVelocity(double cVelocity, double fVelocity) {
        cVelocity = fmin(fmax(cVelocity, -200), 200);
        fVelocity = fmin(fmax(fVelocity, -200), 200);

        INTMotor.move_velocity(cVelocity);
        INTFMotor.move_velocity(fVelocity/3);
    }
    void moveVoltage(double cVoltage, double fVoltage) {
        cVoltage = fmin(fmax(cVoltage, -12000), 12000);
        fVoltage = fmin(fmax(fVoltage, -12000), 12000);

        INTMotor.move_voltage(cVoltage);
        INTFMotor.move_voltage(fVoltage);
    }

    void setTarget(double target) {
        conveyorTarget = target;
        floatingTarget = target;
    }
    // conveyor, floating
    void setTarget(double cTarget, double fTarget) {
        conveyorTarget = cTarget;
        floatingTarget = fTarget;
    }

    void intakeUp() {
        down = false;
        INTPiston.set_value(true);
    }
    void intakeDown() {
        down = true;
        INTPiston.set_value(false);
    }
    void intakePToggle() {
        if (down) INTPiston.set_value(true);
        else INTPiston.set_value(false);
        down = !down;
    }

    void hold() {
        INTMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
        // INTFMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
    }
    void coast() {
        INTMotor.set_brake_mode(MOTOR_BRAKE_COAST);
        // INTFMotor.set_brake_mode(MOTOR_BRAKE_COAST);
    }
    
};

#endif