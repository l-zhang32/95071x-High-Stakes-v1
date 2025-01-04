#ifndef SETUP_HPP
#define SETUP_HPP

#include "main.h"
#include "mechanisms/drivetrain.hpp"
#include "mechanisms/intake.hpp"
#include "mechanisms/lift.hpp"
#include "mechanisms/clamp.hpp"
#include "mechanisms/doinker.hpp"
#include "mechanisms/tipper.hpp"
#include "utilClasses/pid.hpp"
#include "utilClasses/pose.hpp"

#define M_PI 3.14159265358979323846  /* pi */
#define M_E 2.7182818284590452353602874713526624977572
// TICKS_INCH = 300ticks/motorRotation * 4motorRotations/3wheelRotation * 1wheelRotation/(3.25*M_PI)inches
#define TICKS_INCH 39.1766013765 // ticks/inch
#define RADIANS_DEGREE 0.01744444444 // radians/degree
#define DRIVE_WIDTH 12
double xPos = 0;
double yPos = 0;
int selectedAlliance = 0;
int selectedAuton = 0;

int intakeMode = 0;
int liftMode = 0;

// ports
const int FL_PORT = 1; // drive
const int ML_PORT = 2;
const int BL_PORT = 3;
const int FR_PORT = 8;
const int MR_PORT = 9;
const int BR_PORT = 10;
const int VODOM_PORT = 19;
const int HODOM_PORT = 18;

const int INT_PORT = 7; // intake
const int INTF_PORT = 6;
const int INTO_PORT = 30;
const char INTP_PORT = 'F';
const char INTE_PORT = 'H';

const int LFT_PORT = 4; // lift
const int LFTRot_PORT = 5;
const int LFTO_PORT = 30;
// const int LFTRRot_PORT = 6;

const int IMU_PORT = 30; // imu

const int EXP_PORT = 30; // 3 wire expander

const char CLP_PORT = 'A'; // clamp

const char DNK_PORT = 'G'; // doinker

const char TIP_PORT = 'E'; // tipper


// controller
pros::Controller controller(CONTROLLER_MASTER);

// mechanisms
Drivetrain drive(FL_PORT, ML_PORT, BL_PORT, FR_PORT, MR_PORT, BR_PORT, IMU_PORT, VODOM_PORT, HODOM_PORT);
Intake intake(INT_PORT, INTF_PORT, INTO_PORT, INTP_PORT, INTE_PORT);
Lift lift(LFT_PORT, LFTRot_PORT, LFTO_PORT);
Clamp clamp(EXP_PORT, CLP_PORT);
Doinker doinker(EXP_PORT, DNK_PORT);
Tipper tipper(EXP_PORT, TIP_PORT);

// pid
Pid liftPID(0, 1.5, 0, 10, 100000, 2000, 12000, 0);
Pid movePID(0, 30, 0.001, 15, 2000, 6, 0, 0);
Pid movePID2(0, 30, 0.001, 15, 2000, 6, 0, 0);; // with mogo
// Pid turnPID(0, 17.5, 0.8, 300, 200, 600, 0, 10);
Pid turnPID(0, 20, 1, 200, 200, 5, 0, 0);
Pid turnPID2(0, 15, 0.75, 150, 300,7.5, 0, 0); // with mogo
Pid swervePID(0, 2.15, 0.000, 0.5, 10000, 600, 0, 99999999);

#endif