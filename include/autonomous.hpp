#ifndef AUTONOMOUS_HPP
#define AUTONOMOUS_HPP

#include "setup.hpp"
#include "tasks.hpp"
#include "teleop.hpp"
#include "skills.hpp"

void testAuton() {
    double start = pros::millis();
    drive.stop();
    drive.hold();
    drive.setHeading(0);
    setPos(0, 0);
    boomerAng = false;
    driveDisabled = false;
    driveMode = 1;
    maxTurnSpeed = 600;

    // turn(5, turnPID, 0, 1000, 0.1);
    // turn(9, turnPID, 0, 1000, 0.1);
    // turn(12, turnPID, 0, 1000, 0.1);
    // turn(14, turnPID, 0, 1000, 0.1);
    // turn(15, turnPID, 0, 1000, 0.1);

    // turn(15, turnPID, 0, 1000, 0.1);
    // turn(30, turnPID, 0, 1000, 0.1);
    // turn(40, turnPID, 0, 1000, 0.1);
    // turn(50, turnPID, 0, 1000, 0.1);
    // turn(60, turnPID, 0, 1000, 0.1);

    // maxTurnSpeed = 200;
    // turn(180, turnPID2, 3000, 1000, 0.1);
    // turn(270, turnPID2, 3000, 1000, 0.1);
    // turn(315, turnPID2, 3000, 1000, 0.1);
    // turn(345, turnPID2, 3000, 1000, 0.1);
    // turn(0, turnPID2, 3000, 1000, 0.1);

    move(48, movePID2, turnPID2, 2000, 1000, 0.1);
    move(-24, movePID2, turnPID2, 2000, 1000, 0.1);
    move(-12, movePID2, turnPID2, 2000, 1000, 0.1);
    move(-6, movePID2, turnPID2, 2000, 1000, 0.1);
    move(-3, movePID2, turnPID2, 2000, 1000, 0.1);
    move(-1.5, movePID2, turnPID2, 2000, 1000, 0.1);
    move(-1.5, movePID2, turnPID2, 2000, 1000, 0.1);

    // driveMode = 1;
    // // setTargetPos(24, 0, 180);
    // setTargetPos(24, 24, 90);
    // boomerAng = true;
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 500000);
    // // pros::delay(5000);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend(); 
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start-500));
    pros::delay(500);
    controller.print(1, 0, "X:%.1f Y:%.1f H:%.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void noAuton() {
    move(6);
}

void positiveRedPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(144-(2*24+7), 1*24-7);
    
    maxMoveSpeed = 300;
    move(-12, movePID, turnPID, 0, 500, 0.1);
    driveMode = 1;
    setTargetPos(144-(3*24), 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    move(11, movePID, turnPID, 0, 500, 0.1);
    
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

    boomerAng = false;
    lift.target = 48000;
    botMove(8, 200, false, false);
    driveDisabled = true;
    pros::delay(750);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24-4), 2*24+4, heading(144-(2*24-4), 2*24+4));
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(16, 500);
    maxMoveSpeed = 100;
    untilTargetPos(4, 500);
    maxTurnSpeed = 0;
    clamp.clampDown();
    untilDelay(500, false);
    maxTurnSpeed = 600;

    intake.setTarget(600);
    driveMode = 1;
    setTargetPos(3*24, 1*24, -135);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.intakeUp();
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    intake.intakeDown();

    driveMode = 2;
    setTargetPos(4*24, 2*24, 45);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    driveMode = 1;
    setTargetPos(144-(1*24-3), 2*24-3, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    driveMode = 2;
    setTargetPos(4*24, 16, 0);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(12), 16, 110);
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    maxMoveSpeed = 200;
    untilTargetPos(3, 1500);
    turn(110, turnPID, 500, 0, 1);
    botMove(15, 200);
    botMove(-7.5, 100);
    intake.intakeUp();
    botMove(15, 200);
    intake.intakeDown();

    driveMode = 2;
    setTargetPos(4*24, 16, -90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    tipper.tipperDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(4*24-9, 2*24+9, -45);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    untilDelay(2000, false);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void positiveBluePreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(144-(2*24+7), 1*24-7);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    maxMoveSpeed = 300;
    move(-12, movePID, turnPID, 0, 500, 0.1);
    driveMode = 1;
    setTargetPos(144-(3*24), 1);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    move(11, movePID, turnPID, 0, 500, 0.1);
    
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
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    lift.target = 48000;
    botMove(8, 200, false, false);
    driveDisabled = true;
    untilLFTPos(5000, 750);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24), 2*24+4, 15);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    // maxMoveSpeed = 300;
    // untilTargetPos(16, 250);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(500, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24+6), 3*24-10, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    intake.setTarget(600);
    maxMoveSpeed = 200;
    untilTargetPos(5, 1000);
    // untilDelay(500, false);
    boomerAng = true;
    setTargetPos(144-(1*24-6), 3*24-10, 90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    untilDelay(500, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(2*24), 2*24);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24), 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // untilDelay(500, false);
    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(1*24+16), 1*24+12, -90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // pros::delay(1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(8), 10, 150);
    maxMoveSpeed = 450;
    untilTargetPos(5, 1750);
    // turn(-150, turnPID, 500, 0, 1);
    // intake.intakeUp();
    botMove(16, 600);
    // botMove(-7.5, 200);
    // botMove(7.5, 200);
    untilDelay(250, true);
    // intake.intakeDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24+2), 24-2, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(30, 1000);
    intake.intakeUp();
    // untilTargetPos(12, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 1000);
    // intake.intakeDown();
    // untilDelay(250, false);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(250, false);
    // move(-12);
    tipper.tipperDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24), 1*24+12, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000);
    botMove(12, 200);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

