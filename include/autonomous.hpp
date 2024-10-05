#ifndef AUTONOMOUS_HPP
#define AUTONOMOUS_HPP

#include "setup.hpp"
#include "tasks.hpp"
#include "teleop.hpp"

void testAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    drive.imu.set_heading(0);
    setPos(12, 12);
    boomerAng = false;
    driveDisabled = false;
    driveMode = 1;
    maxTurnSpeed = 600;

    // auto code goes here

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend(); 
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start-500));
    pros::delay(500);
    controller.print(1, 0, "X:%.1f Y:%.1f H:%.1f          ", xPos, yPos, drive.imu.get_heading());
    pros::delay(4000);
    print_task.resume();
}

void noAuton() {}

void closeSafeAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    // code
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.imu.get_heading());
    pros::delay(4000);
    print_task.resume();
}

void closePreauton() {
    drive.hold();
    drive.imu.set_heading(0);
    driveDisabled = false;
    setPos(5*24+6, 1*24+7);
    
    // code
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void preautonomous(int curSelected) {
	odom_task.resume();
	lift_task.resume();
	print_task.resume();
    // drive.odomPiston.set_value(false);
    drive_auto_task.resume();

    // bryan has a skill issue
	switch (curSelected) {
        // case 1:
        // closePreauton();
        // break;

        // case 2:
        // closePreauton();
        // break;

        // case 3:
        // closePreauton();
        // break;

        // case 4:
        // closeElimsPreauton();
        // break;

        // case 5:
        // farPreauton();
        // break;

        // case 6:
        // farPreauton();
        // break;

        // case 7:
        // farElim6Preauton();
        // break;

        // case 8:
        // skillsPreauton();
        // break;
	}
}

#endif