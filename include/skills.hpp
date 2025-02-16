#ifndef SKILLS_HPP
#define SKILLS_HPP

#include "setup.hpp"
#include "tasks.hpp"
#include "teleop.hpp"

void skillsPreauton() {
    selectedAlliance = 0;
    drive.hold();
    drive.setHeading(180);
    driveDisabled = false;
    setPos(4*24-7, 1*24-7);
    
    driveMode = 1;
    setTargetPos(3*24+8, 16);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);

    driveMode = 1;
    setTargetPos(3*24, 1);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 1000);
    
    maxMoveSpeed = 300;
    move(4.5, movePID, turnPID, 1500, 500, 0.1);
    // move(-2, movePID3, turnPID, 1500, 500, 0.1);
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 450;
    drive.stop();
    selectedAlliance = 2;
}

void skillsMacro() {
    selectedAlliance = 0;
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    lift.hold();

    driveDisabled = true;
    lift.target = 48000;
    untilLFTPos(3000, 500);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24+4, 1*24+3);
    maxMoveSpeed = 300;
    untilTargetPos(8, 750);
    maxMoveSpeed = 100;
    untilTargetPos(4, 500);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;

    driveMode = 1;
    intake.setTarget(600);
    intakeMode = 1;
    boomerAng = false;
    setTargetPos(4*24, 2*24);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    maxMoveSpeed = 600;
    untilTargetPos(12, 1000);
}

