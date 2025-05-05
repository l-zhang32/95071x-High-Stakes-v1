#ifndef DRIVETRAIN_HPP
#define DRIVETRAIN_HPP

#include "main.h"

class Drivetrain {
public:
    pros::Motor FLMotor;
    pros::Motor MLMotor;
    pros::Motor BLMotor;
    pros::Motor FRMotor;
    pros::Motor MRMotor;
    pros::Motor BRMotor;

    double lastLPosition = 0;
    double lastRPosition = 0;
    double lastHeading = 0;
    double lastHOdom = 0;
    double lastVOdom = 0;

    bool updateX = false;
    double resetX = 0;
    bool updateY = false;
    double resetY = 0;
    bool updateH = false;
    double resetH = 0;

    pros::IMU imu1;
    pros::IMU imu2;

    pros::Rotation hOdom;
    pros::Rotation vOdom;
    
    pros::Distance dOdomR;
    pros::Distance dOdomL;

    // constructor
    Drivetrain (int FL_PORT, int ML_PORT, int BL_PORT, int FR_PORT, int MR_PORT, int BR_PORT, int IMU1_PORT, int IMU2_PORT, int HODOM_PORT, int VODOM_PORT, int DODOMR_PORT, int DODOML_PORT) : 
    FLMotor(FL_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    MLMotor(ML_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    BLMotor(BL_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    FRMotor(-FR_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    MRMotor(-MR_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    BRMotor(-BR_PORT, pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::counts), 
    imu1(IMU1_PORT),imu2(IMU2_PORT),
    hOdom(HODOM_PORT), vOdom(VODOM_PORT), dOdomR(DODOMR_PORT), dOdomL(DODOML_PORT)
    {
        FLMotor.set_voltage_limit(12000);
        FLMotor.set_current_limit(2500);
        MLMotor.set_voltage_limit(12000);
        MLMotor.set_current_limit(2500);
        BLMotor.set_voltage_limit(12000);
        BLMotor.set_current_limit(2500);
        FRMotor.set_voltage_limit(12000);
        FRMotor.set_current_limit(2500);
        MRMotor.set_voltage_limit(12000);
        MRMotor.set_current_limit(2500);
        BRMotor.set_voltage_limit(12000);
        BRMotor.set_current_limit(2500);
        hOdom.reset_position();
        vOdom.reset_position();
        hOdom.reverse();
        vOdom.reverse();

        imu1.set_data_rate(10);
        imu2.set_data_rate(10);
        hOdom.set_data_rate(10);
        vOdom.set_data_rate(10);
    }

    double sign(double input) {
        if (input == 0) return 0;
        return fabs(input) / input;
    }

    double modabs(double value, double mod) {
    return fmod(fmod(value, mod) + mod, mod);
    }

    // telemetry
    double getAvgTemp() {
        return (FLMotor.get_temperature() + MLMotor.get_temperature() + BLMotor.get_temperature() 
        + FRMotor.get_temperature() + MRMotor.get_temperature() + BRMotor.get_temperature()) / 6;
    }

    int getMaxTemp() {
        return fmax(FLMotor.get_temperature(), fmax(MLMotor.get_temperature(), fmax(BLMotor.get_temperature(), 
        fmax(FRMotor.get_temperature(), fmax(MRMotor.get_temperature(), BRMotor.get_temperature())))));
    }
    
    double getPositionLeft() {
        return (FLMotor.get_position() + MLMotor.get_position() + BLMotor.get_position()) / 3;
    }

    double getPositionRight() {
        return (FRMotor.get_position() + MRMotor.get_position() + BRMotor.get_position()) / 3;
    }

    // gets distance sensor reading in mm
    double getDistanceR() {
        return (double)(dOdomR.get_distance()-34);
    }
    double getDistanceL() {
        return (double)(dOdomL.get_distance()-34);
    }

    int getVelocityLeft() {
        return (FLMotor.get_actual_velocity() + MLMotor.get_actual_velocity() + BLMotor.get_actual_velocity()) / 3;
    }

    int getVelocityRight() {
        return (FRMotor.get_actual_velocity() + MRMotor.get_actual_velocity() + BRMotor.get_actual_velocity()) / 3;
    }

    double getPositionH() {
        double pos = hOdom.get_position() - lastHOdom;
        lastHOdom = hOdom.get_position();
        return pos / 100;
    }

    double getPositionV() {
        double pos = vOdom.get_position() - lastVOdom;
        lastVOdom = vOdom.get_position();
        return pos / 100;
    }
    double getHeading() {
        double difference;
        if (modabs(imu1.get_heading() - imu2.get_heading(), 360) < 180) difference = modabs(imu1.get_heading() - imu2.get_heading(), 360);
        else difference = modabs(imu1.get_heading() - imu2.get_heading(), 360)-360;
        return modabs(imu2.get_heading() + difference/2, 360);

        // return imu2.get_heading();
    }

    std::unordered_map<std::string, bool> getDTDisconnects() {
        return {
            {"FL", !(FLMotor.get_flags() & pros::E_MOTOR_FLAGS_ZERO_POSITION)},
            {"ML", !(MLMotor.get_flags() & pros::E_MOTOR_FLAGS_ZERO_POSITION)},
            {"BL", !(BLMotor.get_flags() & pros::E_MOTOR_FLAGS_ZERO_POSITION)},
            {"FR", !(FRMotor.get_flags() & pros::E_MOTOR_FLAGS_ZERO_POSITION)},
            {"MR", !(MRMotor.get_flags() & pros::E_MOTOR_FLAGS_ZERO_POSITION)},
            {"BR", !(BRMotor.get_flags() & pros::E_MOTOR_FLAGS_ZERO_POSITION)}
        };
    }

    void resetPosition() {
        FLMotor.tare_position();
        MLMotor.tare_position();
        BLMotor.tare_position();
        FRMotor.tare_position();
        MRMotor.tare_position();
        BRMotor.tare_position();
        hOdom.reset_position();
    }

    void callibrateIMU() {
        imu1.reset(false);
        imu2.reset(true);
        pros::delay(500);
    }

    // control
    // moves the left motors using velocity
    void moveVelocityLeft(double velocity) {
        velocity = fmin(fmax(velocity, -600), 600); // limits velocity to max/min

        FLMotor.move_velocity(-velocity);
        MLMotor.move_velocity(-velocity);
        BLMotor.move_velocity(-velocity);
    }

    // moves the right motors using velocity
    void moveVelocityRight(double velocity) {
        velocity = fmin(fmax(velocity, -600), 600); // limits velocity to max/min

        FRMotor.move_velocity(-velocity);
        MRMotor.move_velocity(-velocity);
        BRMotor.move_velocity(-velocity);
    }

    void moveVoltageLeft(int voltage) {
        voltage = fmin(fmax(voltage, -12000), 12000); // limits voltage to max/min
        // voltage += 1200*sign(voltage);

        FLMotor.move_voltage(-voltage);
        MLMotor.move_voltage(-voltage);
        BLMotor.move_voltage(-voltage);
    }

    void moveVoltageRight(int voltage) {
        voltage = fmin(fmax(voltage, -12000), 12000); // limits voltage to max/min
        // voltage += 1200*sign(voltage);

        FRMotor.move_voltage(-voltage);
        MRMotor.move_voltage(-voltage);
        BRMotor.move_voltage(-voltage);
    }

    void moveRelativeLeft(int ticks, double velocity) {
        velocity = fmin(fmax(velocity, -600), 600); // limits velocity to max/min

        FLMotor.move_relative(-ticks, velocity);
        MLMotor.move_relative(-ticks, velocity);
        BLMotor.move_relative(-ticks, velocity);
    }

    void moveRelativeRight(int ticks, double velocity) {
        velocity = fmin(fmax(velocity, -600), 600); // limits velocity to max/min

        FRMotor.move_relative(-ticks, velocity);
        MRMotor.move_relative(-ticks, velocity);
        BRMotor.move_relative(-ticks, velocity);
    }

    void setHeading(double heading) {
        imu1.set_heading(heading);
        imu2.set_heading(heading);
    }
    
    void stop() {
        moveVoltageLeft(0);
        moveVoltageRight(0);
    }

    void hold() {
        FLMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
        MLMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
        BLMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
        FRMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
        MRMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
        BRMotor.set_brake_mode(MOTOR_BRAKE_HOLD);
    }
    
    void coast() {
        FLMotor.set_brake_mode(MOTOR_BRAKE_COAST);
        MLMotor.set_brake_mode(MOTOR_BRAKE_COAST);
        BLMotor.set_brake_mode(MOTOR_BRAKE_COAST);
        FRMotor.set_brake_mode(MOTOR_BRAKE_COAST);
        MRMotor.set_brake_mode(MOTOR_BRAKE_COAST);
        BRMotor.set_brake_mode(MOTOR_BRAKE_COAST);
    }

};

#endif