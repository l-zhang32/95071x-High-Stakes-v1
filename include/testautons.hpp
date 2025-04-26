#ifndef TESTAUTONS_HPP
#define TESTAUTONS_HPP

#include "setup.hpp"
#include "tasks.hpp"
#include "teleop.hpp"

void oneplus5() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    // Clamp goal 1
    boomerAng = true;
    driveMode = 2;
    setTargetPos(2*24, 2*24+8, 0);
    maxMoveSpeed = 450;
    untilTargetPos(10, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    untilDelay(500, false);
    maxTurnSpeed = 600;

    // Move to ring 1
    driveMode = 1;
    boomerAng = false;

    // Position for double stack
    boomerAng = true;
    setTargetPos(1*24+6, 3*24-14, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.target = 500;
    maxMoveSpeed = 200;
    untilTargetPos(4, 2000);
    untilDelay(500, false);
    // Get double stack
    setTargetPos(1*24-12, 3*24-14, -90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 2000);
    pros::delay(500);

    // Plot point?
    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24, 2*24-6, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    untilDelay(500, false);

    // Get last stack
    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24-6, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    pros::delay(1000);


    // Bar Touch
    driveMode = 1;
    boomerAng = true;
    setTargetPos(2*24+6, 2*24+6, 45);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    pros::delay(2000);
    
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

#endif