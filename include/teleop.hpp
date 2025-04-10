#ifndef TELEOP_HPP
#define TELEOP_HPP

/**
 * Functions to be run during teleop
 * 
 * Includes functions for drivetrain movement and intake/kicker
 * 
 * Buttons:
 * 
*/

#include "setup.hpp"
#include "tasks.hpp"

bool R1Mode = false;
bool R2Mode = false;
bool L1Mode = false;
bool L2Mode = false;
bool AMode = false;
bool BMode = false;
bool XMode = false;
bool YMode = false;
bool DOWNMode = false;
bool RIGHTMode = false;
bool updateButtons() {
    R1Mode = controller.get_digital(DIGITAL_R1);
    R2Mode = controller.get_digital(DIGITAL_R2);
    L1Mode = controller.get_digital(DIGITAL_L1);
    L2Mode = controller.get_digital(DIGITAL_L2);
    AMode = controller.get_digital(DIGITAL_A);
    BMode = controller.get_digital(DIGITAL_B);
    XMode = controller.get_digital(DIGITAL_X);
	YMode = controller.get_digital(DIGITAL_Y);
	DOWNMode = controller.get_digital(DIGITAL_DOWN);
	RIGHTMode = controller.get_digital(DIGITAL_RIGHT);

	// if (R1Mode || R2Mode || L1Mode || L2Mode || XMode || BMode || fabs(controller.get_analog(ANALOG_LEFT_Y)) > 20 || fabs(controller.get_analog(ANALOG_RIGHT_X)) > 20) {
	// 	drive.odomPiston.set_value(true);
	// 	return true;
	// }
	return false;
}

bool clampUp = true;
void moveClamp() {
    if (!controller.get_digital(DIGITAL_L2) && controller.get_digital(DIGITAL_L1) && !L1Mode) {
        clamp.toggle();
        // clampUp = !clampUp;
        // if (clampUp) {
        //     clamp.clampUp();
        // } else {
        //     clamp.clampDown();
        // }
    }
}

// bool doinkerUp = true;
void moveDoinker() {
    if (controller.get_digital(DIGITAL_B) && !BMode) {
		doinker.doinkerToggle();
        
        // doinkerUp = !doinkerUp;
        // if (doinkerUp) {
        //     doinker.doinkerUp();
        // } else {
        //     doinker.doinkerDown();
        // }
    }
}

// bool tipperDown = true;
// void moveTipper() {
//     if (controller.get_digital(DIGITAL_Y) && !YMode) {
//         tipperDown = !tipperDown;
//         if (tipperDown) {
//             tipper.tipperDown();
//         } else {
//             tipper.tipperUp();
//         }
//     }
// }

double leftVelocity = 0;
double rightVelocity = 0;
double powerVelocity = 0;
double turnVelocity = 0;
bool holdDrive = false;
// https://www.desmos.com/calculator/8dizsra4fi
double driveCurve(double input, double k1 = 1, double k2 = 1) {
	// if (fabs(input) > 125) return 0;
	if (fabs(input) < 3) return 0;
	else if (fabs(input) < 80) return input/k1;
	else return (pow(M_E, -k2/10) + pow(M_E, (fabs(input)-127)/5) * (1-pow(M_E, -k2/10))) * input;
}

// void weightedDrive() {
// 	if (controller.get_digital_new_press(DIGITAL_DOWN)) holdDrive = !holdDrive;
// 	double powerMult = 1;
// 	double turnMult = 0.4;
// 	double radiusMult = 15;
// 	double power = (powerMult*controller.get_analog(ANALOG_LEFT_Y))/127*600;
// 	double radius = (radiusMult/controller.get_analog(ANALOG_RIGHT_X)*127);
// 	double turn = (turnMult*controller.get_analog(ANALOG_RIGHT_X))/127*600;
// 	// double radius = (radiusMult/(controller.get_analog(ANALOG_RIGHT_X)/127));
// 	// radius = 100;
// 	power = fmax(fabs(power) - 15, 0) * sign(power);
// 	turn = fmax(fabs(turn) - 5, 0) * sign(turn);
// 	if(fabs(turn)<5){
// 		leftVelocity = power;
// 		rightVelocity = power;
// 	} else if(fabs(power)<5){
// 		leftVelocity = turn;
// 		rightVelocity = -turn;
// 	} else {
// 		leftVelocity = power * (radius + DRIVE_WIDTH / 2) / radius;
// 		rightVelocity = power * (radius - DRIVE_WIDTH / 2) / radius;
// 	}
// 	if (holdDrive) drive.hold();
// 	else drive.coast();
// 	if (controller.get_digital(DIGITAL_B) && controller.get_digital(DIGITAL_Y)) drive.climb();
// 	drive.moveVelocityLeft(leftVelocity);
// 	drive.moveVelocityRight(rightVelocity);
// }
void moveDrive() {
	double power1 = controller.get_analog(ANALOG_LEFT_Y);
	// if (fabs(power1) > 125) power1 = 0;
	double turn2 = controller.get_analog(ANALOG_RIGHT_X);

	double power = driveCurve(power1, 1.35, 3.5);
	double turn = driveCurve(turn2, 1.35, 3.5);
	// if (fabs(power1) < 5) power1 = 0;
	// if (fabs(turn2) < 5) turn2 = 0;
	// double p = 1; // constants
	// double t = 7;
	// power1 = (pow(M_E, -p/10) + pow(M_E, (fabs(power1)-127)/10) * (1-pow(M_E, -p/10))) * power1; // just the pilons drive curves
	// turn2 = (pow(M_E, -t/10) + pow(M_E, (fabs(turn2)-127)/10) * (1-pow(M_E, -t/10))) * turn2; 

	// double turn = turn2;
	// double power = power1;

	leftVelocity = (1 * power + 0.75 * turn) * 600 / 127;
	rightVelocity = (1 * power - 0.75 * turn) * 600 / 127;

    double ratio = fmax(fabs(leftVelocity), fabs(rightVelocity))/600;
    if (ratio > 1) {
      leftVelocity /= ratio;
      rightVelocity /= ratio;
    }
  
	if (controller.get_digital(DIGITAL_X) && controller.get_digital(DIGITAL_A) && (!XMode || !AMode)) holdDrive = !holdDrive;
	if (holdDrive) drive.hold();
	else drive.coast();
	// if (controller.get_digital(DIGITAL_RIGHT)) {
	// 	move(1, movePID3, turnPID, 1000, 0, 0.1);
	// 	intake.setTarget(600);
	// 	pros::delay(750);
	// }

	// drive.moveVoltageLeft(leftVelocity*20);
	// drive.moveVoltageRight(rightVelocity*20);
	drive.moveVelocityLeft(leftVelocity);
	drive.moveVelocityRight(rightVelocity);
}

