#ifndef AUTONOMOUS_HPP
#define AUTONOMOUS_HPP

#include "setup.hpp"
#include "tasks.hpp"
#include "teleop.hpp"
#include "skills.hpp"
#include "testautons.hpp"

void testAuton() {
    double start = pros::millis();
    drive.stop();
    drive.hold();
    drive.imu.set_heading(0);
    setPos(0, 0);
    boomerAng = false;
    driveDisabled = false;
    driveMode = 1;
    maxTurnSpeed = 600;

    // turn(5, turnPID2, 0, 1000, 0.1);
    // turn(9, turnPID2, 0, 1000, 0.1);
    // turn(12, turnPID2, 0, 1000, 0.1);
    // turn(14, turnPID2, 0, 1000, 0.1);
    // turn(15, turnPID2, 0, 1000, 0.1);
    // turn(180, turnPID, 3000, 1000, 0.1);
    // turn(270, turnPID, 3000, 1000, 0.1);
    // turn(315, turnPID, 3000, 1000, 0.1);
    // turn(345, turnPID, 3000, 1000, 0.1);
    // turn(0, turnPID, 3000, 1000, 0.1);
    move(24, movePID, turnPID, 2000, 2000, 0.1);
    move(-12, movePID, turnPID, 2000, 2000, 0.1);
    move(-6, movePID, turnPID, 2000, 2000, 0.1);
    move(-6, movePID, turnPID, 2000, 2000, 0.1);
    // driveMode = 2;
    // setTargetPos(-12, -12, -90);
    // boomerAng = true;
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 500000);
    // pros::delay(5000);
    // move(24, movePID, turnPID);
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

