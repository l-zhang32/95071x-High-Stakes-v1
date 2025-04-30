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
#define INCH_MM 0.0393701 // inch/mm
#define RADIANS_DEGREE 0.01744444444 // radians/degree
#define DRIVE_WIDTH 12
#define K_FRICTION 0.5
// #define TILE 23.41666
#define TILE 24.0
double xPos = 0;
double yPos = 0;
int selectedAlliance = 0;
int selectedAuton = 0;

long long timer = 0;

int intakeMode = 0;
int liftMode = 0;

/* const int FL_PORT = 13; // drive
const int ML_PORT = 4;
const int BL_PORT = 30;
const int FR_PORT = 11;
const int MR_PORT = 19;
const int BR_PORT = 30; */

// New Bot Drive Ports
const int FL_PORT = 19;
const int ML_PORT = 16;
const int BL_PORT = 18;
const int FR_PORT = 7;
const int MR_PORT = 8;
const int BR_PORT = 10;


const int VODOM_PORT = 3;
const int HODOM_PORT = 5;
const int DODOMR_PORT = 30;
const int DODOML_PORT = 30;

const int INTC_PORT = 17; // intake
const int INTF_PORT = 15;
const int INTO_PORT = 13;
const int INTD_PORT = 12;
const char INTP_PORT = 'D';

const int LFT_PORT = 6; // lift
const int LFTRot_PORT = 14;
// const int LFTO_PORT = 30;

const int IMU1_PORT = 20; // imu
const int IMU2_PORT = 4;

const int EXP_PORT = 30; // 3 wire expander

const int CLPO_PORT = 2;
const char CLP_PORT = 'B'; // clamp

const char DNKL_PORT = 'C'; // doinker
const char DNKR_PORT = 'E';

const char TIP_PORT = 'A'; // tipper


// controller
pros::Controller controller(CONTROLLER_MASTER);

// mechanisms
Drivetrain drive(FL_PORT, ML_PORT, BL_PORT, FR_PORT, MR_PORT, BR_PORT, IMU1_PORT, IMU2_PORT, HODOM_PORT, VODOM_PORT, DODOMR_PORT, DODOML_PORT);
Intake intake(INTC_PORT, INTF_PORT, INTO_PORT, INTD_PORT, INTP_PORT);
Lift lift(LFT_PORT, LFTRot_PORT);
Clamp clamp(EXP_PORT, CLP_PORT, CLPO_PORT);
Doinker doinkerLeft(EXP_PORT, DNKL_PORT);
Doinker doinkerRight(EXP_PORT, DNKR_PORT);
Tipper tipper(EXP_PORT, TIP_PORT);

// pid
Pid noPID(0, 0, 0, 0, 0, 0, 0, 0);
// Pid liftPID(0, 1, 0.05, 5, 20000, 5000, 8000, 0);
// Pid liftPID(0, 1.5, 0.05, 7.5, 15000, 1000, 12000, 0);
// Pid liftPID(0, 0.0075, 0.00005, 0.004, 9000, 1000, 100, 0);
Pid liftPID(0, 0.006, 0.000005, 0.006, 9000, 1000, 100, 0);
Pid movePID(0, 45, 0.75, 750, 150, 7.5, 0, 0);
Pid movePID2(0, 40, 0.5, 750, 150, 7.5, 0, 0); // with mogo
Pid movePID3(0, 60, 0.25, 100, 400, 7.5, 0, 0); // for alliance stake
Pid turnPID(0, 23.5, 1.25, 225, 150, 10, 0, 0);
// Pid turnPID(0, 40, 1, 5, 1000, 15, 12000, 0);
Pid turnPID2(0, 20, 1, 200, 150, 7.5, 12000, 0); // with mogo
Pid swervePID(0, 2.15, 0.000, 0.5, 10000, 600, 0, 0);

#endif