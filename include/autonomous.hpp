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
    setPos(0, 0, 0);
    boomerAng = false;
    driveDisabled = false;
    driveMode = 1;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    double horzDist = 47.5;

    // botMove(10, 450);
    // // move(5, odomMPID, odomTPID, 1000);
    // intake.setTarget(600);
    // untilDelay(250, true);
    // move(-4, odomMPID, odomTPID, 500);
    // untilDelay(250, true);
    // intake.intakeUp();
    // untilDelay(125, true);
    // // intake.setTarget(600, 0);
    // move(5, odomMPID, odomTPID, 500);
    // intake.setTarget(600);
    // intake.intakeDown();
    // untilDelay(250, true);
    // move(-14, odomMPID, odomTPID, 1000);

    turn(180, odomTPID, 0, 500, 0.1);
    turn(270, odomTPID, 0, 500, 0.1);
    turn(315, odomTPID, 0, 500, 0.1);
    turn(345, odomTPID, 0, 500, 0.1);
    turn(355, odomTPID, 0, 500, 0.1);
    turn(357.5, odomTPID, 0, 500, 0.1);
    turn(0, odomTPID, 0, 500, 0.1);

    // move(48, odomMPID, odomTPID, 0, 500, 0.1);
    // move(-24, odomMPID, odomTPID, 0, 500, 0.1);
    // move(-12, odomMPID, odomTPID, 0, 500, 0.1);
    // move(-6, odomMPID, odomTPID, 0, 500, 0.1);
    // move(-3, odomMPID, odomTPID, 0, 500, 0.1);
    // move(-3, odomMPID, odomTPID, 0, 500, 0.1);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    print_task.suspend(); 
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start-500));
    pros::delay(500);
    controller.print(1, 0, "X:%.1f Y:%.1f H:%.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

/*
void testAuton() {
    double start = pros::millis();
    drive.stop();
    drive.hold();
    drive.setHeading(0);
    // setPos(0, 0);
    setPos(4*TILE-7, 1*TILE-7, 180);
    boomerAng = false;
    driveDisabled = false;
    driveMode = 1;
    maxTurnSpeed = 600;


    untilKeyPress();
    driveMode = 2;
    boomerAng = false; // score alliance stake
    setTargetPos(3*TILE, 0, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500, 250);
    maxMoveSpeed = 450;
    untilTargetPos(0, 3000, true, 10);
    driveDisabled = true;
    drive.coast();
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(-9000);
    pros::delay(250);
    drive.moveVoltageLeft(-9000);
    drive.moveVoltageRight(0);
    pros::delay(500);
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    move(1, movePID3, turnPID, 500, 0, 0.05);
    setTargetPos(3*TILE, 0, 0);
    // setTargetPos(xPos, yPos-200, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000, true, 10);
    minMoveSpeed = 0;
    driveDisabled = true;
    intake.setTarget(600);
    untilDelay(750, true);
    intake.setTarget(-300, 0);
    botMove(9, 450);
    intake.setTarget(0);
    driveDisabled = false;



    // tipper.tipperUp();
    // driveMode = 1;
    // maxMoveSpeed = 300;
    // intake.setTarget(600, 0);
    // intake.intakeUp();
    // untilDelay(250, true);
    // setTargetPos(xPos, yPos+200);
    // maxMoveSpeed = 150;
    // untilTargetPos(100, 1000, true);
    // intake.intakeDown();
    // intake.setTarget(600);
    // untilDelay(750, true);
    // botMove(-8, 100);
    // intake.setTarget(600, 0);
    // setTargetPos(xPos, yPos+200);
    // maxMoveSpeed = 450;
    // untilTargetPos(100, 500, true);
    // intake.setTarget(600);
    // untilDelay(250, true);
    // botMove(-10, 100);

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

    // move(48, movePID2, turnPID2, 2000, 1000, 0.1);
    // move(-24, movePID2, turnPID2, 2000, 1000, 0.1);
    // move(-12, movePID2, turnPID2, 2000, 1000, 0.1);
    // move(-6, movePID2, turnPID2, 2000, 1000, 0.1);
    // move(-3, movePID2, turnPID2, 2000, 1000, 0.1);
    // move(-1.5, movePID2, turnPID2, 2000, 1000, 0.1);
    // move(-1.5, movePID2, turnPID2, 2000, 1000, 0.1);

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
*/

void noAuton() {
    move(6);
}

void positiveRedPreauton() {
    drive.hold();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(144-(2*24+6.5), 1*24-7.5, 180);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    driveDisabled = true;
    drive.stop();
    lift.resetPosition(0);
    lift.reset = true;

    lift_task.suspend();
    lift.coast();
    lift.stop();

    untilKeyPress();

    liftMode = 1;
    lift.target = 2300;
    lift.hold();
    lift_task.resume();
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void positiveRedAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    liftMode = 0;
    lift.target = 0;

    // boomerAng = false;
    // lift.target = 20000;
    // maxMoveSpeed = 450;
    // move(6, movePID, turnPID, 1000, 0, 2);
    // driveDisabled = true;
    // // untilLFTPos(250, 500, 0, true, 5);
    // untilDelay(100, true);
    // driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24, 0);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
    lift.target = 500;
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(100);
    clamp.clampDown();
    intake.setTarget(600);
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    boomerAng = true;
    driveMode = 1;
    setTargetPos(3*24+7, 2*24+10, -35);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(12, 1000);
    maxMoveSpeed = 300;
    intake.setTarget(0);
    untilTargetPos(3, 1000);
    turn(-35, odomTPID, 500, 0, 0.5);

    doinkerRight.doinkerDown();
    untilDelay(250, true);
    maxMoveSpeed = 600;
    turn(-25, odomTPID, 1000, 0, 0.5);
    move(6, odomMPID, odomTPID, 500, 0, 1);
    doinkerLeft.doinkerDown();
    untilDelay(500, true);

    boomerAng = true;
    driveMode = 2;
    setTargetPos(4*24-6, 1*24+3, 180);
    maxMoveSpeed = 200;
    untilTargetPos(16, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);
    intake.setTarget(600);
    doinkerLeft.doinkerUp();
    doinkerRight.doinkerUp();
    untilDelay(250, true);
    // move(4.5, odomMPID, odomTPID, 500, 0, 3);

    boomerAng = false;
    driveMode = 1;
    setTargetPos(4*24-6, 1*24+16, 45);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    boomerAng = true;
    driveMode = 1;
    setTargetPos(5*24+3, 2*24, 90);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);

    lift.target = 19000;
    driveMode = 1;
    // boomerAng = true;
    // setTargetPos(144-15, 15, 135);
    // maxMoveSpeed = 450;
    // untilTargetPos(15, 1000);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 1000);
    boomerAng = false;
    setTargetPos(144-3, 3, 135);
    maxMoveSpeed = 450;
    untilTargetPos(15, 1000);
    intake.setTarget(600, 0);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 1000);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilTargetPos(1, 1000, true);
    minMoveSpeed = 0;
    maxTurnSpeed = 600;
    botMove(10, 450);
    intake.setTarget(600);
    untilDelay(250, true);
    move(-4.5, odomMPID, odomTPID, 500);
    untilDelay(250, true);
    intake.intakeUp();
    untilDelay(125, true);
    intake.setTarget(600, 0);
    maxMoveSpeed = 600;
    move(10, odomMPID, noPID, 750);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(250, true);
    move(-15, odomMPID, odomTPID, 1000, 0, 3);
    doinkerRight.doinkerDown();
    move(20, odomMPID, noPID, 1000, 0, 3);
    turn(45, turnPID2, 1000, 0, 15);
    // untilDelay(1000, true);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24, 2*24, 0);
    maxMoveSpeed = 300;
    untilTargetH(15, 1000);
    doinkerRight.doinkerUp();
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    clamp.clampUp();
    lift.target = 500;

    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(4*24-8, 2*24+8, -45);
    // maxMoveSpeed = 600;
    // untilTargetPos(24, 2000);
    // untilTargetPos(3, 2000);
    // untilDelay(2000, false);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start-500));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void positiveBluePreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(2*24+6.5, 1*24-7.5);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    driveDisabled = true;
    drive.stop();
    lift.resetPosition(0);
    lift.reset = true;

    lift_task.suspend();
    lift.coast();
    lift.stop();

    untilKeyPress();

    liftMode = 1;
    lift.target = 2300;
    lift.hold();
    lift_task.resume();
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

