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

std::unordered_map<std::string, bool> getDisconnects() {
	std::unordered_map<std::string, bool> disconnects = drive.getDTDisconnects();
	disconnects["LFT"] = lift.connected();

	return disconnects;
}

double getDisconnectsDouble() {
	return lift.connected();
}

bool clampUp = true;
void moveClamp() {
    if (!controller.get_digital(DIGITAL_L2) && controller.get_digital(DIGITAL_L1) && !L1Mode) {
        clamp.toggle();
		if (clamp.down) {
			rumbleQueue.push("-");
		} else {
			rumbleQueue.push(".");
		}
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
		doinkerRight.doinkerToggle();
    }
    if (controller.get_digital(DIGITAL_DOWN) && !DOWNMode) {
		doinkerLeft.doinkerToggle();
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
	// double power2 = controller.get_analog(ANALOG_RIGHT_Y);

	double power = driveCurve(power1, 1.35, 3.5);
	double turn = driveCurve(turn2, 1.35, 3.5);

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

	if (controller.get_digital(DIGITAL_RIGHT) && !RIGHTMode) {
		intake.intakeSort = !intake.intakeSort;
		if (!intake.intakeSort) {
			rumbleQueue.push("-");
		} else {
			rumbleQueue.push(".");
		}
	}

	if (!intake.intakeSort && (timer % 2000 == 0)) {
		rumbleQueue.push("-");
	}
	// if (controller.get_digital(DIGITAL_RIGHT) && !RIGHTMode) intake.intakePToggle();

	switch (intakeMode) {
		case 0:
			intake.setTarget(0);
			break;
		case 1:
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
		else if (liftMode > 4) liftMode = 0;
		else liftMode = 0;

		// print_task.suspend();
		// controller.print(0, 0, "%d                           ", getDisconnectsDouble());
		// pros::delay(2000);
		// print_task.resume();

	}
    if (controller.get_digital(DIGITAL_Y) && !YMode && !controller.get_digital(DIGITAL_L2)) {
		liftPID.resetID();
		if (liftMode == 0) liftMode = 3;
		else if (liftMode == 1) {
			liftMode = 3;
			intakeMode = 0;
		} else if (liftMode == 2) liftMode = 4;
		else if (liftMode == 3) liftMode = 4;
		else if (liftMode == 4) liftMode = 0;
		else if (liftMode > 4) liftMode = 4;
		else liftMode = 0;
	}
    if (controller.get_digital(DIGITAL_Y) && !YMode && controller.get_digital(DIGITAL_L2)) {
		liftPID.resetID();
		if (liftMode == 0 || liftMode == 1 || liftMode == 3 || liftMode == 4) liftMode = 6;
		else if (liftMode == 2) liftMode = 6;
		else if (liftMode == 6) liftMode = 7;
		else if (liftMode == 7) liftMode = 8;
		else if (liftMode == 8) liftMode = 9;
		else liftMode == 0;
	}

	// if (intake.getIntakeDist() < 200) liftcount++;
	// else liftcount = 0;

	// if (liftcount > 50 && intake.conveyorTarget == 0) liftLoad2 = true;
	// else if (liftcount < 50) liftLoad2 = false;
	switch (liftMode) {
		case 0:
			lift.target = 500;
			lift.hold();
			intake.antiStallMode = 0;
			intake.intakeDown();
			if (lift.getPosition() > 16750) liftPID.maxLim = 50;
			else liftPID.maxLim = 100;
			// liftPID.maxLim = 100;
			if (lift.getPosition() < 15000) tipper.tipperDown();
			break;
		case 1:
			lift.target = 2450;
			lift.hold();
			intake.antiStallMode = 1;
			intake.intakeDown();
			// if ((fabs(intake.getVelocity()) < 5 && intake.conveyorTarget > 0)) lift.coast();
			// else lift.hold();
			if ((lift.target-lift.getPosition()) < 500 && (lift.target-lift.getPosition()) > -10000) liftPID.maxLim = 50;
			else liftPID.maxLim = 100;
			if (lift.getPosition() < 15000) tipper.tipperDown();
			break;
		case 2:
			lift.target = 15000;
			lift.hold();
			intake.antiStallMode = 0;
			intake.intakeDown();
			liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
		case 3:
			lift.target = 15000;
			lift.hold();
			intake.antiStallMode = 0;
			intake.intakeUp();
			// if ((lift.target-lift.getPosition()) > -2500 && (lift.target-lift.getPosition()) < 10000) liftPID.maxLim = 10;
			// else liftPID.maxLim = 100;
			liftPID.maxLim = 100;
			tipper.tipperUp();
			break;
		case 4:
			lift.target = 30000;
			lift.coast();
			intake.antiStallMode = 0;
			intake.intakeUp();
			liftPID.maxLim = 100;
			tipper.tipperUp();
			break;
		case 6:
			// lift.target = 15000;
			lift.target = 16500;
			lift.hold();
			intake.antiStallMode = 0;
			intake.intakeDown();
			liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
		case 7:
			lift.target = 17750;
			lift.hold();
			intake.antiStallMode = 0;
			intake.intakeDown();
			liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
		case 8:
			lift.target = 19000;
			lift.hold();
			intake.antiStallMode = 0;
			intake.intakeDown();
			liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
		case 9:
			lift.target = 19750;
			lift.hold();
			intake.antiStallMode = 0;
			intake.intakeDown();
			liftPID.maxLim = 100;
			tipper.tipperDown();
			break;
	}
}

#endif