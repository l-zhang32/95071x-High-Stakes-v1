#ifndef SETUP_HPP
#define SETUP_HPP

#include "main.h"
#include "mechanisms/drivetrain.hpp"
#include "mechanisms/intake.hpp"
#include "mechanisms/lift.hpp"
#include "mechanisms/clamp.hpp"
#include "utilClasses/pid.hpp"
#include "utilClasses/pose.hpp"

#define M_PI 3.14159265358979323846  /* pi */
#define M_E 2.7182818284590452353602874713526624977572
// TICKS_INCH = 300ticks/motorRotation * 4motorRotations/3wheelRotation * 1wheelRotation/(3.25*M_PI)inches
#define TICKS_INCH 39.1766013765 // ticks/inch
#define RADIANS_DEGREE 0.01744444444 // radians/degree
double xPos = 0;
double yPos = 0;
int selectedAuton;

// ports
const int FL_PORT = 18; // drive
const int ML_PORT = 10;
const int BL_PORT = 19;
const int FR_PORT = 12;
const int MR_PORT = 1;
const int BR_PORT = 11;

const int INT_PORT = 17; // intake

const int LFTL_PORT = 9; // lift
const int LFTR_PORT = 4;
const int LFTLRot_PORT = 9;
const int LFTRRot_PORT = 4;

const int IMU_PORT = 20; // imu

const int EXP_PORT = 30; // 3 wire expander

const char CLP1_PORT = 'H'; // clamp
const char CLP2_PORT = 'F';


// controller
pros::Controller controller(CONTROLLER_MASTER);

// mechanisms
Drivetrain drive(FL_PORT, ML_PORT, BL_PORT, FR_PORT, MR_PORT, BR_PORT, IMU_PORT);
Intake intake(INT_PORT);
Lift lift(LFTL_PORT, LFTR_PORT, LFTLRot_PORT, LFTRRot_PORT);
Clamp clamp(EXP_PORT, CLP1_PORT, CLP2_PORT);

// pid
Pid movePID(0, 30, 0.001, 15, 2000, 600, 0);
Pid turnPID(0, 10, 0.05, 100, 1500, 600, 0);
Pid swervePID(0, 2.15, 0.000, 0.5, 10000, 600, 0);

#endif