/*
void positiveBlueAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    lift.target = 70000;
    maxMoveSpeed = 450;
    move(positionError(3*24, 1)*cos(headingError(3*24, 1)*RADIANS_DEGREE)-12, movePID3, turnPID, 750);
    untilDelay(100, true);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24, 2*24, 0);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilClampProx(2000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    intake.setTarget(600);
    // driveMode = 1;
    // setTargetPos(144-(3*24), 1*24, 135);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000);
    // intake.intakeUp();
    // maxMoveSpeed = 600;
    // untilTargetPos(5, 2000);
    // intake.intakeDown();
    // untilDelay(250, true);

    // driveMode = 2;
    // setTargetPos(144-(4*24), 2*24, -45);
    // maxMoveSpeed = 300;
    // untilTargetPos(5, 2000);

    driveMode = 1;
    setTargetPos(1*24-3, 2*24-3, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = false;
    setTargetPos(24, 24-2, -135);
    maxMoveSpeed = 0;
    untilTargetH(30, 1000);
    maxMoveSpeed = 450;
    // untilTargetPos(16, 1500);
    // intake.intakeUp();
    untilTargetPos(3, 2000);
    intake.intakeUp();
    turn(heading(3, 3), odomTPID, 750, 0, 0.5);
    intake.setTarget(600, 0);
    boomerAng = false;
    setTargetPos(3, 3, -135);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilTargetPos(1, 750, true, 5);
    turn(-135, odomTPID, 750, 0, 0.5);
    maxTurnSpeed = 0;
    intake.intakeDown();
    intake.setTarget(600);
    untilDelay(750, true);
    botMove(-10, 150);
    untilDelay(250, true);
    intake.setTarget(600, 0);
    setTargetPos(3, 3, -135);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilTargetPos(1, 500, true, 5);
    minMoveSpeed = 0;
    intake.setTarget(600);
    untilDelay(250, true);
    botMove(-10, 450);
    maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(2*24+8, 2*24+14, 20);
    maxMoveSpeed = 600;
    untilTargetPos(36, 2000);
    tipper.tipperDown();
    untilTargetPos(3, 2000);
    untilDelay(250, false);
    doinker.doinkerDown();
    move(-20);
    doinker.doinkerUp();
    boomerAng = true;
    setTargetPos(144-(4*24-8), 2*24+8, 45);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    // untilDelay(2000, false);
    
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

void positiveBlueAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    liftMode = 0;
    lift.target = 0;

    // boomerAng = false;
    // lift.target = 20000;
    // maxMoveSpeed = 450;
    // move(6, movePID, turnPID, 1000, 0, 2);
    // driveDisabled = true;
    // // untilLFTPos(250, 500, 0, true, 5);
    // untilDelay(100, true);
    // driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(4*24), 2*24, 0);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
    lift.target = 500;
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(100);
    clamp.clampDown();
    intake.setTarget(600);
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    boomerAng = true;
    driveMode = 1;
    setTargetPos(144-(3*24+7), 2*24+10, 35);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(12, 1000);
    maxMoveSpeed = 300;
    intake.setTarget(0);
    untilTargetPos(3, 1000);
    turn(35, odomTPID, 500, 0, 0.5);

    doinkerLeft.doinkerDown();
    untilDelay(250, true);
    maxMoveSpeed = 600;
    turn(25, odomTPID, 1000, 0, 0.5);
    move(6, odomMPID, odomTPID, 500, 0, 1);
    doinkerRight.doinkerDown();
    untilDelay(500, true);

    boomerAng = true;
    driveMode = 2;
    setTargetPos(144-(4*24-6), 1*24+3, 180);
    maxMoveSpeed = 200;
    untilTargetPos(16, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);
    intake.setTarget(600);
    doinkerLeft.doinkerUp();
    doinkerRight.doinkerUp();
    untilDelay(250, true);
    // move(4.5, odomMPID, odomTPID, 500, 0, 3);

    boomerAng = false;
    driveMode = 1;
    setTargetPos(144-(4*24-6), 1*24+16,-45);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    boomerAng = true;
    driveMode = 1;
    setTargetPos(144-(5*24+3), 2*24, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);

    lift.target = 19000;
    driveMode = 1;
    // boomerAng = true;
    // setTargetPos(144-15, 15, 135);
    // maxMoveSpeed = 450;
    // untilTargetPos(15, 1000);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 1000);
    boomerAng = false;
    setTargetPos(3, 3, -135);
    maxMoveSpeed = 450;
    untilTargetPos(15, 1000);
    intake.setTarget(600, 0);
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 1000);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilTargetPos(1, 1000, true);
    minMoveSpeed = 0;
    maxTurnSpeed = 600;
    botMove(10, 450);
    intake.setTarget(600);
    untilDelay(250, true);
    move(-4.5, odomMPID, odomTPID, 500);
    untilDelay(250, true);
    intake.intakeUp();
    untilDelay(125, true);
    intake.setTarget(600, 0);
    maxMoveSpeed = 600;
    move(10, odomMPID, noPID, 750);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(250, true);
    move(-15, odomMPID, odomTPID, 1000, 0, 3);
    doinkerLeft.doinkerDown();
    move(20, odomMPID, noPID, 1000, 0, 3);
    turn(-45, turnPID2, 1000, 0, 15);
    // untilDelay(1000, true);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24, 0);
    maxMoveSpeed = 300;
    untilTargetH(15, 1000);
    doinkerLeft.doinkerUp();
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    clamp.clampUp();
    lift.target = 500;

    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(4*24-8, 2*24+8, -45);
    // maxMoveSpeed = 600;
    // untilTargetPos(24, 2000);
    // untilTargetPos(3, 2000);
    // untilDelay(2000, false);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start-500));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void negativeRedPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(2*24+6.5, 1*24-7.5);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    driveDisabled = true;
    drive.stop();

    lift_task.suspend();
    lift.coast();
    lift.stop();

    untilKeyPress();

    liftMode = 1;
    lift.target = 2300;
    lift.hold();
    lift_task.resume();
    // lift.reset = false;
    // maxMoveSpeed = 300;
    // move(-12, movePID, turnPID, 0, 500, 0.1);
    // driveMode = 1;
    // setTargetPos(3*24, 1);
    // liftMode = 1;
    // lift.target = 2300;
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000, 1000);
    // // intake.setTarget(600);
    // intake.antiStall = false;
    // maxMoveSpeed = 300;
    // move(11, movePID, turnPID, 0, 500, 0.1);
    // intake.setTarget(0);
    // intake.antiStall = true;
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void negativeRedAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    liftMode = 0;

    boomerAng = false;
    lift.target = 20000;
    maxMoveSpeed = 450;
    move(4.5, movePID, turnPID, 1250);
    // untilLFTPos(250, 500, 0, true, 5);
    untilDelay(100, true);
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(4*24), 2*24, 0);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
    lift.target = 10000;
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(100);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = false;
    boomerAng = true;
    setTargetPos(1*24+8, 3*24-9, -90);
    maxMoveSpeed = 0;
    untilTargetH(30, 400);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(7.5, 750);
    boomerAng = true;
    setTargetPos(1*24-14, 3*24-9.5, -90);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000, true);
    untilDelay(125, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(4*24), 2*24+6);
    maxMoveSpeed = 600;
    untilTargetPos(7.5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(5*24), 2*24, -90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 1000);

    lift.target = 19000;
    driveMode = 1;
    boomerAng = true;
    setTargetPos(15, 15, -135);
    maxMoveSpeed = 450;
    untilTargetPos(15, 1000);
    // intake.intakeUp();
    maxMoveSpeed = 300;
    untilTargetPos(3, 1000);
    intake.setTarget(600, 0);
    boomerAng = false;
    setTargetPos(3, 3, -135);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilTargetPos(1, 500, true);
    minMoveSpeed = 0;
    maxTurnSpeed = 600;
    // turn(-135, odomTPID, 750, 0, 0.5);
    intake.intakeDown();
    botMove(10, 450);
    // move(5, odomMPID, odomTPID, 1000);
    intake.setTarget(600);
    untilDelay(250, true);
    move(-4.5, odomMPID, odomTPID, 500);
    untilDelay(250, true);
    intake.intakeUp();
    untilDelay(125, true);
    intake.setTarget(600, 0);
    move(5.5, odomMPID, odomTPID, 500);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(250, true);
    move(-14, odomMPID, odomTPID, 1000);
    // intake.setTarget(600, 0);
    // setTargetPos(3, 3, -135);
    // maxMoveSpeed = 450;
    // minMoveSpeed = 450;
    // maxTurnSpeed = 0;
    // untilTargetPos(1, 500, true);
    // minMoveSpeed = 0;
    // intake.setTarget(600);
    // untilDelay(250, true);
    // maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*24-8, 24, 90);
    // intake.setTarget(0, 600);
    maxMoveSpeed = 300;
    untilTargetH(15, 1000);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    intake.intakeUp();
    untilTargetPos(24, 2000);
    lift.target = 500;
    maxMoveSpeed = 200;
    untilTargetPos(3, 2000);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(125, false);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*24, 1*24+16, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 1000, true);
    botMove(12, 200);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start - 500));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void negativeBluePreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(144-(2*24+6.5), 1*24-7.5);
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    driveDisabled = true;
    drive.stop();
    lift.resetPosition(0);
    lift.reset = true;

    lift_task.suspend();
    lift.coast();
    lift.stop();

    untilKeyPress();

    liftMode = 1;
    lift.target = 2300;
    lift.hold();
    lift_task.resume();
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void negativeBlueAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    liftMode = 0;

    boomerAng = false;
    lift.target = 20500;
    maxMoveSpeed = 450;
    move(6, movePID, turnPID, 1250, 0, 2);
    // untilLFTPos(250, 500, 0, true, 5);
    untilDelay(100, true);
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24, 0);
    maxMoveSpeed = 450;
    minMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
    lift.target = 10000;
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = false;
    boomerAng = true;
    setTargetPos(144-(1*24+8), 3*24-9, 90);
    maxMoveSpeed = 0;
    untilTargetH(30, 400);
    // doinkerLeft.doinkerDown();
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(7.5, 750);
    boomerAng = true;
    setTargetPos(144-(1*24-14), 3*24-9.5, 90);
    maxMoveSpeed = 300;
    untilTargetPos(7.5, 750);
    // doinkerLeft.doinkerUp();
    untilTargetPos(3, 1250, true);
    untilDelay(125, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24+6);
    doinkerLeft.doinkerDown();
    maxMoveSpeed = 600;
    untilTargetPos(7.5, 1000);
    doinkerLeft.doinkerUp();

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24, 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(3, 1000);

    lift.target = 19000;
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(15), 15, 135);
    maxMoveSpeed = 450;
    untilTargetPos(15, 1000);
    // intake.intakeUp();
    // maxMoveSpeed = 300;
    untilTargetPos(3, 1000);
    intake.setTarget(600, 0);
    boomerAng = false;
    setTargetPos(144-(3), 3, 135);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilTargetPos(1, 500, true, 5);
    minMoveSpeed = 0;
    maxTurnSpeed = 600;
    // turn(-135, odomTPID, 750, 0, 0.5);
    intake.intakeDown();
    botMove(10, 450);
    // move(5, odomMPID, odomTPID, 1000);
    intake.setTarget(600);
    untilDelay(250, true);
    move(-6, odomMPID, odomTPID, 500, 2);
    untilDelay(250, true);
    intake.intakeUp();
    untilDelay(125, true);
    intake.setTarget(600, 0);
    // move(5.5, odomMPID, odomTPID, 500);
    boomerAng = false;
    setTargetPos(144-(3), 3, 135);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilTargetPos(1, 500, true, 5);
    minMoveSpeed = 0;
    maxTurnSpeed = 600;
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(250, true);
    move(-10, odomMPID, odomTPID, 750, 0, 3);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24-8), 24, -90);
    // intake.setTarget(0, 600);
    maxMoveSpeed = 300;
    untilTargetH(15, 1000);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    intake.intakeUp();
    untilTargetPos(24, 2000);
    lift.target = 500;
    maxMoveSpeed = 200;
    untilTargetPos(3, 2000);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(125, false);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24), 1*24+16, 0);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 1000, true);
    botMove(12, 200);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start - 500));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void AWPRedPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(2*24+6.5, 1*24-7.5);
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
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void AWPRedAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    maxMoveSpeed = 450;
    lift.target = 60000;
    move(positionError(3*24, 1)*cos(headingError(3*24, 1)*RADIANS_DEGREE)-12, movePID3, turnPID, 1000);
    untilDelay(100, true);
    // driveDisabled = true;
    // untilLFTPos(5000, 1000, 0, true, 5);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(4*24), 2*24, 0);
    // maxTurnSpeed = 0;
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(100);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(xPos+25, yPos+200);
    maxMoveSpeed = 0;
    untilTargetH(30, 350);
    boomerAng = true;
    setTargetPos(1*24+8, 3*24-9, -90);
    maxMoveSpeed = 0;
    untilTargetH(30, 400);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(7.5, 750);
    boomerAng = true;
    setTargetPos(1*24-12, 3*24-9.5, -90);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000, true);
    untilDelay(250, false);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24, 150);
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);

    // driveMode = 2;
    // boomerAng = false;
    // setTargetPos(2*24, 2*24);
    // maxMoveSpeed = 600;
    // untilTargetPos(5, 1000);

    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(1*24, 2*24, -90);
    // maxMoveSpeed = 600;
    // untilTargetPos(3, 2000);

    // center stack
    intake.intakeSortMode = 0;
    driveMode = 1;
    boomerAng = true;
    setTargetPos(4*24+6, 24-2, 90);
    maxMoveSpeed = 300;
    untilTargetH(15, 1000);
    maxMoveSpeed = 600;
    untilTargetPos(50, 1000);
    maxMoveSpeed = 200;
    untilTargetPos(30, 500);
    clamp.clampUp();
    intake.setTarget(450, 600);
    maxMoveSpeed = 200;
    untilTargetPos(24, 500);
    intake.intakeSort = false;
    untilTargetPos(12, 2500);
    untilINTHopper(1000);
    intake.setTarget(0, 600);
    move(12, odomMPID, odomTPID, 750, 0, 0.5);
    // intake.intakeSortMode = 0;
    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(4*24+12, 24-2, 90);
    // maxMoveSpeed = 300;
    // untilTargetH(15, 1000);
    // maxMoveSpeed = 600;
    // untilTargetPos(40, 1000);
    // intake.setTarget(600);
    // maxMoveSpeed = 200;
    // untilTargetPos(12, 3000);
    // // untilINTHopper(1000);
    // // intake.setTarget(0, 600);
    // move(12, odomMPID, odomTPID, 750, 0, 0.5);
    // setTargetPos(xPos+200, yPos+200);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 1000);
    // clamp.clampUp();
    // intake.setTarget(0, 600);

    // driveMode = 1;
    // boomerAng = false;
    // untilDelay(500, true);
    // setTargetPos(xPos-200, yPos);
    // maxMoveSpeed = 0;
    // untilTargetH(15, 1000);
    // untilDelay(500, true);
    // clamp.clampUp();

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24, 0);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilClampProx(2000);
    intake.intakeSort = true;
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24+12, 2*24, 90);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    untilDelay(250, true);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000, true);
    move(-12, odomMPID, odomTPID, 1000, 0, 3);

    // tipper.tipperUp();
    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(6*24-12, 14, 135);
    // maxMoveSpeed = 450;
    // untilTargetPos(3, 2500);
    // intake.setTarget(600, 0);
    // turn(135, turnPID2, 500, 0, 2.5);
    // botMove(10, 150);
    // intake.setTarget(600);
    // // botMove(-4, 100);
    // // botMove(-3, 25);
    // // maxMoveSpeed = 75;
    // move(-6.5, odomMPID, odomTPID, 1000, 0, 0.25);
    // botMove(-5, 300);
    // untilDelay(250, true);
    // intake.intakeUp();
    // untilDelay(100, true);
    // intake.setTarget(600, 0);
    // botMove(15, 450);
    // intake.setTarget(600);
    // intake.intakeDown();
    // untilDelay(500, true);
    // tipper.tipperDown();

    // driveMode = 2;
    // boomerAng = true;
    // setTargetPos(4*24-6, 2*24+6, -45);
    // maxMoveSpeed = 600;
    // untilTargetPos(24, 1000);
    // intake.setTarget(0, 600);
    // untilTargetPos(3, 1000);
    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*24+6, 2*24, -90);
    // intake.setTarget(0, 600);
    untilTargetPos(15, 1000);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000, true);
    // botMove(30, 300);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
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
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(144-(2*24+6.5), 1*24-7.5);
    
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
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void AWPBlueAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    maxMoveSpeed = 450;
    lift.target = 60000;
    move(positionError(3*24, 1)*cos(headingError(3*24, 1)*RADIANS_DEGREE)-12, movePID3, turnPID, 1000);
    untilDelay(100, true);
    // driveDisabled = true;
    // untilLFTPos(5000, 1000, 0, true, 5);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24, 0);
    // maxTurnSpeed = 0;
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-4000);
    drive.moveVoltageRight(-4000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-4000);
    drive.moveVoltageRight(-4000);
    pros::delay(100);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(xPos-25, yPos+200);
    maxMoveSpeed = 0;
    untilTargetH(30, 350);
    boomerAng = true;
    setTargetPos(144-(1*24+8), 3*24-8, 90);
    maxMoveSpeed = 0;
    untilTargetH(30, 400);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(7.5, 750);
    boomerAng = true;
    setTargetPos(144-(1*24-12), 3*24-8.5, 90);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000, true);
    untilDelay(250, false);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(1*24), 2*24, -150);
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);

    // center stack
    intake.intakeSortMode = 0;
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(4*24+6), 24-2, -90);
    maxMoveSpeed = 300;
    untilTargetH(15, 1000);
    // maxMoveSpeed = 600;
    untilTargetPos(50, 1000);
    maxMoveSpeed = 200;
    untilTargetPos(30, 500);
    clamp.clampUp();
    intake.setTarget(450, 600);
    maxMoveSpeed = 200;
    untilTargetPos(24, 500);
    intake.intakeSort = false;
    untilTargetPos(12, 2500);
    untilINTHopper(1000);
    intake.setTarget(0, 600);
    move(12, odomMPID, odomTPID, 750, 0, 0.5);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24, 2*24, 0);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilClampProx(2000);
    intake.intakeSort = true;
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(5*24+12), 2*24, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    untilDelay(250, true);
    intake.setTarget(600);                          
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000, true);
    move(-12, odomMPID, odomTPID, 1000, 0, 3);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(3*24+6), 2*24, 90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    intake.setTarget(600);
    maxMoveSpeed = 400;
    untilTargetPos(3, 2000, true);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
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
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(4*24-6.5, 1*24-7.5);

    lift.target = 60000;
    driveMode = 1;
    setTargetPos(4*24+6, 23);
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 1000);
    maxMoveSpeed = 3000;
    untilTargetPos(3, 2000);
    untilDelay(500, true);
    lift.target = 0;
    
    driveMode = 1;
    setTargetPos(5*24+3, 3*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 2000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

/*
void positiveRedElimsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();

    lift.reset = false;
    intake.setTarget(0, 600);
    driveMode = 1;
    boomerAng = true;
    tipper.tipperUp();
    move(positionError(144-(1*24-2), 3*24)-6, odomMPID, odomTPID, 1250, 0, 10);
    tipper.tipperDown();
    untilDelay(250, true);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-(2*24-3), 1*24+6, -150);
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    untilTargetPos(3);
    tipper.tipperUp();
    maxMoveSpeed = 600;
    minMoveSpeed = 0;
    move(-5, movePID, turnPID, 1000, 0, 1);
    move(-7.5, movePID, turnPID, 1000, 0, 1);

    turn(drive.getHeading() + 180, turnPID, 2000);
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    untilClampProx(750);
    if (clamp.getProx() > 240) {
        pros::delay(200);
        clamp.clampDown();
        minMoveSpeed = 0;
        drive.moveVoltageLeft(-6000);
        drive.moveVoltageRight(-6000);
        pros::delay(50);
        driveDisabled = false;
        maxTurnSpeed = 600;
        odomMPID.setTo(movePID2);
        odomTPID.setTo(turnPID2);

        intake.setTarget(600);
        boomerAng = true;
        driveMode = 1;
        setTargetPos(144-(2*24+6), 1*24-8, -30);
        maxMoveSpeed = 450;
        untilTargetPos(5, 2000);
        clamp.clampUp();
        intake.setTarget(0);
        botMove(5, 200);
    }

    driveDisabled = false;
    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24+1, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    // maxTurnSpeed = 0;
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilClampProx(2000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(24), 24, 135);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.setTarget(600);
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);
    boomerAng = false;
    setTargetPos(144-(3), 3, 135);
    intake.setTarget(600, 0);
    intake.intakeUp();
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilTargetPos(1, 1000, true, 5);
    maxTurnSpeed = 600;
    turn(135, odomTPID, 750, 0, 0.5);
    intake.intakeDown();
    intake.setTarget(600);
    botMove(-2, 150);
    untilDelay(750, true);
    botMove(-8, 150);
    intake.setTarget(600, 0);
    setTargetPos(144-(3), 3, 135);
    maxMoveSpeed = 450;
    minMoveSpeed = 450;
    maxTurnSpeed = 0;
    untilTargetPos(1, 500, true, 5);
    minMoveSpeed = 0;
    intake.setTarget(600);
    untilDelay(250, true);
    maxTurnSpeed = 600;
    botMove(-5, 300);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(144-(24-3), 2*24+3);
    maxMoveSpeed = 0;
    untilTargetH(45, 1000);
    doinker.doinkerUp();
    untilTargetH(5, 1000);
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
*/
void positiveRedElimsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();

    lift.reset = false;
    intake.setTarget(0, 600);
    intake.intakeUp();
    driveMode = 1;
    boomerAng = true;
    tipper.tipperUp();
    move(positionError(5*24+3, 3*24)-6, odomMPID, odomTPID, 1250, 0, 10);
    tipper.tipperDown();
    untilDelay(250, true);
    intake.intakeDown();

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(2*24-10), 1*24+6, -150);
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    untilTargetPos(5);
    tipper.tipperUp();
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    move(-6, movePID, turnPID, 1000, 0, 3);
    minMoveSpeed = 0;
    move(-7.5, movePID, turnPID, 1000, 0, 1);

    double h = drive.getHeading() + 180;
    bool clamped = false;
    turn(90, turnPID, 2000);
    untilDelay(125, true);
    setPos(xPos, (7+drive.getDistanceR()*INCH_MM)*cos(headingError(90)*RADIANS_DEGREE));
    untilDelay(125, true);
    turn(h, turnPID, 2000);
    // untilDelay(125, true);
    // setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    // untilDelay(125, true);
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    untilClampProx(800);
    if (clamp.getProx() > 240) {
        clamped = true;
        pros::delay(200);
        clamp.clampDown();
        minMoveSpeed = 0;
        drive.moveVoltageLeft(-6000);
        drive.moveVoltageRight(-6000);
        pros::delay(50);
        driveDisabled = false;
        maxTurnSpeed = 600;
        odomMPID.setTo(movePID2);
        odomTPID.setTo(turnPID2);

        intake.setTarget(600);
        boomerAng = true;
        driveMode = 1;
        setTargetPos(144-(2*24), 1*24-8, -30);
        maxMoveSpeed = 450;
        untilTargetPos(5, 2000);
        clamp.clampUp();
        intake.setTarget(0);
        botMove(5, 200);
    } else {
        move(8, odomMPID, odomTPID, 1000, 0, 2);
    }

    driveDisabled = false;
    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24+1, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDelay(500, false);
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    untilClampProx(1000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(24), 24, 135);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    untilDelay(250, true);
    // if (clamped) {
        boomerAng = false;
        // setTargetPos(144-(3), 3, 135);
        // intake.setTarget(600, 0);
        // intake.intakeUp();
        // maxMoveSpeed = 300;
        // minMoveSpeed = 300;
        // maxTurnSpeed = 0;
        // untilTargetPos(1, 1000, true, 5);
        // maxTurnSpeed = 600;
        // turn(135, odomTPID, 750, 0, 0.5);
        // intake.intakeDown();
        // intake.setTarget(600);
        // botMove(-2, 150);
        // untilDelay(750, true);
        // botMove(-8, 150);
        intake.setTarget(600, 0);
        setTargetPos(144-(0), 0, 135);
        maxMoveSpeed = 300;
        minMoveSpeed = 300;
        untilDelay(250, false);
        maxTurnSpeed = 0;
        untilTargetPos(1, 500, true, 5);
        intake.setTarget(0, 600);
        maxMoveSpeed = 450;
        minMoveSpeed = 450;
        untilDelay(750, false);
        maxTurnSpeed = 600;
        minMoveSpeed = 0;
        maxMoveSpeed = 100;
        move(-10, odomMPID, odomTPID, 3000, 0, 3);
        // intake.setTarget(0, 600);
    // } else {
    //     boomerAng = false;
    //     setTargetPos(144-(0), 0, 135);
    //     intake.setTarget(600, 0);
    //     intake.intakeUp();
    //     maxMoveSpeed = 300;
    //     minMoveSpeed = 300;
    //     untilDelay(250, false);
    //     maxTurnSpeed = 0;
    //     untilTargetPos(1, 500, true, 5);
    //     maxTurnSpeed = 600;
    //     turn(135, odomTPID, 750, 0, 0.5);
    //     intake.intakeDown();
    //     intake.setTarget(600);
    //     untilDelay(750, true);
    //     maxTurnSpeed = 600;
    //     minMoveSpeed = 0;
    //     maxMoveSpeed = 150;
    //     move(-10, odomMPID, odomTPID, 3000, 0, 3);

    //     intake.setTarget(600, 0);
    //     setTargetPos(144-(0), 0, 135);
    //     maxMoveSpeed = 300;
    //     minMoveSpeed = 300;
    //     maxTurnSpeed = 0;
    //     untilTargetPos(1, 500, true, 5);
    //     intake.setTarget(0, 600);
    //     maxMoveSpeed = 450;
    //     minMoveSpeed = 450;
    //     untilDelay(250, false);
    //     maxTurnSpeed = 600;
    //     minMoveSpeed = 0;
    //     maxMoveSpeed = 100;
    //     move(-10, odomMPID, odomTPID, 3000, 0, 3);
    // }

    driveMode = 1;
    boomerAng = false;
    setTargetPos(144-(24-6), 2*24+6);
    maxMoveSpeed = 0;
    untilTargetH(45, 1000);
    doinkerRight.doinkerUp();
    untilTargetH(15, 1000);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    untilTargetPos(24, 2000);
    // tipper.tipperDown();
    untilTargetPos(3, 2000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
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
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(144-(4*24-6.5), 1*24-7.5);

    lift.target = 60000;
    driveMode = 1;
    setTargetPos(144-(4*24+6), 23);
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 1000);
    maxMoveSpeed = 3000;
    untilTargetPos(3, 2000);
    untilDelay(500, true);
    lift.target = 0;
    
    driveMode = 1;
    setTargetPos(144-(5*24+3), 3*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 2000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void positiveBlueElimsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();

    lift.reset = false;
    intake.setTarget(0, 600);
    intake.intakeUp();
    driveMode = 1;
    boomerAng = true;
    tipper.tipperUp();
    move(positionError(1*24-3, 3*24)-6, odomMPID, odomTPID, 1250, 0, 10);
    tipper.tipperDown();
    untilDelay(250, true);
    intake.intakeDown();

    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24-10, 1*24+6, 150);
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    untilTargetPos(5);
    tipper.tipperUp();
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    move(-6, movePID, turnPID, 1000, 0, 3);
    minMoveSpeed = 0;
    move(-7.5, movePID, turnPID, 1000, 0, 1);


    double h = drive.getHeading() + 180;
    bool clamped = false;
    turn(-90, turnPID, 2000);
    untilDelay(125, true);
    setPos(xPos, (7+drive.getDistanceL()*INCH_MM)*cos(headingError(-90)*RADIANS_DEGREE));
    untilDelay(125, true);
    turn(h, turnPID, 2000);
    // untilDelay(125, true);
    // setPos((7+drive.getDistanceR())*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    // untilDelay(125, true);
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    untilClampProx(800);
    if (clamp.getProx() > 240) {
        clamped = true;
        pros::delay(200);
        clamp.clampDown();
        minMoveSpeed = 0;
        drive.moveVoltageLeft(-6000);
        drive.moveVoltageRight(-6000);
        pros::delay(50);
        driveDisabled = false;
        maxTurnSpeed = 600;
        odomMPID.setTo(movePID2);
        odomTPID.setTo(turnPID2);

        intake.setTarget(600);
        boomerAng = true;
        driveMode = 1;
        setTargetPos(2*24, 1*24-8, 30);
        maxMoveSpeed = 450;
        untilTargetPos(5, 2000);
        clamp.clampUp();
        intake.setTarget(0);
        botMove(5, 200);
    } else {
        move(8, odomMPID, odomTPID, 1000, 0, 2);
    }

    driveDisabled = false;
    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24, 2*24+1, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDelay(500, false);
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    untilClampProx(1000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(24, 24, -135);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    untilDelay(250, true);
    // if (clamped) {
        boomerAng = false;
        intake.setTarget(600, 0);
        setTargetPos(0, 0, -135);
        maxMoveSpeed = 300;
        minMoveSpeed = 300;
        untilDelay(250, false);
        maxTurnSpeed = 0;
        untilTargetPos(1, 500, true, 5);
        intake.setTarget(0, 600);
        maxMoveSpeed = 450;
        minMoveSpeed = 450;
        untilDelay(750, false);
        maxTurnSpeed = 600;
        minMoveSpeed = 0;
        maxMoveSpeed = 100;
        move(-10, odomMPID, odomTPID, 3000, 0, 3);
    // } else {
    //     boomerAng = false;
    //     setTargetPos(0, 0, -135);
    //     intake.setTarget(600, 0);
    //     intake.intakeUp();
    //     maxMoveSpeed = 300;
    //     minMoveSpeed = 300;
    //     untilDelay(250, false);
    //     maxTurnSpeed = 0;
    //     untilTargetPos(1, 500, true, 5);
    //     maxTurnSpeed = 600;
    //     turn(135, odomTPID, 750, 0, 0.5);
    //     intake.intakeDown();
    //     intake.setTarget(600);
    //     untilDelay(750, true);
    //     maxTurnSpeed = 600;
    //     minMoveSpeed = 0;
    //     maxMoveSpeed = 150;
    //     move(-10, odomMPID, odomTPID, 3000, 0, 3);

    //     intake.setTarget(600, 0);
    //     setTargetPos(0, 0, -135);
    //     maxMoveSpeed = 300;
    //     minMoveSpeed = 300;
    //     maxTurnSpeed = 0;
    //     untilTargetPos(1, 500, true, 5);
    //     intake.setTarget(0, 600);
    //     maxMoveSpeed = 450;
    //     minMoveSpeed = 450;
    //     untilDelay(250, false);
    //     maxTurnSpeed = 600;
    //     minMoveSpeed = 0;
    //     maxMoveSpeed = 100;
    //     move(-10, odomMPID, odomTPID, 3000, 0, 3);
    // }

    driveMode = 1;
    boomerAng = false;
    setTargetPos(24-6, 2*24+6);
    maxMoveSpeed = 0;
    untilTargetH(45, 1000);
    doinkerRight.doinkerUp();
    untilTargetH(15, 1000);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    untilTargetPos(24, 2000);
    // tipper.tipperDown();
    untilTargetPos(3, 2000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}


void positiveRedRushPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(4*24-6.5, 1*24-7.5);

    lift.target = 60000;
    driveMode = 1;
    setTargetPos(4*24+6, 23);
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 1000);
    maxMoveSpeed = 3000;
    untilTargetPos(3, 2000);
    untilDelay(500, true);
    lift.target = 0;
    
    driveMode = 1;
    setTargetPos(5*24+3, 3*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 2000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void positiveRedRushAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();

    lift.reset = false;
    intake.setTarget(0, 600);
    intake.intakeUp();
    driveMode = 1;
    boomerAng = true;
    tipper.tipperUp();
    move(positionError(5*24+3, 3*24)-6, odomMPID, odomTPID, 1250, 0, 10);
    tipper.tipperDown();
    untilDelay(250, true);
    intake.intakeDown();

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(2*24-10), 1*24+6, -150);
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    untilTargetPos(5);
    tipper.tipperUp();
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    move(-6, movePID, turnPID, 1000, 0, 3);
    minMoveSpeed = 0;
    move(-7.5, movePID, turnPID, 1000, 0, 1);

    double h = drive.getHeading() + 180;
    bool clamped = false;
    turn(90, turnPID, 2000);
    untilDelay(125, true);
    setPos(xPos, (7+drive.getDistanceR()*INCH_MM)*cos(headingError(90)*RADIANS_DEGREE));
    untilDelay(125, true);
    turn(h, turnPID, 2000);
    // untilDelay(125, true);
    // setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    // untilDelay(125, true);
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    untilClampProx(800);
    if (clamp.getProx() > 240) {
        clamped = true;
        pros::delay(200);
        clamp.clampDown();
        minMoveSpeed = 0;
        drive.moveVoltageLeft(-6000);
        drive.moveVoltageRight(-6000);
        pros::delay(50);
        driveDisabled = false;
        maxTurnSpeed = 600;
        odomMPID.setTo(movePID2);
        odomTPID.setTo(turnPID2);

        intake.setTarget(600);
        boomerAng = true;
        driveMode = 1;
        setTargetPos(144-(2*24), 1*24-8, -30);
        maxMoveSpeed = 450;
        untilTargetPos(5, 2000);
        clamp.clampUp();
        intake.setTarget(0);
        botMove(5, 200);
    } else {
        move(8, odomMPID, odomTPID, 1000, 0, 2);
    }

    driveDisabled = false;
    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24+1, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDelay(500, false);
    driveDisabled = true;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    untilClampProx(1000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(24), 24, 135);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    untilDelay(250, true);
    // if (clamped) {
        boomerAng = false;
        // setTargetPos(144-(3), 3, 135);
        // intake.setTarget(600, 0);
        // intake.intakeUp();
        // maxMoveSpeed = 300;
        // minMoveSpeed = 300;
        // maxTurnSpeed = 0;
        // untilTargetPos(1, 1000, true, 5);
        // maxTurnSpeed = 600;
        // turn(135, odomTPID, 750, 0, 0.5);
        // intake.intakeDown();
        // intake.setTarget(600);
        // botMove(-2, 150);
        // untilDelay(750, true);
        // botMove(-8, 150);
        intake.setTarget(600, 0);
        setTargetPos(144-(0), 0, 135);
        maxMoveSpeed = 300;
        minMoveSpeed = 300;
        untilDelay(250, false);
        maxTurnSpeed = 0;
        untilTargetPos(1, 500, true, 5);
        intake.setTarget(0, 600);
        maxMoveSpeed = 450;
        minMoveSpeed = 450;
        untilDelay(750, false);
        maxTurnSpeed = 600;
        minMoveSpeed = 0;
        maxMoveSpeed = 100;
        move(-10, odomMPID, odomTPID, 3000, 0, 3);
        // intake.setTarget(0, 600);
    // } else {
    //     boomerAng = false;
    //     setTargetPos(144-(0), 0, 135);
    //     intake.setTarget(600, 0);
    //     intake.intakeUp();
    //     maxMoveSpeed = 300;
    //     minMoveSpeed = 300;
    //     untilDelay(250, false);
    //     maxTurnSpeed = 0;
    //     untilTargetPos(1, 500, true, 5);
    //     maxTurnSpeed = 600;
    //     turn(135, odomTPID, 750, 0, 0.5);
    //     intake.intakeDown();
    //     intake.setTarget(600);
    //     untilDelay(750, true);
    //     maxTurnSpeed = 600;
    //     minMoveSpeed = 0;
    //     maxMoveSpeed = 150;
    //     move(-10, odomMPID, odomTPID, 3000, 0, 3);

    //     intake.setTarget(600, 0);
    //     setTargetPos(144-(0), 0, 135);
    //     maxMoveSpeed = 300;
    //     minMoveSpeed = 300;
    //     maxTurnSpeed = 0;
    //     untilTargetPos(1, 500, true, 5);
    //     intake.setTarget(0, 600);
    //     maxMoveSpeed = 450;
    //     minMoveSpeed = 450;
    //     untilDelay(250, false);
    //     maxTurnSpeed = 600;
    //     minMoveSpeed = 0;
    //     maxMoveSpeed = 100;
    //     move(-10, odomMPID, odomTPID, 3000, 0, 3);
    // }

    driveMode = 1;
    boomerAng = false;
    setTargetPos(144-(24-6), 2*24+6);
    maxMoveSpeed = 0;
    untilTargetH(45, 1000);
    doinkerRight.doinkerUp();
    untilTargetH(15, 1000);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    untilTargetPos(24, 2000);
    // tipper.tipperDown();
    untilTargetPos(3, 2000);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void positiveBlueRushPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(144-(4*24-6.5), 1*24-7.5);

    lift.target = 10000;
    driveMode = 1;
    setTargetPos(144-(4*24+6), 19);
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 1000);
    lift.target = 0;
    maxMoveSpeed = 3000;
    untilTargetPos(3, 2000);
    untilDelay(500, true);
    
    driveMode = 1;
    setTargetPos(144-(5*24+4.5), 3*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(3, 2000, 500);

    liftMode = 4;
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void positiveBlueRushAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    liftMode = 0;

    lift.reset = false;
    intake.setTarget(0, 600);
    lift.target = 16000;
    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    move(positionError(1*24, 3*24)-17.5, odomMPID, odomTPID, 1500, 0, 3);
	lift.target = 30000;
    maxMoveSpeed = 300;
    untilDelay(125, true);
    move(9, odomMPID, odomTPID, 125, 0, 6);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24-12, 1*24+3, 150);
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    untilTargetPos(5);
    maxMoveSpeed = 600;
    minMoveSpeed = 0;
    lift.target = 8000;
    // move(-12, odomMPID, odomTPID, 1000, 0, 3);

    // turn(0, turnPID, 2000);
    // untilDelay(125, true);
    // // setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    // untilDelay(125, true);
    turn(-90, turnPID, 2000);
    // untilDelay(125, true);
    // // setPos(xPos, (7+drive.getDistanceL()*INCH_MM)*cos(headingError(-90)*RADIANS_DEGREE));
    // untilDelay(125, true);
    tipper.tipperDown();
    lift.target = 500;
    intake.setTarget(600);

    // clamp goal
    driveDisabled = false;
    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24, 2*24, 0);
    maxMoveSpeed = 400;
    minMoveSpeed = 400;
    untilClampProx(1000);
    lift.target = 500;
    driveDisabled = true;
    drive.moveVoltageLeft(-8000);
    drive.moveVoltageRight(-8000);
    pros::delay(100);
    clamp.clampDown();
    intake.setTarget(600);
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-8000);
    drive.moveVoltageRight(-8000);
    pros::delay(50);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    // doink center rings
    boomerAng = true;
    driveMode = 1;
    setTargetPos(144-(3*24+7), 2*24+10, 35);
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    maxMoveSpeed = 600;
    untilTargetPos(12, 1000);
    maxMoveSpeed = 300;
    intake.setTarget(0);
    untilTargetPos(3, 1000);
    turn(35, odomTPID, 500, 0, 5);
    doinkerLeft.doinkerDown();
    untilDelay(125, true);
    // turn(90, turnPID, 500);

    // boomerAng = true;
    // driveMode = 2;
    // setTargetPos(2*24, 1*24+12, 195);
    // maxMoveSpeed = 200;
    // untilTargetPos(16, 2000);
    // maxMoveSpeed = 450;
    // untilTargetPos(5, 2000);
    // intake.setTarget(600);
    // doinkerLeft.doinkerUp();

    // driveMode = 1;
    // setTargetPos(2*24, 2*24+6);
    // // maxMoveSpeed = 300;
    // // untilDelay(250, false);
    // maxMoveSpeed = 600;
    // untilTargetPos(5, 2000);

    boomerAng = false;
    driveMode = 2;
    setTargetPos(2*24, 16);
    maxMoveSpeed = 600;
    untilTargetPos(7.5, 2000);
    turn(-75, odomTPID, 1000, 0, 5);
    intake.setTarget(600);
    doinkerLeft.doinkerUp();
    untilDelay(125, true);
    turn(-100, odomTPID, 500, 0, 5);
    move(20, odomMPID, odomTPID, 1000, 0, 7.5);

    lift.target = 18500;
    driveMode = 1;
    boomerAng = false;
    setTargetPos(3, 3, -135);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    maxMoveSpeed = 450;
    untilTargetPos(15, 1000);
    intake.setTarget(600, 0);
    untilTargetPos(7.5, 500);
    turn(-135, odomTPID, 1000, 0, 10);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilTargetPos(1, 500, true);
    minMoveSpeed = 0;
    maxTurnSpeed = 600;
    intake.setTarget(600);
    untilDelay(250, true);
    move(-4.5, odomMPID, odomTPID, 500, 0.5);
    untilDelay(250, true);

    intake.intakeUp();
    untilDelay(50, true);
    intake.setTarget(600, 0);
    maxMoveSpeed = 600;
    minMoveSpeed = 600;
    maxTurnSpeed = 0;
    untilTargetPos(1, 500, true);
    minMoveSpeed = 0;
    maxTurnSpeed = 600;
    // move(10, odomMPID, noPID, 750);
    intake.setTarget(600);
    intake.intakeDown();
    untilDelay(250, true);
    // move(-4.5, odomMPID, odomTPID, 500, 0.5);
    // move(-10, odomMPID, odomTPID, 1000, 0, 3);
    move(-17.5, odomMPID, odomTPID, 500, 0, 5);
    doinkerRight.doinkerDown(); // corner clear
    move(15, odomMPID, noPID, 500, 0, 3, true);
    turn(75, turnPID2, 1000, 0, 30);
    doinkerRight.doinkerUp();
    untilDelay(125, true);

    driveMode = 1;
    boomerAng = true;
    lift.target = 10000;
    setTargetPos(1*24-2, 2*24+6);
    maxMoveSpeed = 300;
    untilTargetH(15, 1000);
    doinkerRight.doinkerUp();
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    driveMode = 2;
    setTargetPos(1*24-6, 2*24-6, 210);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);

    


    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    print_task.suspend();
    drive.stop();
    pros::delay(500);
    controller.print(0, 0, "%.0f                             ", (pros::millis() - start-500));
    pros::delay(500);
    controller.print(1, 0, "X: %.1f Y: %.1f H: %.1f          ", xPos, yPos, drive.getHeading());
    pros::delay(4000);
    print_task.resume();
}