void positiveRedPreauton() {
    drive.hold();
    // drive.imu.set_heading(180);
    driveDisabled = false;
    setPos(144-(2*24+7), 1*24-7, 180);
    odomTPID.setTo(turnPID);
    
    boomerAng = false;
    driveMode = 1;
    turn(heading(3*24, 1*24), odomTPID, 2000);
    // driveMode = 2;
    // turn(heading(4*24-12, 12)+180, odomTPID, 2000);
    // move(positionError(4*24-12, 12), odomMPID, odomTPID, 2000);

    // driveMode = 2;
    // setTargetPos(xPos+200, yPos);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000, 1000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void positiveRedAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    odomTPID.setTo(turnPID);

    driveMode = 1;
    intake.target = 300;
    boomerAng = false;
    setTargetPos(3*24, 1*24, 0);
    maxTurnSpeed = 0;
    intake.intakeUp();
    maxMoveSpeed = 300;
    // untilTargetPos(5, 2000);
    // intake.intakeDown();
    untilINTHopper(1000);
    intake.target = 0;
    driveMode = 2;
    maxTurnSpeed = 600;
    setTargetPos(4*24-12, 12, 0);
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);
    driveMode = 1;
    setTargetPos(xPos-200, yPos);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);

    maxMoveSpeed = 600;
    move(positionError(144-(3*24+6), yPos), movePID, turnPID, 1000, 0, 1);
    move(-positionError(144-(3*24-2), yPos), movePID, turnPID, 1000, 0, 1);
    intake.intakeDown();

    driveMode = 1;
    boomerAng = false;
    // setTargetPos(3*24, 0, 0);
    setTargetPos(xPos, yPos-200, -0);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    lift.target = 75000;
    botMove(7.5, 150);
    driveDisabled = true;
    pros::delay(500);
    lift.target = 0;
    driveDisabled = false;
    // intake.target = -600;
    botMove(-5, 600);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(4*24+12, 2*24+12, 45);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 500);
    maxMoveSpeed = 450;
    untilTargetPos(10, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    intake.intakeDown();
    clamp.clampDown();
    pros::delay(500);

    intake.target = 600;
    driveMode = 1;
    setTargetPos(144-(1*24-3), 2*24-3, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    pros::delay(1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(4*24-6, 2*24+6, -45);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    pros::delay(2000);

    // driveMode = 1;
    // boomerAng = false;
    // setTargetPos(144-(2*24), 1*24, -0);
    // maxMoveSpeed = 0;
    // untilTargetH(15, 2000);
    // maxMoveSpeed = 600;
    // untilTargetPos(5, 2000);
    // driveMode = 2;
    // setTargetPos(144-(2*24), 2*24+8, -0);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000);
    // boomerAng = true;
    // maxMoveSpeed = 450;
    // untilTargetPos(24, 2000);
    // maxMoveSpeed = 150;
    // untilTargetPos(4, 2000);
    // clamp.clampDown();
    // pros::delay(750);
    // maxTurnSpeed = 600;

    // intake.target = 500;
    // driveMode = 1;
    // setTargetPos(144-(1*24-3), 2*24-3, 90);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000);
    // maxMoveSpeed = 600;
    // untilTargetPos(5, 2000);
    // pros::delay(500);
    // setTargetPos(144-(3*24), 1*24+3, -90);
    // maxMoveSpeed = 600;
    // untilTargetPos(5, 2000);
    // pros::delay(500);

    // driveMode = 1;
    // boomerAng = false;
    // intake.intakeUp();
    // setTargetPos(xPos, yPos+200, -0);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000);
    // intake.intakeSortMode = 1;
    // botMove(10, 200);
    // intake.intakeDown();
    // intake.intakeSortMode = 0;

    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(2*24+8, 2*24+8, 45);
    // // setTargetPos(3*24+6, 2*24+6, -90);
    // maxMoveSpeed = 0;
    // untilTargetH(15, 2000);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 2000);
    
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

void positiveBluePreauton() {
    drive.hold();
    driveDisabled = false;
    setPos(2*24+7, 1*24-7, 180);
    odomTPID.setTo(turnPID);
    
    boomerAng = false;
    driveMode = 1;
    turn(heading(3*24, 1*24), odomTPID, 2000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void positiveBlueAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    odomTPID.setTo(turnPID);

    untilDelay(3000, true);

    driveMode = 1;
    intake.target = 300;
    boomerAng = false;
    setTargetPos(3*24, 1*24, 0);
    maxTurnSpeed = 0;
    intake.intakeUp();
    maxMoveSpeed = 300;
    intake.target = 450;
    // untilTargetPos(5, 2000);
    untilINTHopper(2000);
    intake.intakeDown();
    intake.target = 0;
    driveMode = 2;
    maxTurnSpeed = 600;
    maxMoveSpeed = 450;
    move(-16, movePID, turnPID, 2000, 0, 1);
    // setTargetPos(3*24-12, 12, 0);
    // maxMoveSpeed = 450;
    // untilTargetPos(5, 2000);
    driveMode = 1;
    setTargetPos(xPos+200, yPos);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 250);

    maxMoveSpeed = 600;
    move(positionError(3*24+2, yPos), movePID, turnPID, 1000, 0, 1);
    move(-positionError(3*24-6, yPos), movePID, turnPID, 1000, 0, 1);
    intake.intakeDown();

    driveMode = 1;
    boomerAng = false;
    // setTargetPos(3*24, 0, 0);
    setTargetPos(xPos, yPos-200, -0);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    lift.target = 75000;
    botMove(7.5, 150);
    driveDisabled = true;
    pros::delay(500);
    lift.target = 0;
    driveDisabled = false;
    // intake.target = -600;
    botMove(-5, 600);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24-18, 2*24+16, -45);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 500);
    maxMoveSpeed = 450;
    untilTargetPos(10, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    // untilDelay(250);
    intake.intakeDown();
    clamp.clampDown();
    untilDelay(500);

    intake.target = 600;
    driveMode = 1;
    setTargetPos(1*24-3, 2*24-3, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    pros::delay(1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(4*24-6), 2*24+6, 45);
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

void negativeRedPreauton() {
    drive.hold();
    drive.imu.set_heading(180);
    driveDisabled = false;
    setPos(2*24+7, 1*24-7);
    
    driveMode = 2;
    setTargetPos(2*24, 1*24-3);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);

    driveMode = 2;
    setTargetPos(2*24, 2*24);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void negativeRedAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    // driveMode = 2;
    // setTargetPos(2*24, 2*24+8, 0);
    // maxMoveSpeed = 450;
    // untilTargetPos(16, 2000);
    // maxMoveSpeed = 150;
    // untilTargetPos(4, 2000);
    // clamp.clampDown();
    // pros::delay(500);
    // botMove(3, 600);
    // maxTurnSpeed = 600;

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

    driveMode = 1;
    boomerAng = false;
    // setTargetPos(1*24+12, 3*24-12);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000);
    // intake.target = 500;
    boomerAng = true;
    setTargetPos(1*24+6, 3*24-14, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.target = 500;
    maxMoveSpeed = 200;
    untilTargetPos(4, 2000);
    untilDelay(500, false);
    setTargetPos(1*24-12, 3*24-14, -90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 2000);
    // pros::delay(500);
    // botMove(-3, 200);
    // driveMode = 1;
    // setTargetPos(1*24-4, 3*24-8, -30);
    // maxMoveSpeed = 300;
    // untilTargetPos(4, 2000);
    pros::delay(500);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24, 2*24-6, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    untilDelay(500, false);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24-6, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    pros::delay(1000);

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

void negativeBluePreauton() {
    drive.hold();
    driveDisabled = false;
    setPos(144-(2*24+7), 1*24-7, 180);
    
    driveMode = 2;
    setTargetPos(144-(2*24), 1*24-3);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);

    driveMode = 2;
    setTargetPos(144-(2*24), 2*24);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void negativeBlueAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    boomerAng = true;
    driveMode = 2;
    setTargetPos(144-(2*24), 2*24+8, 0);
    maxMoveSpeed = 450;
    untilTargetPos(10, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    untilDelay(500, false);
    maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = false;
    boomerAng = true;
    setTargetPos(144-(1*24+6), 3*24-10, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.target = 500;
    maxMoveSpeed = 200;
    untilTargetPos(4, 2000);
    untilDelay(500, false);
    setTargetPos(144-(1*24-12), 3*24-10, 90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 2000);
    pros::delay(500);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24), 2*24+3, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    untilDelay(500, false);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24), 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    pros::delay(1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(2*24+6), 2*24+6, -45);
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

void positiveRedElimsPreauton() {
    drive.hold();
    drive.imu.set_heading(180);
    driveDisabled = false;
    setPos(4*24-7, 1*24-7);

    setTargetPos(6*24-20, 16);
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 2000);
    maxMoveSpeed = 3000;
    untilTargetPos(3, 2000);
    
    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24-2, 3*24-15, -15);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 2500);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void positiveRedElimsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    driveMode = 1;
    tipper.tipperUp();
    boomerAng = true;
    setTargetPos(5*24-2, 3*24-15, -15);
    maxMoveSpeed = 600;
    untilTargetPos(3, 3000);
    untilDelay(750, false);
    tipper.tipperDown();


    driveMode = 2;
    setTargetPos(5*24+10, 2*24-20, 180);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    tipper.tipperUp();
    turn(-5, turnPID, 500, 0, 1);
    turn(5, turnPID, 500, 0, 1);
    tipper.tipperDown();
    botMove(2, 300);
    tipper.tipperUp();
    move(-8, movePID, turnPID, 1000, 0, 1);
    turn(180, turnPID, 1000, 0, 1);
    move(-20, movePID, turnPID, 1000, 0, 1);
    clamp.clampDown();
    untilDelay(500, true);
    intake.target = 600;
    driveMode = 1;
    setTargetPos(5*24+6, 12, 180);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    boomerAng = false;
    setTargetPos(xPos+200, yPos+200);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    clamp.clampUp();
    intake.target = -300;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24-10, 2*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    intake.target = 600;
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);
    untilINTHopper(1500, 0);
    intake.target = 0;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(4*24-18, 2*24, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(10, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    untilDelay(500, false);
    maxTurnSpeed = 600;
    intake.target = 600;
    
    driveMode = 1;
    setTargetPos(4*24+6, 1*24+12, 135);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    tipper.tipperDown();
    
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

void positiveBlueElimsPreauton() {
    drive.hold();
    driveDisabled = false;
    setPos(144-(4*24-7), 1*24-7, 180);

    setTargetPos(144-(6*24-20), 12);
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 2000);
    maxMoveSpeed = 3000;
    untilTargetPos(3, 2000);
    
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(5*24+10), 3*24-15, 15);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 2500);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void positiveBlueElimsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    driveMode = 1;
    tipper.tipperUp();
    boomerAng = true;
    setTargetPos(144-(5*24+10), 3*24-15, 15);
    maxMoveSpeed = 600;
    untilTargetPos(3, 3000);
    untilDelay(750, false);
    tipper.tipperDown();

    driveMode = 2;
    setTargetPos(144-(5*24+16), 2*24-20, -180);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    tipper.tipperUp();
    turn(-5, turnPID, 500, 0, 1);
    turn(5, turnPID, 500, 0, 1);
    tipper.tipperDown();
    botMove(2, 300);
    tipper.tipperUp();
    move(-8, movePID, turnPID, 1000, 0, 1);
    turn(180, turnPID, 1000, 0, 1);
    move(-20, movePID, turnPID, 1000, 0, 1);
    clamp.clampDown();
    untilDelay(500, true);
    intake.target = 600;
    driveMode = 1;
    setTargetPos(144-(5*24+12), 12, -180);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    boomerAng = false;
    setTargetPos(xPos+200, yPos+200);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    clamp.clampUp();
    intake.target = -300;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(5*24-4), 2*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    intake.target = 600;
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);
    untilINTHopper(1500, 0);
    intake.target = 0;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(4*24-12), 2*24, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(10, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    untilDelay(500, false);
    maxTurnSpeed = 600;
    intake.target = 600;
    
    driveMode = 1;
    setTargetPos(144-(4*24+12), 1*24+12, -135);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    tipper.tipperDown();
    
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

void negativeRedElimsPreauton() {
    drive.hold();
    drive.imu.set_heading(180);
    driveDisabled = false;
    setPos(2*24+7, 1*24-7);
    
    driveMode = 2;
    setTargetPos(2*24, 1*24-3);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);

    driveMode = 2;
    setTargetPos(2*24, 2*24);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void negativeRedElimsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    driveMode = 2;
    setTargetPos(2*24, 2*24+8, 0);
    maxMoveSpeed = 450;
    untilTargetPos(16, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    clamp.clampDown();
    pros::delay(500);
    botMove(3, 600);
    maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24+6, 3*24-8, -15);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.target = 500;
    maxMoveSpeed = 300;
    untilTargetPos(4, 2000);
    pros::delay(500);
    botMove(-3, 200);
    driveMode = 1;
    setTargetPos(1*24-4, 3*24-8, -30);
    maxMoveSpeed = 300;
    untilTargetPos(4, 2000);
    pros::delay(500);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24+6, 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);

    driveMode = 1;
    boomerAng = true;
    doinker.doinkerDown();
    setTargetPos(8, 10, -150);
    maxMoveSpeed = 600;
    untilTargetPos(0, 2000, true);
    setTargetPos(3*24-12, 24, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    doinker.doinkerUp();
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);

    driveMode = 1;
    intake.intakeUp();
    setTargetPos(3*24, 24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    intake.intakeDown();
    boomerAng = false;
    setTargetPos(3*24, 0, 180);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    botMove(20, 450);
    lift.target = 75000;
    driveDisabled = true;
    pros::delay(1000);
    botMove(-5, 450);
    lift.target = 0;
    driveDisabled = false;
    intake.target = -600;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(4*24+12, 16, 90);
    maxMoveSpeed = 600;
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

void negativeBlueElimsPreauton() {
    drive.hold();
    drive.imu.set_heading(180);
    driveDisabled = false;
    setPos(144-(2*24+7), 1*24-7);
    
    driveMode = 2;
    setTargetPos(144-(2*24), 1*24-3);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);

    driveMode = 2;
    setTargetPos(144-(2*24), 2*24);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void negativeBlueElimsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    driveMode = 2;
    setTargetPos(144-(2*24), 2*24+8, -0);
    maxMoveSpeed = 450;
    untilTargetPos(16, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    clamp.clampDown();
    pros::delay(500);
    botMove(3, 600);
    maxTurnSpeed = 600;

    // driveMode = 1;
    // boomerAng = false;
    // setTargetPos(1*24, 3*24-6);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000);
    // boomerAng = true;
    // setTargetPos(1*24+6, 3*24-8, 0);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 2000);
    // botMove(-5, 200);
    // driveMode = 1;
    // setTargetPos(1*24-2, 3*24-8, 0);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 2000);

    // driveMode = 2;
    // boomerAng = true;
    // setTargetPos(2*24+6, 2*24, 135);
    // maxMoveSpeed = 600;
    // untilTargetPos(3, 2000);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(144-(1*24), 3*24-6);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.target = 500;
    boomerAng = true;
    setTargetPos(144-(1*24+6), 3*24-8, 15);
    maxMoveSpeed = 300;
    untilTargetPos(4, 2000);
    pros::delay(500);
    botMove(-3, 200);
    driveMode = 1;
    setTargetPos(144-(1*24-4), 3*24-8, 30);
    maxMoveSpeed = 300;
    untilTargetPos(4, 2000);
    pros::delay(500);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24+6), 2*24, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24), 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    pros::delay(1000);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(4*24+12), 16, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    pros::delay(2000);

    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(144-(2*24+10), 2*24+10, -45);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 2000);
    // pros::delay(2000);
    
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

void preautonomous(int alliance, int auton) {
	odom_task.resume();
	lift_task.resume();
	print_task.resume();
    // drive.odomPiston.set_value(false);
    drive_auto_task.resume();

    // bryan has a skill issue
    if (alliance == 0) { // red
        switch (auton) {
            case 1:
            positiveRedPreauton();
            break;
            case 2:
            negativeRedPreauton();
            break;
            case 3:
            positiveRedElimsPreauton();
            break;
            case 4:
            negativeRedElimsPreauton();
            break;
        }
    } else if (alliance == 1) { // blue
        switch (auton) {
            case 1:
            positiveBluePreauton();
            break;
            case 2:
            negativeBluePreauton();
            break;
            case 3:
            positiveBlueElimsPreauton();
            break;
            case 4:
            negativeBlueElimsPreauton();
            break;
        }
    } else {
        skillsPreauton();
    }
}

#endif