void moveTankDrive() {
	double powerLeft = controller.get_analog(ANALOG_LEFT_Y);
	double powerRight = controller.get_analog(ANALOG_RIGHT_Y);
	double p = 1; // constants
	powerLeft = (pow(M_E, -p/10) + pow(M_E, (fabs(powerLeft)-127)/10) * (1-pow(M_E, -p/10))) * powerLeft;
	powerRight = (pow(M_E, -p/10) + pow(M_E, (fabs(powerRight)-127)/10) * (1-pow(M_E, -p/10))) * powerRight; 
	drive.moveVelocityLeft(powerLeft * 600/127);
	drive.moveVelocityRight(powerRight * 600/127);
}

void moveIntake() {
	if (!controller.get_digital(DIGITAL_L2) && controller.get_digital(DIGITAL_R1) && !R1Mode) {
		if (intakeMode == 1) intakeMode = 0;
		else intakeMode = 1;
	} else if (!controller.get_digital(DIGITAL_L2) && controller.get_digital(DIGITAL_R2) && !R2Mode) {
		if (intakeMode == 2) intakeMode = 0;
		else intakeMode = 2;
	}

	if (controller.get_digital(DIGITAL_DOWN) && !DOWNMode) intake.intakeSort = !intake.intakeSort;
	if (controller.get_digital(DIGITAL_RIGHT) && !RIGHTMode) intake.intakePToggle();

	switch (intakeMode) {
		case 0:
			intake.setTarget(0);
			break;
		case 1:
			// if (intake.intakeSort) intake.setTarget(500, 600);
			// else intake.setTarget(600);
			intake.setTarget(600);
			break;
		case 2:
			intake.setTarget(-600);
			break;
	}
}

int liftcount = 0;
bool liftLoad2 = false;
void moveLift() {
	/*
	* 0- down
	* 1- load
	* 2- score
	* 3- tipper prime
	* 4- tipper
	*/
    if (controller.get_digital(DIGITAL_L2) && !L2Mode) {
		liftPID.resetID();
		if (liftMode == 0) liftMode = 1;
		else if (liftMode == 1) {
			liftMode = 2;
			intakeMode = 0;
		} else if (liftMode == 2) liftMode = 0;
		else if (liftMode == 3 || liftMode == 4) liftMode = 0;
		// liftMode = (liftMode + 1) % 3;
		// if (liftMode == 2) intakeMode = 0;
	}
    if (controller.get_digital(DIGITAL_Y) && !YMode) {
		liftPID.resetID();
		if (liftMode == 0) liftMode = 3;
		else if (liftMode == 1) {
			liftMode = 3;
			intakeMode = 0;
		} else if (liftMode == 2) liftMode = 4;
		else if (liftMode == 3) liftMode = 4;
		else if (liftMode == 4) liftMode = 0;
	}

	// if (intake.getIntakeDist() < 200) liftcount++;
	// else liftcount = 0;

	if (liftcount > 50 && intake.conveyorTarget == 0) liftLoad2 = true;
	else if (liftcount < 50) liftLoad2 = false;
	switch (liftMode) {
		case 0:
			lift.target = 500;
			lift.hold();
			// if ((lift.target-lift.getPosition()) < 500 && (lift.target-lift.getPosition()) > -10000) liftPID.maxLim = 4500;
			// else liftPID.maxLim = 12000;
			if ((lift.target-lift.getPosition()) < 500 && (lift.target-lift.getPosition()) > -10000) liftPID.maxLim = 20;
			else liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
		case 1:
			lift.target = 2300;
			lift.hold();
			if ((lift.target-lift.getPosition()) < 500 && (lift.target-lift.getPosition()) > -10000) liftPID.maxLim = 10;
			else liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
		case 2:
			lift.target = 16500;
			lift.hold();
			liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
		case 3:
			lift.target = 15500;
			lift.hold();
			if ((lift.target-lift.getPosition()) > -2500 && (lift.target-lift.getPosition()) < 10000) liftPID.maxLim = 10;
			else liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
		case 4:
			lift.target = 25000;
			lift.coast();
			liftPID.maxLim = 100;
			tipper.tipperUp();
			break;
	}
}

#endif