void skillsAuton() {
    selectedAlliance = 0;
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    lift.hold();

    // score close alliance stake
    driveDisabled = true;
    lift.target = 48000;
    untilLFTPos(3000, 500);
    lift.target = 0;
    driveDisabled = false;

    // clamp goal 1
    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24+4, 1*24+3);
    maxMoveSpeed = 300;
    untilTargetPos(8, 750);
    maxMoveSpeed = 100;
    untilTargetPos(4, 500);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    
    driveMode = 1;
    intake.setTarget(600);
    intakeMode = 1;
    setTargetPos(4*24, 2*24); // intake ring 1-1
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);
    setTargetPos(5*24, 4*24); // intake ring 1-2
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // setPos(144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    boomerAng = true;
    setTargetPos(5*24+8, 5*24-1, 0); // intake ring w1-1
    maxMoveSpeed = 600;
    untilTargetPos(8, 1500);
	lift.target = 5000;
    intake.setTarget(450, 600);
    untilTargetPos(3, 750);
    untilDelay(250, true);
    // setPos(144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    intake.antiStall = false;

    driveMode = 2; // wall stakes 1
    boomerAng = false;
    setTargetPos(4*24+18, 3*24+7);
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    intake.setTarget(600, -600);
    untilTargetPos(3, 1000);
    driveMode = 1;
    setTargetPos(6*24-2, 3*24);
    // setTargetPos(xPos+200, yPos);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 125);
    intake.setTarget(600);
    botMove(36, 600);
    driveDisabled = true;
    drive.coast();
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    pros::delay(250);
    drive.moveVoltageLeft(12000);
    drive.moveVoltageRight(12000);
    pros::delay(250);
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    pros::delay(250);
    // drive.moveVoltageLeft(9000);
    // drive.moveVoltageRight(0);
    // pros::delay(250);
    // drive.moveVoltageLeft(0);
    // drive.moveVoltageRight(9000);
    // pros::delay(500);
    // drive.moveVoltageLeft(0);
    // drive.moveVoltageRight(0);
    // pros::delay(100);
    drive.moveVoltageLeft(10000);
    drive.moveVoltageRight(10000);
    intake.setTarget(0, 600);
    lift.target = 48000;
    untilLFTPos(500, 1000, 0, true, 25);
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    lift.target = 9500;
    untilLFTPos(12000, 1000, 0);
    intake.setTarget(600, 600); // intake ring w1-2
    pros::delay(750);
    intake.setTarget(0);
    drive.moveVoltageLeft(12000);
    drive.moveVoltageRight(12000);
    lift.target = 48000;
    untilLFTPos(1000, 1000, 0, true, 10);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    driveDisabled = false;
    drive.hold();
    move((5*24-xPos), movePID, turnPID, 1000, 0, 3);
    intake.antiStall = true;
    // lift.target = 0;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24+1, 2*24, 180); // intake ring 1-3
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    // setPos(144-(7+drive.getDistanceL()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1500);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(5*24+1, 1*24, 180); // intake ring 1-4
    maxMoveSpeed = 450;
    untilTargetPos(5, 1000);
    setTargetPos(5*24+1, 12, 180); // intake ring 1-5
    maxMoveSpeed = 450;
    untilTargetPos(3, 1500);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24+16, 1*24, 0); // intake ring 1-6
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000, true);
    untilDelay(250, false);
    // setPos(144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    untilDelay(250, false);

    // set goal 1 in corner
    driveMode = 2;
    boomerAng = true;
    setTargetPos(xPos+200, yPos-200);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    clamp.clampUp();
    botMove(-12, 450);
    intake.setTarget(-300);
    lift.target = 0;
    odomTPID.setTo(turnPID);
    maxMoveSpeed = 600;
    move(positionError(5*24, 24), movePID, turnPID, 1000, 0, 1);
    
    // clamp goal 2
    driveMode = 2;
    boomerAng = true;
    lift.target = 0;
    setTargetPos(2*24-2, 1*24, -90);
    maxMoveSpeed = 600;
    untilTargetPos(40, 1500);
    // setPos(xPos, (7+drive.getDistanceR()*INCH_MM)*cos(headingError(90)*RADIANS_DEGREE));
    maxMoveSpeed = 300;
    untilTargetPos(18, 1000);
    maxMoveSpeed = 100;
    untilTargetPos(4, 1000);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(250, false);
    move(8, movePID3, turnPID, 500, 0, 1);
    maxTurnSpeed = 600;
    
    driveMode = 1;
    boomerAng = false;
    intake.setTarget(600);
    intakeMode = 1;
    setTargetPos(2*24, 2*24); // intake ring 2-1
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);
    setTargetPos(1*24, 4*24); // intake ring 2-2
    maxMoveSpeed = 300;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(3, 2000);
    // setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    boomerAng = true;
    setTargetPos(12, 5*24-4, 0); // intake ring w2-1
    intake.setTarget(600);
    maxMoveSpeed = 600;
    untilTargetPos(8, 1500);
	lift.target = 5000;
    intake.setTarget(450, 600);
    untilTargetPos(3, 750);
    untilDelay(250, true);
    // setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    intake.antiStall = false;

    driveMode = 2; // wall stakes 2
    boomerAng = false;
    setTargetPos(1*24+9, 3*24-2);
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    intake.setTarget(600, -600);
    untilTargetPos(5, 1000);
    driveMode = 1;
    setTargetPos(2, 3*24-3);
    // setTargetPos(xPos-200, yPos);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 125);
    intake.setTarget(600);
    botMove(36, 600);
    driveDisabled = true;
    drive.coast();
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    pros::delay(250);
    drive.moveVoltageLeft(12000);
    drive.moveVoltageRight(12000);
    pros::delay(250);
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    pros::delay(250);
    // drive.moveVoltageLeft(9000);
    // drive.moveVoltageRight(0);
    // pros::delay(250);
    // drive.moveVoltageLeft(0);
    // drive.moveVoltageRight(9000);
    // pros::delay(500);
    drive.moveVoltageLeft(10000);
    drive.moveVoltageRight(10000);
    // setTargetPos(xPos-24, yPos+8);
    // maxMoveSpeed = 300;
    // untilDelay(250, false);
    // setTargetPos(xPos-24, yPos-8);
    // maxMoveSpeed = 300;
    // untilDelay(250, false);
    // setTargetPos(xPos-24, yPos);
    // maxMoveSpeed = 300;
    intake.setTarget(0, 600);
    lift.target = 48000;
    untilLFTPos(500, 1000, 0, true, 25);
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    lift.target = 9500;
    untilLFTPos(12000, 1000, 0);
    intake.setTarget(600, 600); // intake ring w2-2
    pros::delay(750);
    intake.setTarget(0);
    drive.moveVoltageLeft(12000);
    drive.moveVoltageRight(12000);
    lift.target = 48000;
    untilLFTPos(1000, 1000, 0, true, 10);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    driveDisabled = false;
    drive.hold();
    move(-(1*24-xPos), movePID, turnPID, 1000, 0, 3);
    intake.antiStall = true;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24+1, 2*24, 180); // intake ring 2-3
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    // setPos((7+drive.getDistanceR()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1500);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(1*24+1, 1*24, 180); // intake ring 2-4
    maxMoveSpeed = 450;
    untilTargetPos(5, 1000);
    setTargetPos(1*24+1, 12, 180); // intake ring 2-5
    maxMoveSpeed = 450;
    untilTargetPos(3, 1500);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(10, 1*24, 0); // intake ring 2-6
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000, true);
    untilDelay(250, false);
    // setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    untilDelay(250, false);

    // set goal 2 in corner
    driveMode = 2;
    boomerAng = true;
    setTargetPos(xPos-200, yPos-200);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    clamp.clampUp();
    botMove(-12, 450);
    intake.setTarget(-300);
    lift.target = 0;
    odomTPID.setTo(turnPID);
    driveMode = 1;
    setTargetPos(xPos+200, yPos);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    setPos(xPos, (7+drive.getDistanceR()*INCH_MM)*cos(headingError(90)*RADIANS_DEGREE));

    driveMode = 1;
    boomerAng = true;
    // setTargetPos(3*24, 3*24, 45); // intake ring 3-1
    // maxMoveSpeed = 0;
    // untilTargetH(15, 1500);
    // maxMoveSpeed = 600;
    // untilTargetPos(24, 1500);
    // intake.setTarget(0, 600);
    // untilTargetPos(5, 1000);
    // intake.setTarget(300, 600);
    // untilINTHopper(1000);
    // intake.setTarget(0, 600);
    setTargetPos(4*24, 4*24, 45); // intake ring 3-2
    maxMoveSpeed = 600;
    untilTargetPos(72, 1500);
    intake.setTarget(0, 600);
    untilTargetPos(36, 1000);
    intake.setTarget(450, 600);
    untilINTHopper(1000, 0);
    intake.setTarget(0, 600);
    untilTargetPos(3, 1500);

    driveMode = 2;
    boomerAng = false;
    lift.target = 0;
    setTargetPos(3*24-10, 5*24+3); // clamp goal 3
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 300;
    untilTargetPos(8, 1000);
    maxMoveSpeed = 100;
    untilTargetPos(2, 750);
    maxTurnSpeed = 0;
    clamp.clampDown();
    maxMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24-12, 5*24-6, 60); // intake ring 3-3
    maxMoveSpeed = 600;
    untilTargetPos(24, 500);
    doinker.doinkerDown();
    intake.setTarget(600);
    untilTargetPos(5, 1500);
    setTargetPos(5*24-3, 5*24+12, 0); // intake ring 3-4
    maxMoveSpeed = 600;
    untilTargetPos(3, 1500);
    setPos(144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);

    // driveMode = 2;
    // boomerAng = true;
    // setTargetPos(5*24, 4*24+16, 180);
    // maxMoveSpeed = 600;
    // untilTargetPos(3, 1500);
    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*24, 5*24-6, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    doinker.doinkerUp();
    maxMoveSpeed = 600;
    untilTargetPos(24, 1000);
    driveMode = 1;
    boomerAng = false;
    setTargetPos(1*24+2, 5*24-6, -60); // intake ring 3-5
    maxMoveSpeed = 600;
    untilTargetPos(24, 4000);
    // setPos(xPos, 144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(-90)*RADIANS_DEGREE));
    boomerAng = true;
    untilTargetPos(5, 200);
    // boomerAng = false;
    setTargetPos(1*24, 5*24+12, 0); // intake ring 3-6
    maxMoveSpeed = 600;
    untilTargetPos(3, 750);
    untilDelay(500, false);

    // set goal 3 in corner
    driveMode = 2;
    boomerAng = false;
    setTargetPos(0, 6*24-5);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    botMove(12, 450);
    clamp.clampUp();
    untilDelay(100, true);
    driveDisabled = true;
    drive.moveVelocityLeft(-600);
    drive.moveVelocityRight(-600);
    pros::delay(750);
    driveDisabled = false;
    intake.setTarget(-300, 600);
    botMove(5, 450);
    intake.setTarget(450, 600);
    lift.target = 0;
    odomTPID.setTo(turnPID);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(xPos, yPos-200);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    setPos((7+drive.getDistanceR()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    setTargetPos(2*24, 4*24, 135);
    maxMoveSpeed = 300;
    untilTargetH(30, 1500);
    maxMoveSpeed = 600;
    untilINTHopper(1500, 0);
    intake.setTarget(0, 600);
    // untilTargetPos(3, 1500);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(3*24-6, 5*24+8, 0); // score alliance stake
    maxMoveSpeed = 0;
    untilTargetH(15, 1000);
    maxMoveSpeed = 600;
    untilTargetPos(3, 1500);
    boomerAng = false;
    setTargetPos(3*24, 6*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 750);
    botMove(-24, 300);
    driveDisabled = true;
    drive.coast();
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    pros::delay(250);
    drive.moveVoltageLeft(-12000);
    drive.moveVoltageRight(-12000);
    pros::delay(250);
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    pros::delay(250);
    // drive.moveVoltageLeft(-9000);
    // drive.moveVoltageRight(0);
    // pros::delay(250);
    // drive.moveVoltageLeft(0);
    // drive.moveVoltageRight(-9000);
    // pros::delay(500);
    drive.moveVoltageLeft(-12000);
    drive.moveVoltageRight(-12000);
    intake.setTarget(600);
    untilDelay(750, false);
    intake.setTarget(0);
    botMove(6, 600);
    driveDisabled = false;

    driveMode = 1; // push in goal 4
    // boomerAng = true;
    lift.target = 48000;
    intake.antiStall = false;
    // intake.setTarget(300);
    // setTargetPos(5*24+12, 5*24+20, 75);
    // maxMoveSpeed = 0;
    // untilTargetH(15, 1000);
    intake.intakeUp();
    // maxMoveSpeed = 600;
    // minMoveSpeed = 600;
    // untilTargetPos(3, 2500, true);
    boomerAng = false;
    setTargetPos(5*24, 6*24+4);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    driveDisabled = true;
    drive.moveVelocityLeft(600);
    drive.moveVelocityRight(600);
    untilTargetPos(27, 2500, false, 10, 6*24, 6*24);
    driveDisabled = false;
    intake.antiStall = true;
    intake.setTarget(-300);
    intake.intakeDown();

    driveMode = 2; // hang
    intake.intakeDown();
    boomerAng = true;
    lift.target = 48000;
    setTargetPos(3*24+7, 3*24+7, -135);
    maxMoveSpeed = 600;
    untilTargetPos(24, 1000);
    intake.setTarget(0);
    maxMoveSpeed = 300;
    untilDriveTilt(10, 2000);
    botMove(-3, 600);
    // untilTargetPos(3, 750);

    lift.target = 0;
    botMove(2, 600);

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
    selectedAlliance = 2;
}

/*
void skillsAuton() {
    double start = pros::millis();
    driveDisabled = false;
    drive.stop();
    drive.hold();
    lift.hold();

    // score close alliance stake
    driveDisabled = true;
    intake.target = 600;
    pros::delay(750);
    driveDisabled = false;

    // clamp goal 1
    driveMode = 1;
    move(positionError(3*24, 1*24), movePID, turnPID, 2000);
    boomerAng = true;
    // setTargetPos(3*24-3, 1*24-2, -45);
    // maxMoveSpeed = 450;
    // untilTargetPos(5, 2000);
    driveMode = 2;
    setTargetPos(4*24+8, 1*24-6, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(16, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    clamp.clampDown();
    pros::delay(500);
    odomTPID.setTo(turnPID2);
    
    driveMode = 1;
    boomerAng = false;
    setTargetPos(4*24, 2*24, 90); // intake ring 1-1
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);
    intake.target = 0;
    setTargetPos(5*24, 2*24, 90); // intake ring 1-2
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.target = 600;
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*24+12, 3*24, 0); // intake ring 1-3
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    // boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);
    setTargetPos(5*24, 4*24, 0); // intake ring w1-1
    intake.target = 300;
    maxMoveSpeed = 450;
    untilTargetPos(8, 2000);
    untilINTHopper(1000);
    intake.target = 0;
    lift.target = 10250;
    setTargetPos(4*24-4, 4*24, -90); // intake ring w1-2
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);
    intake.target = 600;

    // line up for wall stakes
    boomerAng = false;
    driveMode = 2;
    setTargetPos(5*24, 3*24, 90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(10, 2000);
    intake.target = 0;
    untilTargetPos(3, 2000);
    driveMode = 1;
    turn(90, turnPID2, 1000, 0.1);
    intake.target = 450;
    botMove((6*24-xPos), 450);
    driveDisabled = true;
    setPos(6*24-12.5, 3*24);
    intake.target = 0;
    lift.target = 75000;
    untilLFTPos(100, 1500, 0, true);
    lift.target = 10250;
    untilLFTPos(100, 1500, 0, true);
    intake.target = 600;   // intake ring w1-2
    pros::delay(1000);
    intake.target = 0;
    lift.target = 75000;
    untilLFTPos(100, 1500, 0, true);
    pros::delay(100);
    driveDisabled = false;
    intake.target = 600;
    maxMoveSpeed = 450;
    move((5*24-xPos), movePID, turnPID, 2000);
    lift.target = 0;

    driveMode = 1;
    boomerAng = false;
    setTargetPos(5*24, 1*24, 180); // intake ring 1-4
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    // boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);
    untilDelay(250);
    setTargetPos(5*24, 12, 180); // intake ring 1-5
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);
    untilDelay(250);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(5*24+12, 1*24, 0); // intake ring 1-6
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    boomerAng = true;
    // setTargetPos(5*24+12, 1*24+12, 0);
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000, true);
    untilDelay(500);

    // set goal 1 in corner
    driveMode = 2;
    boomerAng = false;
    setTargetPos(5*24+12, 12, 135);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    clamp.clampUp();
    // boomerAng = true;
    botMove(-positionError(5*24+12, 12), 450);
    lift.target = 0;
    odomTPID.setTo(turnPID);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(3*24, 3*24, -45); // intake ring 2-1
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);
    intake.target = 0;

    // intake ring 2-2
    driveMode = 1;
    boomerAng = false;
    setTargetPos(2*24, 2*24, -135);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);

    // clamp goal 2
    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24, 1*24-8, 180);
    maxMoveSpeed = 0;
    untilTargetH(15);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(16, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    clamp.clampDown();
    pros::delay(500);
    odomTPID.setTo(turnPID2);
    intake.target = 500;

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*24, 2*24, -90); // intake ring 2-3
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(1*24, 1*24, 180); // intake ring 2-4
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    boomerAng = true;
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    setTargetPos(1*24, 12, 180); // intake ring 2-5
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(12, 1*24, -45); // intake ring 2-6
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    boomerAng = true;
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    // set goal 2 in corner
    driveMode = 2;
    boomerAng = false;
    setTargetPos(12, 12, -135);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    boomerAng = true;
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    clamp.clampUp();

    driveMode = 1;
    boomerAng = true;
    lift.target = 10250;
    setTargetPos(1*24, 4*24, 30); // intake ring w2-1
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    intake.target = 0;
    driveMode = 2;
    setTargetPos(1*24+3, 3*24, 135);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    // line up for wall stakes
    driveMode = 1;
    boomerAng = false;
    setTargetPos(0, yPos, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    driveMode = 1;
    boomerAng = true;
    setTargetPos(0, yPos, -90);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    intake.target = 500;
    botMove(10, 600);
    driveDisabled = true;
    intake.target = 0;
    lift.target = 75000;
    while (lift.getPosition() < 74000) {
        pros::delay(10);
    }
    pros::delay(100);
    lift.target = 10250;
    while (lift.getPosition() > 12500) {
        pros::delay(10);
    }
    intake.target = 500;   // intake ring w2-2
    pros::delay(500);
    intake.target = 0;
    lift.target = 75000;
    while (lift.getPosition() < 74000) {
        pros::delay(10);
    }
    pros::delay(100);
    driveDisabled = false;
    intake.target = 500;
    lift.target = 0;

    // clamp goal 3
    driveMode = 2;
    boomerAng = true;
    setTargetPos(3*24+8, 5*24, 90);
    maxMoveSpeed = 600;
    untilTargetPos(25, 2000);
    maxMoveSpeed = 450;
    untilTargetPos(16, 2000);
    maxMoveSpeed = 150;
    untilTargetPos(4, 2000);
    clamp.clampDown();
    pros::delay(500);

    driveMode = 1;
    setTargetPos(2*24, 4*24, -135); //intake ring 3-1
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    setTargetPos(1*24, 5*24, 0); //intake ring 3-2
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    setTargetPos(1*24, 5*24+12, 0);  //intake ring 3-3
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    botMove(-12, 600);
    setTargetPos(12, 5*24, -90);  //intake ring 3-4
    boomerAng = false;
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    driveMode = 2;
    boomerAng = true;
    setTargetPos(4*24, 4*24, 135);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    setTargetPos(5*24, 5*24, 90); //intake ring 3-5
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    setTargetPos(5*24+12, 5*24, 90);  //intake ring 3-6
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    // set goal 3 in corner
    driveMode = 2;
    boomerAng = false;
    setTargetPos(5*24+12, 5*24+12, 45);
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    boomerAng = true;
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    clamp.clampUp();

    driveMode = 1;
    boomerAng = false;
    setTargetPos(5*24, 5*24+12, -90); // intake ring for far alliance stake
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    boomerAng = true;
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    intake.target = 0;

    // align for far alliance stake
    driveMode = 1;
    setTargetPos(4*24, 4*24, 180);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    driveMode = 2;
    setTargetPos(3*24, 5*24+12, 0);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    botMove(-10, 500);
    driveDisabled = true;
    intake.target = 500;
    pros::delay(1000);
    driveDisabled = false;
    intake.target = -100;
    lift.target = 75000;
    
    // set goal 4 in corner
    driveMode = 1;
    setTargetPos(12, 5*24+16, -75);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

    // climb
    driveMode = 2;
    setTargetPos(3*24-12, 3*24+12, 135);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);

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
*/

#endif