/*
void negativeRedPreauton() {
    drive.hold();
    drive.setHeading(180);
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
    boomerAng = true;
    setTargetPos(1*24+6, 3*24-16, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    intake.target = 600;
    maxMoveSpeed = 200;
    untilTargetPos(4, 2000);
    untilDelay(500, false);
    setTargetPos(1*24-6, 3*24-16, -90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 2000);
    untilDelay(500, false);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24, 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // untilDelay(500, false);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24+3, 2*24-6, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // untilDelay(500, false);
    driveMode = 2;
    boomerAng = true;
    setTargetPos(1*24+12, 1*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // pros::delay(1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(12, 4, -160);
    maxMoveSpeed = 200;
    untilTargetPos(3, 1500);
    botMove(15, 200);
    untilDelay(250, false);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(2*24+2, 2*24+2, 45);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    tipper.tipperDown();
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);
    untilDelay(2000, false);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}
*/

void negativeRedPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(2*24+7, 1*24-7);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    maxMoveSpeed = 300;
    move(-12, movePID, turnPID, 0, 500, 0.1);
    driveMode = 1;
    setTargetPos(3*24, 1);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    move(11, movePID, turnPID, 0, 500, 0.1);
    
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
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    lift.target = 48000;
    botMove(8, 200, false, false);
    driveDisabled = true;
    untilLFTPos(5000, 750);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24, 2*24+4, -15);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    // maxMoveSpeed = 300;
    // untilTargetPos(16, 250);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(500, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24+6, 3*24-10, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    intake.setTarget(600);
    maxMoveSpeed = 200;
    untilTargetPos(5, 1000);
    // untilDelay(500, false);
    boomerAng = true;
    setTargetPos(1*24-6, 3*24-10, -90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    untilDelay(500, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24, 2*24);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // untilDelay(500, false);
    driveMode = 2;
    boomerAng = false;
    setTargetPos(1*24+16, 1*24+12, 90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // pros::delay(1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(8, 10, -150);
    maxMoveSpeed = 450;
    untilTargetPos(5, 1750);
    // turn(-150, turnPID, 500, 0, 1);
    // intake.intakeUp();
    botMove(16, 600);
    // botMove(-7.5, 200);
    // botMove(7.5, 200);
    untilDelay(250, true);
    // intake.intakeDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*24+2, 24-2, 90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(30, 1000);
    intake.intakeUp();
    // untilTargetPos(12, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 1000);
    // intake.intakeDown();
    // untilDelay(250, false);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(250, false);
    // move(-12);
    tipper.tipperDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*24, 1*24+12, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000);
    botMove(12, 200);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void negativeBluePreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(144-(2*24+7), 1*24-7);
    
    maxMoveSpeed = 300;
    move(-12, movePID, turnPID, 0, 500, 0.1);
    driveMode = 1;
    setTargetPos(144-(3*24), 1);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    move(11, movePID, turnPID, 0, 500, 0.1);
    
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
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    // boomerAng = false;
    // lift.target = 48000;
    // botMove(8, 200, false, false);
    // driveDisabled = true;
    // untilLFTPos(5000, 750);
    lift.target = 0;
    // driveDisabled = false;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24), 2*24+4, 15);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    // maxMoveSpeed = 300;
    // untilTargetPos(16, 250);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(500, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24+6), 3*24-10, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    intake.setTarget(600);
    maxMoveSpeed = 200;
    untilTargetPos(5, 1000);
    // untilDelay(500, false);
    boomerAng = true;
    setTargetPos(144-(1*24-6), 3*24-10, 90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    untilDelay(500, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(2*24), 2*24);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24), 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // untilDelay(500, false);
    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(1*24+16), 1*24+12, -90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // pros::delay(1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(10), 8, 120);
    maxMoveSpeed = 450;
    untilTargetPos(5, 1750);
    // turn(-150, turnPID, 500, 0, 1);
    // intake.intakeUp();
    botMove(16, 600);
    // botMove(-7.5, 200);
    // botMove(7.5, 200);
    untilDelay(250, true);
    // intake.intakeDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24+2), 24-2, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(30, 1000);
    intake.intakeUp();
    // untilTargetPos(12, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 1000);
    // intake.intakeDown();
    // untilDelay(250, false);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(250, false);
    // move(-12);
    tipper.tipperDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24), 1*24+12, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000);
    botMove(12, 200);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void AWPRedPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(2*24+7, 1*24-7);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    maxMoveSpeed = 300;
    move(-12, movePID, turnPID, 0, 500, 0.1);
    driveMode = 1;
    setTargetPos(3*24, 1);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    move(11, movePID, turnPID, 0, 500, 0.1);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void AWPRedAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    intake.intakeSortMode = 0;

    boomerAng = false;
    lift.target = 48000;
    botMove(8, 200, false, false);
    driveDisabled = true;
    untilLFTPos(5000, 750);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24, 2*24+4, -15);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24+6, 3*24-10, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    intake.setTarget(600);
    maxMoveSpeed = 200;
    untilTargetPos(5, 1000);
    boomerAng = true;
    setTargetPos(1*24-6, 3*24-10, -90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24, 2*24);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    driveMode = 2;
    boomerAng = false;
    setTargetPos(1*24+16, 1*24+12);
    maxMoveSpeed = 600;
    untilTargetPos(7.5, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*24+6, 24-2, 90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 600;
    untilTargetPos(15, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 1000);
    intake.setTarget(300, 600);
    untilINTHopper(1000);
    intake.setTarget(0, 600);
    clamp.clampUp();

    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    move(12, odomMPID, odomTPID, 1000);
    intake.intakeSortMode = 1;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(4*24, 2*24+4, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    intake.setTarget(-600, 600);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    intake.setTarget(600);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24, 2*24, 90);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(4*24-9, 2*24+9, -45);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    untilDelay(2000, false);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void AWPBluePreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(144-(2*24+7), 1*24-7);
    
    maxMoveSpeed = 300;
    move(-12, movePID, turnPID, 0, 500, 0.1);
    driveMode = 1;
    setTargetPos(144-(3*24), 1);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    move(11, movePID, turnPID, 0, 500, 0.1);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
}

void AWPBlueAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    intake.intakeSortMode = 0;

    boomerAng = false;
    lift.target = 48000;
    botMove(8, 200, false, false);
    driveDisabled = true;
    untilLFTPos(5000, 750);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24), 2*24+4, 15);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24+6), 3*24-10, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    intake.setTarget(600);
    maxMoveSpeed = 200;
    untilTargetPos(5, 1000);
    boomerAng = true;
    setTargetPos(144-(1*24-6), 3*24-10, 90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(2*24), 2*24);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24), 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(1*24+16), 1*24+12);
    maxMoveSpeed = 600;
    untilTargetPos(7.5, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24+6), 24-2, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 600;
    untilTargetPos(15, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 1000);
    intake.setTarget(300, 600);
    untilINTHopper(1000);
    intake.setTarget(0, 600);
    clamp.clampUp();

    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    move(12, odomMPID, odomTPID, 1000);
    intake.intakeSortMode = 1;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(4*24), 2*24+4, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    intake.setTarget(-600, 600);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    intake.setTarget(600);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(5*24), 2*24, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(4*24-9), 2*24+9, 45);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    untilDelay(2000, false);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void positiveRedElimsPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(4*24-7, 1*24-7);

    driveMode = 1;
    setTargetPos(4*24+2, 22);
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 1000);
    maxMoveSpeed = 3000;
    untilTargetPos(3, 2000);
    untilDelay(500, true);
    
    driveMode = 1;
    setTargetPos(5*24+2, 3*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 2000);
    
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

    intake.setTarget(0, 600);
    driveMode = 1;
    boomerAng = true;
    tipper.tipperUp();
    move(positionError(144-(1*24-2), 3*24)-9, odomMPID, odomTPID, 1250, 0, 4.5);
    tipper.tipperDown();

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24-6), 1*24+12, -150);
    maxMoveSpeed = 600;
    untilTargetPos(5);
    tipper.tipperUp();
    maxMoveSpeed = 600;
    move(-15, movePID, turnPID, 1000, 0, 1);

    turn(drive.getHeading() + 180, turnPID, 2000);
    maxMoveSpeed = 200;
    move(-19, movePID, turnPID, 1500, 0, 0.5);
    clamp.clampDown();
    untilDelay(250, true);
    intake.setTarget(600);

    driveMode = 1;
    setTargetPos(144-(2*24), 1*24, -90);
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000);
    clamp.clampUp();
    intake.setTarget(0);
    botMove(5, 200);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(4*24, 2*24+6, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    maxTurnSpeed = 200;
    maxMoveSpeed = 300;
    untilTargetPos(16, 500);
    maxTurnSpeed = 0;
    maxMoveSpeed = 100;
    untilTargetPos(4, 750);
    clamp.clampDown();
    untilDelay(250, false);
    intake.setTarget(600);
    maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = false;
    intake.intakeSortMode = 1;
    setTargetPos(144-(1*24-3), 2*24+3);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(144-(10), 14, 180);
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    maxMoveSpeed = 450;
    untilTargetPos(3, 1500);
    turn(120, turnPID, 500, 0, 1);
    botMove(15, 200);

    driveMode = 1;
    setTargetPos(144-(16), 2*24);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(24, 2000);
    tipper.tipperDown();
    untilTargetPos(3, 2000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void positiveBlueElimsPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(144-(4*24-7), 1*24-7);

    driveMode = 1;
    setTargetPos(144-(4*24+2), 22);
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 1000);
    maxMoveSpeed = 3000;
    untilTargetPos(3, 2000);
    untilDelay(500, true);
    
    driveMode = 1;
    setTargetPos(144-(5*24+2), 3*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 2000);
    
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

    intake.setTarget(0, 600);
    driveMode = 1;
    boomerAng = true;
    tipper.tipperUp();
    move(positionError(1*24-2, 3*24)-9, odomMPID, odomTPID, 1250, 0, 4.5);
    // setTargetPos(144-(5*24-0.75), 3*24-4.7, heading(144-(5*24), 3*24));
    // maxMoveSpeed = 600;
    // untilTargetPos(3, 1250);
    tipper.tipperDown();

    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24-6, 1*24+12, 150);
    maxMoveSpeed = 600;
    untilTargetPos(5);
    tipper.tipperUp();
    maxMoveSpeed = 600;
    move(-15, movePID, turnPID, 1000, 0, 1);

    turn(drive.getHeading() + 180, turnPID, 2000);
    maxMoveSpeed = 200;
    move(-19, movePID, turnPID, 1500, 0, 0.5);
    clamp.clampDown();
    untilDelay(250, true);
    intake.setTarget(600);

    driveMode = 1;
    setTargetPos(2*24, 1*24, 90);
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000);
    clamp.clampUp();
    intake.setTarget(0);
    botMove(5, 200);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(4*24), 2*24+6, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    maxTurnSpeed = 200;
    maxMoveSpeed = 300;
    untilTargetPos(16, 500);
    maxTurnSpeed = 0;
    maxMoveSpeed = 100;
    untilTargetPos(4, 750);
    clamp.clampDown();
    untilDelay(250, false);
    intake.setTarget(600);
    maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = false;
    intake.intakeSortMode = 1;
    setTargetPos(1*24-3, 2*24+3);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    // driveMode = 2;
    // boomerAng = true;
    // setTargetPos(4*24-12, 18, -30);
    // maxMoveSpeed = 600;
    // untilTargetPos(5, 1000);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(10, 14, -180);
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    maxMoveSpeed = 450;
    untilTargetPos(3, 1500);
    // lift.target = 5000;
    // intake.antiStall = false;
    turn(-160, turnPID, 500, 0, 1);
    botMove(15, 200);
    // botMove(-6, 35);
    // intake.intakeUp();
    // // lift.target = 20000;
    // untilDelay(250, true);
    // // intake.intakeSortMode = 0;
    // // intake.setTarget(0, 600);
    // botMove(15, 200);
    // intake.setTarget(600);
    // // intake.antiStall = true;
    // intake.intakeDown();

    driveMode = 1;
    setTargetPos(16, 2*24);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(24, 2000);
    tipper.tipperDown();
    untilTargetPos(3, 2000);

    // driveMode = 1;
    // setTargetPos(0, 3*24);
    // maxMoveSpeed = 0;
    // // untilTargetH(30, 2000);
    // untilTargetH(5, 2000);
    // maxMoveSpeed = 600;
    // intake.setTarget(0);
    // lift.target = 39000;
    // move(10, odomMPID, odomTPID, 1000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void negativeRedElimsPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(2*24+7, 1*24-7);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    maxMoveSpeed = 300;
    move(-12, movePID, turnPID, 0, 500, 0.1);
    driveMode = 1;
    setTargetPos(3*24, 1);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    move(11, movePID, turnPID, 0, 500, 0.1);
    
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
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    lift.target = 48000;
    botMove(8, 200, false, false);
    driveDisabled = true;
    untilLFTPos(5000, 750);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(2*24, 2*24+4, -15);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    // maxMoveSpeed = 300;
    // untilTargetPos(16, 250);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(500, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24+6, 3*24-10, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    intake.setTarget(600);
    maxMoveSpeed = 200;
    untilTargetPos(5, 1000);
    // untilDelay(500, false);
    boomerAng = true;
    setTargetPos(1*24-6, 3*24-10, -90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    untilDelay(500, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24, 2*24);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // untilDelay(500, false);
    driveMode = 2;
    boomerAng = false;
    setTargetPos(1*24+16, 1*24+12, 90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // pros::delay(1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(8, 10, -150);
    maxMoveSpeed = 450;
    untilTargetPos(5, 1750);
    // turn(-150, turnPID, 500, 0, 1);
    // intake.intakeUp();
    botMove(16, 600);
    // botMove(-7.5, 200);
    // botMove(7.5, 200);
    untilDelay(250, true);
    // intake.intakeDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*24+2, 24-2, 90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(30, 1000);
    intake.intakeSortMode = 1;
    // intake.intakeUp();
    // untilTargetPos(12, 1000);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 1000);
    // intake.intakeDown();
    // untilDelay(250, false);
    intake.setTarget(600);
    // // intake.intakeDown();
    // untilDelay(250, false);
    // move(-12);
    tipper.tipperDown();

    driveMode = 1;
    boomerAng = true;
    doinker.doinkerDown();
    setTargetPos(5*24-3, 12, 105);
    maxMoveSpeed = 600;
    untilTargetPos(24, 2000);
    intake.setTarget(0);
    untilTargetPos(3, 2000);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void negativeBlueElimsPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(144-(2*24+7), 1*24-7);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    maxMoveSpeed = 300;
    move(-12, movePID, turnPID, 0, 500, 0.1);
    driveMode = 1;
    setTargetPos(144-(3*24), 1);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    move(11, movePID, turnPID, 0, 500, 0.1);
    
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
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    lift.target = 48000;
    botMove(8, 200, false, false);
    driveDisabled = true;
    untilLFTPos(5000, 750);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24), 2*24+4, 15);
    maxMoveSpeed = 450;
    untilTargetPos(24, 750);
    // maxMoveSpeed = 300;
    // untilTargetPos(16, 250);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(500, false);
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24+6), 3*24-10, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    intake.setTarget(600);
    maxMoveSpeed = 200;
    untilTargetPos(5, 1000);
    // untilDelay(500, false);
    boomerAng = true;
    setTargetPos(144-(1*24-6), 3*24-10, 90);
    maxMoveSpeed = 200;
    untilTargetPos(4, 1000);
    untilDelay(500, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(2*24), 2*24);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24), 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // untilDelay(500, false);
    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(1*24+16), 1*24+12, -90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // pros::delay(1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(10), 8, 120);
    maxMoveSpeed = 450;
    untilTargetPos(5, 1750);
    // turn(-150, turnPID, 500, 0, 1);
    // intake.intakeUp();
    botMove(16, 600);
    // botMove(-7.5, 200);
    // botMove(7.5, 200);
    untilDelay(250, true);
    // intake.intakeDown();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24+2), 24-2, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(30, 1000);
    intake.intakeSortMode = 1;
    // intake.intakeUp();
    // untilTargetPos(12, 1000);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 1000);
    // intake.intakeDown();
    // untilDelay(250, false);
    intake.setTarget(600);
    // // intake.intakeDown();
    // untilDelay(250, false);
    // move(-12);
    tipper.tipperDown();

    driveMode = 1;
    boomerAng = true;
    doinker.doinkerDown();
    setTargetPos(144-(5*24-3), 12, -105);
    maxMoveSpeed = 600;
    untilTargetPos(24, 2000);
    intake.setTarget(0);
    untilTargetPos(3, 2000);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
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
            AWPRedPreauton();
            break;
            case 4:
            positiveRedElimsPreauton();
            break;
            case 5:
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
            AWPBluePreauton();
            break;
            case 4:
            positiveBlueElimsPreauton();
            break;
            case 5:
            negativeBlueElimsPreauton();
            break;
        }
    } else {
        skillsPreauton();
    }
}

#endif