void negativeRedElimsPreauton() {
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(2*24+6.5, 1*24-7.5);
    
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
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    lift.target = 60000;
    maxMoveSpeed = 450;
    move(positionError(3*24, 1)-10, movePID3, turnPID, 750);
    untilDelay(100, true);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(4*24), 2*24, 0);
    // maxTurnSpeed = 0;
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilDelay(500, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(100);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(xPos+25, yPos+200);
    maxMoveSpeed = 0;
    untilTargetH(30, 350);
    boomerAng = true;
    setTargetPos(1*24+8, 3*24-9, -90);
    maxMoveSpeed = 0;
    untilTargetH(30, 400);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(7.5, 750);
    boomerAng = true;
    setTargetPos(1*24-14, 3*24-9.5, -90);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000, true);
    untilDelay(250, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(144-(4*24), 2*24+6);
    maxMoveSpeed = 600;
    untilTargetPos(7.5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(144-(5*24), 2*24, -90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(15, 15, -135);
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    intake.intakeUp();
    untilTargetPos(3, 1000, true);
    intake.setTarget(600, 0);
    boomerAng = false;
    setTargetPos(3, 3, -135);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilTargetPos(1, 750, true);
    turn(-135, odomTPID, 750, 0, 0.5);
    maxTurnSpeed = 0;
    intake.intakeDown();
    intake.setTarget(600);
    untilDelay(750, true);
    botMove(-10, 150);
    untilDelay(250, true);
    intake.setTarget(600, 0);
    setTargetPos(3, 3, -135);
    maxMoveSpeed = 450;
    minMoveSpeed = 450;
    untilTargetPos(1, 500, true);
    minMoveSpeed = 0;
    intake.setTarget(600);
    untilDelay(250, true);
    botMove(-10, 450);
    maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = false;
    setTargetPos(3*24+2, 24, 90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    boomerAng = true;
    maxMoveSpeed = 600;
    untilTargetPos(36, 2000);
    intake.setTarget(600);
    intake.intakeSortMode = 0;
    maxMoveSpeed = 300;
    untilTargetPos(5, 2000);
    tipper.tipperDown();
    setTargetPos(4*24+8, 4, 115);
    maxMoveSpeed = 600;
    untilTargetPos(24, 1000);
    doinkerRight.doinkerDown();
    untilTargetPos(3, 1000);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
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
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    setPos(144-(2*24+6.5), 1*24-7.5);
    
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
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
}

void negativeBlueElimsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    boomerAng = false;
    lift.target = 60000;
    maxMoveSpeed = 450;
    move(positionError(3*24, 1)-10, movePID3, turnPID, 750);
    untilDelay(100, true);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24, 0);
    // maxTurnSpeed = 0;
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    maxTurnSpeed = 0;
    untilDelay(500, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-4000);
    drive.moveVoltageRight(-4000);
    pros::delay(150);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-4000);
    drive.moveVoltageRight(-4000);
    pros::delay(100);
    driveDisabled = false;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(xPos-25, yPos+200);
    maxMoveSpeed = 0;
    untilTargetH(30, 350);
    boomerAng = true;
    setTargetPos(144-(1*24+8), 3*24-8, 90);
    maxMoveSpeed = 0;
    untilTargetH(30, 400);
    intake.setTarget(600);
    maxMoveSpeed = 300;
    untilTargetPos(7.5, 750);
    boomerAng = true;
    setTargetPos(144-(1*24-14), 3*24-8.5, 90);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000, true);
    untilDelay(250, false);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 2*24+6);
    maxMoveSpeed = 600;
    untilTargetPos(7.5, 1000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24, 2*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);

    tipper.tipperUp();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(6*24-8, 16, 135);
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    intake.intakeUp();
    untilTargetPos(3, 1000, true);
    intake.setTarget(600, 0);
    boomerAng = false;
    setTargetPos(144-(1), 3, 135);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilTargetPos(1, 750, true);
    turn(135, odomTPID, 750, 0, 0.5);
    maxTurnSpeed = 0;
    intake.intakeDown();
    intake.setTarget(600);
    untilDelay(750, true);
    botMove(-10, 150);
    untilDelay(250, true);
    intake.setTarget(600, 0);
    setTargetPos(144-(1), 3, 135);
    maxMoveSpeed = 450;
    minMoveSpeed = 450;
    untilTargetPos(1, 500, true);
    minMoveSpeed = 0;
    intake.setTarget(600);
    untilDelay(250, true);
    botMove(-10, 450);
    maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = false;
    setTargetPos(144-(3*24+2), 24, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    boomerAng = true;
    maxMoveSpeed = 600;
    untilTargetPos(36, 2000);
    intake.setTarget(600);
    intake.intakeSortMode = 0;
    maxMoveSpeed = 300;
    untilTargetPos(5, 2000);
    tipper.tipperDown();
    setTargetPos(1*24+16, 12, -115);
    maxMoveSpeed = 600;
    untilTargetPos(24, 1000);
    doinkerLeft.doinkerDown();
    untilTargetPos(3, 1000);

    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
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
            positiveRedRushPreauton();
            break;
            case 6:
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
            positiveBlueRushPreauton();
            break;
            case 6:
            negativeBlueElimsPreauton();
            break;
        }
    } else {
        skillsPreauton();
    }
}

#endif