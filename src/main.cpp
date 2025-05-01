#include "main.h"
#include "setup.hpp"
#include "tasks.hpp"
#include "teleop.hpp"
#include "autonomous.hpp"
#include "skills.hpp"

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	lift_task.suspend();
	lift.moveVelocity(0);
	intake_task.suspend();
	odom_task.suspend();
	print_task.suspend();
	drive_auto_task.suspend();
	intake.INTOpt.set_led_pwm(100);
	autonSelector();
	if (!controller.get_digital(DIGITAL_A)) {
		controller.print(1, 7, "Reseting");
		drive.callibrateIMU();
		setPos(0, 0, 0);
	}
	odom_task.resume();
	lift_task.resume();
	intake_task.resume();
	print_task.resume();
	drive_auto_task.resume();
	intake.antiStall = true;
	lift.reset = false;
	preautonomous(selectedAlliance, selectedAuton);
	// autoHeading = drive.imu.get_heading();
	odom_task.suspend();
	lift_task.suspend();
	intake_task.suspend();
	print_task.suspend();
	drive_auto_task.suspend();
	controller.clear();
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {
	odom_task.suspend();
	lift_task.suspend();
	intake_task.suspend();
	print_task.suspend();
	drive_auto_task.suspend();
	pros::delay(300);
	controller.clear();
	pros::delay(300);
	controller.print(1, 0, "Hope you lost the match >;)");
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
	odom_task.suspend();
	lift_task.suspend();
	intake_task.suspend();
	print_task.suspend();
	drive_auto_task.suspend();
}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	odom_task.resume();
	lift_task.resume();
	intake_task.resume();
	print_task.resume();
	drive_auto_task.resume();
	intake.antiStall = true;
	// drive.odomPiston.set_value(false);

	// drive.imu.set_heading(autoHeading);
	intake.intakeSort = true;
	intake.intakeSortMode = 0;
    if (selectedAlliance == 0) { // red
        switch (selectedAuton) {
            case 0:
            noAuton();
            break;
			case 1:
			positiveRedAuton();
			break;
			case 2:
			negativeRedAuton();
			break;
            case 3:
            positiveRedAWPAuton();
            break;
            case 4:
            RedAWPAuton();
            break;
			case 5:
			positiveRedRushAuton();
			break;
			case 6:
			positiveRedElimsAuton();
			break;
			case 7:
			negativeRedElimsAuton();
			break;
        }
    } else if (selectedAlliance == 1) { // blue
        switch (selectedAuton) {
            case 0:
            noAuton();
            break;
			case 1:
			positiveBlueAuton();
			break;
			case 2:
			negativeBlueAuton();
			break;
            case 3:
            positiveBlueAWPAuton();
            break;
            case 4:
            BlueAWPAuton();
            break;
			case 5:
			positiveBlueRushAuton();
			break;
			case 6:
			positiveBlueElimsAuton();
			break;
			case 7:
			negativeBlueElimsAuton();
			break;
        }
    } else {
		skillsAuton();
	}
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
	odom_task.resume();
	lift_task.resume();
	intake_task.resume();
	print_task.resume();
	drive_auto_task.suspend();

	intake.intakeDown();
	intake.antiStall = true;
	intake.intakeSort = true;
	intake.antiStallMode = 0;

	timer = 0;
	while (true) {
		intake.intakeSortMode = 1;
		moveDrive();
		// weightedDrive();
		// moveTankDrive();
		moveIntake();
		moveLift();
		moveClamp();
		moveDoinker();
		// moveTipper();
		updateButtons();
		// intake.intakeDown();

		if (controller.get_digital(DIGITAL_UP)) { // for testing auton
			if (controller.get_digital(DIGITAL_LEFT) && selectedAlliance == 2) {
				drive_auto_task.resume();
				skillsAuton();
				drive_auto_task.suspend();
			} else {
				pros::delay(500);
				if (controller.get_digital(DIGITAL_UP) && !controller.get_digital_new_press(DIGITAL_UP)) {
					controller.rumble(". . .");
					pros::delay(1500);
					drive_auto_task.resume();
					intake.antiStall = true;
					// drive.odomPiston.set_value(false);
					// drive.imu.set_heading(autoHeading);
					intake.intakeSort = true;
					intake.intakeSortMode = 0;
					if (selectedAlliance == 0) { // red
						switch (selectedAuton) {
							case 0:
							testAuton();
							break;
							case 1:
							positiveRedAuton();
							break;
							case 2:
							negativeRedAuton();
							break;
							case 3:
							positiveRedAWPAuton();
							break;
							case 4:
							RedAWPAuton();
							break;
							case 5:
							positiveRedRushAuton();
							break;
							case 6:
							positiveRedElimsAuton();
							break;
							case 7:
							negativeRedElimsAuton();
							break;
						}
					} else if (selectedAlliance == 1) { // blue
						switch (selectedAuton) {
							case 0:
							testAuton();
							break;
							case 1:
							positiveBlueAuton();
							break;
							case 2:
							negativeBlueAuton();
							break;
							case 3:
							positiveBlueAWPAuton();
							break;
							case 4:
							BlueAWPAuton();
							break;
							case 5:
							positiveBlueRushAuton();
							break;
							case 6:
							positiveBlueElimsAuton();
							break;
							case 7:
							negativeBlueElimsAuton();
							break;
						}
					} else {
						skillsAuton();
					}
					pros::delay(50);
					drive_auto_task.suspend();
					// intake.antiStall = false;
				}
			}
		}
		
		pros::delay(10);
		timer += 10;
	}
}
