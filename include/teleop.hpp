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
bool updateButtons() {
    R1Mode = controller.get_digital(DIGITAL_R1);
    R2Mode = controller.get_digital(DIGITAL_R2);
    L1Mode = controller.get_digital(DIGITAL_L1);
    L2Mode = controller.get_digital(DIGITAL_L2);
    AMode = controller.get_digital(DIGITAL_A);
    BMode = controller.get_digital(DIGITAL_B);
    XMode = controller.get_digital(DIGITAL_X);
	YMode = controller.get_digital(DIGITAL_Y);

	// if (R1Mode || R2Mode || L1Mode || L2Mode || XMode || BMode || fabs(controller.get_analog(ANALOG_LEFT_Y)) > 20 || fabs(controller.get_analog(ANALOG_RIGHT_X)) > 20) {
	// 	drive.odomPiston.set_value(true);
	// 	return true;
	// }
	return false;
}

bool clampUp = true;
void moveClamp() {
    if (controller.get_digital(DIGITAL_L1) && !L1Mode) {
        
        clampUp = !clampUp;
        if (clampUp) {
            clamp.clampUp();
        } else {
            clamp.clampDown();
        }
    }
}

bool doinkerUp = true;
void moveDoinker() {
    if (controller.get_digital(DIGITAL_B) && !BMode) {
        
        doinkerUp = !doinkerUp;
        if (doinkerUp) {
            doinker.doinkerUp();
        } else {
            doinker.doinkerDown();
        }
    }
}

double leftVelocity = 0;
double rightVelocity = 0;
double powerVelocity = 0;
double turnVelocity = 0;
bool holdDrive = false;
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
	double turn2 = controller.get_analog(ANALOG_RIGHT_X);

	power1 = fmax(fabs(power1) - 10, 0) * sign(power1);
	turn2 = fmax(fabs(turn2) - 5, 0) * sign(turn2);
	double p = 1; // constants
	double t = 7;
	power1 = (pow(M_E, -p/10) + pow(M_E, (fabs(power1)-127)/10) * (1-pow(M_E, -p/10))) * power1; // just the pilons drive curves
	turn2 = (pow(M_E, -t/10) + pow(M_E, (fabs(turn2)-127)/10) * (1-pow(M_E, -t/10))) * turn2; 

	double turn = turn2;
	double power = power1;

	leftVelocity = (1 * power1 + 0.75 * turn2) * 600 / 127;
	rightVelocity = (1 * power1 - 0.75 * turn2) * 600 / 127;
  
	if (controller.get_digital(DIGITAL_X) && controller.get_digital(DIGITAL_A) && (!XMode || !AMode)) holdDrive = !holdDrive;
	if (holdDrive) drive.hold();
	else drive.coast();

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

/**
 * Intake Function
 * 
 * Controls intake and kicker. Kicker only moves when intake moves backward
 * 
 * More basic controls for now, due to there being no sensors to detect things
 * 
 * Uses modes to determine acceleration
 * 
 * intakeMode:
 * 0 - stop
 * 1 - intake 600rpm
 * 2 - outake 600rpm
*/

void moveIntake() {
	if (controller.get_digital(DIGITAL_R1) && !R1Mode) {
		if (intakeMode == 1) intakeMode = 0;
		else intakeMode = 1;
	} else if (controller.get_digital(DIGITAL_R2) && !R2Mode) {
		if (intakeMode == 2) intakeMode = 0;
		else intakeMode = 2;
	}

	if (controller.get_digital(DIGITAL_Y) && !YMode) intake.intakeSort = !intake.intakeSort;

	switch (intakeMode) {
		case 0:
			intake.target = 0;
			// intake.moveVelocity(0);
			break;
		case 1:
			// if (intakeSort && (liftMode == 0 || liftMode == 2)) {
			// 	// if (selectedAlliance == 0 && (intake.getColor() > 210 && intake.getColor() < 240)) intake.moveVelocity(0);
			// 	// else if (selectedAlliance == 1 && (intake.getColor() > 0 && intake.getColor() < 30))  intake.moveVelocity(0);

			// 	if (selectedAlliance == 0) {
			// 		if (intake.getColor() > 210 && intake.getColor() < 240) intake.eject();
			// 		else if (intake.getColor() > 0 && intake.getColor() < 30) intake.notEject();
			// 	}
			// 	if (selectedAlliance == 1) {
			// 		if (intake.getColor() > 0 && intake.getColor() < 30) intake.eject();
			// 		else if (intake.getColor() > 210 && intake.getColor() < 240) intake.notEject();
			// 	}
			// } else {
			// 	intake.notEject();
			// }
			intake.target = 500;
			// intake.moveVelocity(500);
			break;
		case 2:
			intake.target = -600;
			// intake.notEject();
			// intake.moveVelocity(-600);
			break;
	}
}

void moveLift() {
    // if (controller.get_digital(DIGITAL_L2) && !L2Mode) {
	// 	if (liftMode == 1) liftMode = 2;
	// 	else if (liftMode == 2) liftMode = 0;
	// 	else liftMode = 1;
	// }

	// switch (liftMode) {
	// 	case 0:
	// 		lift.moveVelocity(0);
	// 		break;
	// 	case 1:
	// 		lift.moveVelocity(200);
	// 		lift.hold();
	// 		break;
	// 	case 2:
	// 		lift.moveVelocity(-100);
	// 		lift.coast();
	// 		break;
	// }
    if (controller.get_digital(DIGITAL_L2) && !L2Mode) {
		liftMode = (liftMode + 1) % 3;
		if (liftMode == 2) intakeMode = 0;
		// if (liftMode == 1) liftMode = 2;
		// else if (liftMode == 2) liftMode = 0;
		// // else if (liftMode == 3) liftMode = 0;
		// else liftMode = 1;
	}

	switch (liftMode) {
		case 0:
			lift.target = 250;
			lift.coast();
			break;
		case 1:
			lift.target = 10250;
			lift.hold();
			break;
		case 2:
			// lift.target = 67000;
			lift.target = 75000;
			lift.coast();
			break;
		// case 3:
		// 	lift.target = 75000;
		// 	lift.coast();
		// 	break;
	}
}

#endif