#ifndef SKILLS_HPP
#define SKILLS_HPP

#include "setup.hpp"
#include "tasks.hpp"
#include "teleop.hpp"

void skillsPreauton() {
    selectedAlliance = 0;
    drive.hold();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    setPos(144-(2*24+6.5), 1*24-7.5, 180);
    untilDelay(125, true);

    lift.target = 10000;
    boomerAng = false;
    move(-(xPos-3*24-yPos), odomMPID, odomTPID, 2000, 500, 0.05);
    driveMode = 1;
    setTargetPos(3*TILE, 0.5);
    maxMoveSpeed = 0;
    untilTargetH(0.5, 2000, 500);
    maxMoveSpeed = 300;
    // turn(heading(3*24, 0.5), odomTPID, 2000, 500, 0.5);
    lift.target = 0;
    move(8, odomMPID, odomTPID, 2000, 500, 0.05);
    driveMode = 1;
    setTargetPos(3*TILE, 0.5);
    maxMoveSpeed = 0;
    untilTargetH(0.5, 2000, 500);
    // turn(heading(3*24, 0.5), odomTPID, 2000, 500, 0.5);

    // maxMoveSpeed = 300;
    // untilTargetPos(1.5, 2000);
    // untilDelay(500, true);

    // driveMode = 1;
    // setTargetPos(3*TILE, 1);
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000, 1000);
    
    // maxMoveSpeed = 300;
    // move(4.5, movePID, turnPID, 1500, 500, 0.1);
    // // move(-2, movePID3, turnPID, 1500, 500, 0.1);
    // turn(201, odomTPID, 0, 500, 0.5);
    liftMode = 1;
    // lift.target = 48000;
    
    driveDisabled = true;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    selectedAlliance = 2;
}

void skillsMacro() {
    selectedAlliance = 0;
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    lift.hold();

    driveDisabled = true;
    lift.target = 48000;
    untilLFTPos(3000, 500);
    lift.target = 0;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*TILE+4, 1*TILE+3);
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
    setTargetPos(4*TILE, 2*TILE);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    maxMoveSpeed = 600;
    untilTargetPos(12, 1000);
}

void skillsAuton() {
    selectedAlliance = 0;
    double start = pros::millis();
    driveDisabled = false;
    driveMode = 0;
    maxMoveSpeed = 600;
    maxTurnSpeed = 600;
    drive.stop();
    drive.hold();
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    lift.hold();

    // score close alliance stake
    liftMode = 0;
    liftPID.maxLim = 100;
    intake.antiStallMode = 0;
    intake.setTarget(0);

    boomerAng = false;
    lift.target = 30000;
    maxMoveSpeed = 450;
    driveDisabled = true;
    untilLFTPos(1000, 1000, 0, true, 5, 19500);
    untilDelay(100, true);
    lift.target = 20000;
    driveDisabled = false;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 1*24, 0);
    maxMoveSpeed = 450;
    minMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    untilClampProx(2000);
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
    lift.target = 500;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    
    driveMode = 1;
    boomerAng = true;
    intake.setTarget(600);
    intakeMode = 1;
    setTargetPos(4*TILE, 2*TILE, 5*TILE, 4*TILE); // intake ring 1-1
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    untilTargetPos(5, 1000);
    setTargetPos(5*TILE, 4*TILE, 5*TILE+8, 5*TILE-1); // intake ring 1-2
    // maxMoveSpeed = 0;
    // untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // setPos(144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    boomerAng = true;
    setTargetPos(5*TILE+8, 5*TILE-1, 0); // intake ring w1-1
    maxMoveSpeed = 600;
    minMoveSpeed = 0;
    untilTargetPos(24, 1500);
    intake.setTarget(600, 600);
    untilTargetPos(5, 1500);
    untilDelay(250, true);
    lift.target = 2450; // Moved here to avoid missing loading
    intake.antiStallMode = 1;
    liftMode = 1;
    setPos(144-(6.5+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);

    driveMode = 2; // wall stakes 1
    odomTPID.setTo(turnPID);
    boomerAng = false;
    setTargetPos(4*TILE+18, 3*TILE);
    maxMoveSpeed = 450;
    untilTargetPos(48, 1000);
	// lift.target = 2450; // Moved earlier to avoid missing loading
    untilTargetPos(24, 1000);
    intake.setTarget(600, -600);
    untilTargetPos(5, 1500);
    // boomerAng = false;
    driveMode = 1;
    setTargetPos(6*TILE-0.5, 3*TILE);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 125);
    intake.setTarget(600);
    maxMoveSpeed = 450;
    minMoveSpeed = 300;
    drive.coast();
    move(40, odomMPID, noPID, 2000, 0, 5, true);
    minMoveSpeed = 0;

    driveDisabled = true;
    // drive.moveVoltageLeft(10000);
    // drive.moveVoltageRight(10000);
    // drive.hold();
    intake.setTarget(0, 600);
    lift.target = 15000;
    liftMode = 3;
    untilLFTPos(3500, 750, 0, true, 5);
    drive.moveVoltageLeft(10000);
    drive.moveVoltageRight(10000);
    untilDelay(125, true);
    maxMoveSpeed = 600;
    // drive.moveVoltageLeft(0);
    // drive.moveVoltageRight(0);
    move(-15, odomMPID, noPID, 500, 0, 5);
    lift.target = 2450;
    liftMode = 1;
    driveDisabled = true;

    untilLFTPos(3000, 1000, 0);
    intake.setTarget(600, 600); // intake ring w1-2
    untilDelay(500);
    move(20, odomMPID, noPID, 1000, 0, 5, true);
    driveDisabled = true;
    intake.setTarget(0);
    // drive.moveVoltageLeft(12000);
    // drive.moveVoltageRight(12000);
    // pros::delay(250);
    lift.target = 15000;
    liftMode = 3;
    untilLFTPos(3500, 750, 0, true, 5);
    drive.moveVoltageLeft(10000);
    drive.moveVoltageRight(10000);
    untilDelay(125, true);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    driveDisabled = false;
    // drive.hold();
    move(-18, odomMPID, noPID, 1500, 0, 3);
    drive.hold();
    intake.antiStallMode = 0;
    intake.antiStall = true;
    // lift.target = 0;

    driveMode = 1;
    boomerAng = false;
    setTargetPos(xPos, yPos-200); // intake ring 1-3
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    // lift.target = 0;
    // intake.setTarget(-600, 0);
    // untilLFTPos(5000, 1000, 0);
    intake.setTarget(600);
    untilDelay(125, false);
    setPos(144-(6.5+drive.getDistanceL()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    untilDelay(125, false);
    boomerAng = true;
    // setTargetPos(5*TILE+1, 2*TILE, 180); // intake ring 1-3
    // maxMoveSpeed = 600;
    // minMoveSpeed = 300;
    // untilTargetPos(5, 1500);

    // driveMode = 1;
    // boomerAng = false;
    // setTargetPos(5*TILE+1, 1*TILE, 180); // intake ring 1-4
    // maxMoveSpeed = 450;
    // untilTargetPos(5, 1000);
    setTargetPos(5*TILE+1, 12, 180); // intake ring 1-5
    maxMoveSpeed = 450;
    // untilTargetPos(3, 1500);
    untilTargetPos(3, 4000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*TILE+16, 1*TILE+6, 0); // intake ring 1-6
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000, true);
    untilDelay(250, true);
    setPos(6*TILE-(6.5+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    untilDelay(250, true);

    // set goal 1 in corner
    driveMode = 2;
    boomerAng = true;
    setTargetPos(144-5, 5);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    clamp.clampUp();
    intake.setTarget(-300);
    maxMoveSpeed = 450;
    move(-15, odomMPID, odomTPID, 1000, 0, 3, true);
    lift.target = 500;
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    maxMoveSpeed = 600;
    move(positionError(5*TILE, 24)+3, movePID, turnPID, 1000, 0, 7.5);

    // clamp goal 2
    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24-8, 1*24-4, 0);
    maxMoveSpeed = 450;
    minMoveSpeed = 300;
    untilDelay(250, false);
    maxTurnSpeed = 600;
    untilClampProx(3500);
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
    lift.target = 500;
    odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    move(12, movePID, turnPID, 1000, 0, 3);
    
    driveMode = 1;
    intake.setTarget(600);
    intakeMode = 1;
    setTargetPos(2*TILE, 2*TILE-4, 1*TILE - 4, 4*TILE); // intake ring 2-1
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    maxMoveSpeed = 600;
    // minMoveSpeed = 300;
    untilTargetPos(10, 1000);
    // setTargetPos(1*TILE - 4, 3*TILE, 0); // Extra point to avoid hitting post
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2500);
    // maxMoveSpeed = 600;
    // untilTargetPos(1, 2000);
    setTargetPos(1*TILE - 4, 4*TILE, 1*TILE-16, 5*TILE-1); // intake ring 2-2
    // maxMoveSpeed = 0;
    // untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    minMoveSpeed = 300;
    untilTargetPos(5, 2000);
    // setPos(144-(6.5+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    boomerAng = true;
    setTargetPos(1*TILE-16, 5*TILE-1, 0); // intake ring w2-1
    // maxMoveSpeed = 0;
    // untilTargetH(5, 2000);
    maxMoveSpeed = 600;
    minMoveSpeed = 0;
    untilTargetPos(24, 1500);
    intake.setTarget(600, 600);
    untilTargetPos(5, 1500);
    lift.target = 2450; // Moved here to avoid missing loading
    intake.antiStallMode = 1;
    liftMode = 1;
    turn(0, odomTPID, 2000, 0, 2);
    untilDelay(250, true);
    setPos((6.5+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    // lift.target = 2450;
    // intake.antiStallMode = 1;

    driveMode = 2; // wall stakes 2
    odomTPID.setTo(turnPID);
    boomerAng = false;
    setTargetPos(2*TILE-18, 3*TILE - 6);
    maxMoveSpeed = 450;
    untilTargetPos(48, 1000);
	// lift.target = 2450; // Moved earlier to avoid missing loading
    untilTargetPos(24, 1000);
    intake.setTarget(600, -600);
    untilTargetPos(5, 1500);
    // boomerAng = false;
    driveMode = 1;
    setTargetPos(0.5, 3*TILE - 6);
    maxMoveSpeed = 0;
    untilTargetH(5, 3500, 125);
    intake.setTarget(600);
    maxMoveSpeed = 450;
    minMoveSpeed = 300;
    drive.coast();
    move(40, odomMPID, noPID, 2000, 0, 5, true);
    minMoveSpeed = 0;

    driveDisabled = true;
    // drive.hold();
    // drive.moveVoltageLeft(10000);
    // drive.moveVoltageRight(10000);
    intake.setTarget(0, 600);
    lift.target = 15000;
    liftMode = 3;
    untilLFTPos(3500, 750, 0, true, 5);
    drive.moveVoltageLeft(10000);
    drive.moveVoltageRight(10000);
    untilDelay(125, true);
    maxMoveSpeed = 600;
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    move(-15, odomMPID, noPID, 500, 0, 5);
    lift.target = 2450;
    liftMode = 1;
    driveDisabled = true;

    untilLFTPos(3000, 1000, 0);
    intake.setTarget(600, 600); // intake ring w2-2
    untilDelay(750);
    move(20, odomMPID, noPID, 1000, 0, 5, true);
    driveDisabled = true;
    intake.setTarget(0);
    // drive.moveVoltageLeft(12000);
    // drive.moveVoltageRight(12000);
    // pros::delay(250);
    lift.target = 15000;
    liftMode = 3;
    untilLFTPos(2000, 750, 0, true, 5);
    intake.setTarget(600);
    drive.moveVoltageLeft(10000);
    drive.moveVoltageRight(10000);
    untilDelay(125, true);
    maxMoveSpeed = 600;
    driveDisabled = false;
    // drive.hold();
    move(-18, odomMPID, noPID, 1500, 0, 3);
    drive.hold();
    intake.antiStallMode = 0;
    intake.antiStall = true;
    // lift.target = 0;

    driveMode = 1;
    boomerAng = false;
    setTargetPos(xPos, yPos-200); // intake ring 2-3
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    // lift.target = 0;
    // intake.setTarget(-600, 0);
    // untilLFTPos(5000, 1000, 0);
    intake.setTarget(600);
    untilDelay(125, false);
    setPos((6.5+drive.getDistanceR()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    untilDelay(125, false);
    boomerAng = true;
    setTargetPos(1*TILE-1, 2*TILE, 180); // intake ring 2-3
    // maxTurnSpeed = 600;
    // maxMoveSpeed = 600;
    // minMoveSpeed = 300;
    // untilTargetPos(5, 1500);

    // driveMode = 1;
    // boomerAng = false;
    // setTargetPos(1*TILE-1, 1*TILE, 180); // intake ring 2-4
    // maxMoveSpeed = 450;
    // untilTargetPos(5, 1000);
    setTargetPos(1*TILE-1, 8, 180); // intake ring 2-5
    maxMoveSpeed = 450;
    untilTargetPos(3, 4000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(1*TILE-16, 1*TILE+6, 0); // intake ring 2-6
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000, true);
    untilDelay(250, true);
    setPos((6.5+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    untilDelay(250, true);
    maxTurnSpeed = 600;

    // set goal 2 in corner
    driveMode = 2;
    boomerAng = true;
    setTargetPos(5, 5);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    clamp.clampUp();
    maxMoveSpeed = 450;
    intake.setTarget(-300);
    move(-15, odomMPID, odomTPID, 1000, 0, 3, true);
    lift.target = 0;
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    maxMoveSpeed = 600;
    // move(positionError(1*TILE, 24)+3, movePID, turnPID, 1000, 0, 5);
    driveMode = 1;
    setTargetPos(1*24+6, 1*24, 90);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    // move(5, movePID3, odomTPID, 500, 0, 1);
    boomerAng = false;
    setTargetPos(xPos+200, yPos);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    untilDelay(125, true);
    setPos(xPos, (6.5+drive.getDistanceR()*INCH_MM)*cos(headingError(90)*RADIANS_DEGREE));
    untilDelay(125, true);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(4*TILE+3, 4*TILE+3, 45); // intake ring 3-1 and 3-2
    maxMoveSpeed = 600;
    untilTargetPos(72, 1500);
    intake.setTarget(0, 600);
    untilTargetPos(48, 1000);
    maxMoveSpeed = 450;
    intake.setTarget(200, 600);
    untilINTHopper(1000, 0);
    intake.setTarget(0, 600);
    maxMoveSpeed = 150;
    untilTargetPos(3, 1500);
    untilDelay(250, false);

    driveMode = 2; // clamp goal 3
    boomerAng = false;
    setTargetPos(3*24-6, 5*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    maxMoveSpeed = 450;
    minMoveSpeed = 300;
    untilClampProx(2000);
    driveDisabled = true;
    pros::delay(50);
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(250);
    clamp.clampDown();
    minMoveSpeed = 0;
    drive.moveVoltageLeft(-6000);
    drive.moveVoltageRight(-6000);
    pros::delay(50);
    // untilDelay(125, true);
    // setPos(xPos, 6*TILE-(7+drive.getDistanceL()*INCH_MM)*cos(headingError(90)*RADIANS_DEGREE));
    // untilDelay(125, true);
    driveDisabled = false;
    maxTurnSpeed = 600;
    // odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);

    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(5*TILE-10, 5*TILE-6, 45); // intake ring 3-3
    // maxMoveSpeed = 600;
    // untilTargetPos(24, 500);
    // // doinker.doinkerDown();
    // intake.setTarget(600);
    // untilTargetPos(5, 1500);
    // setTargetPos(5*TILE-6, 5*TILE+16, 0); // intake ring 3-4
    // maxMoveSpeed = 300;
    // untilTargetPos(3, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*TILE-3, 5*TILE, 45); // intake ring 3-3
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    intake.setTarget(600);
    maxMoveSpeed = 400;
    untilTargetPos(5, 1500);
    setTargetPos(5*TILE-2, 5*TILE+14, 0); // intake ring 3-4
    maxMoveSpeed = 0;
    untilTargetH(15, 500);
    maxMoveSpeed = 200;
    untilTargetPos(3, 750);
    untilDelay(125, false);
    setPos(6*TILE-(6.5+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    untilDelay(125, false);
    maxMoveSpeed = 600;
    move(-15, movePID3, odomTPID, 1500, 0, 3);
    // boomerAng = false;
    // setTargetPos(xPos+200, yPos+200);
    // maxMoveSpeed = 0;
    // untilTargetH(30, 1000);
    // doinker.doinkerDown();
    // untilDelay(125, true);

    // driveMode = 1;
    // boomerAng = true;
    // setTargetPos(3*TILE, 5*TILE-6, -90);
    // maxMoveSpeed = 0;
    // untilTargetH(15, 1500);
    // doinker.doinkerUp();
    // maxMoveSpeed = 600;
    // untilTargetPos(24, 1000);
    // driveMode = 1;
    // boomerAng = false;
    // setTargetPos(1*TILE+7.5, 5*TILE-6, -45); // intake ring 3-5
    // maxMoveSpeed = 600;
    // untilTargetPos(24, 4000);
    // // setPos(xPos, 144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(-90)*RADIANS_DEGREE));
    // boomerAng = true;
    // untilTargetPos(5, 200);
    // // boomerAng = false;
    // setTargetPos(1*TILE+4.5, 5*TILE+16, 0); // intake ring 3-6
    // maxMoveSpeed = 300;
    // untilTargetPos(4.5, 2000);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*TILE, 5*TILE-6, -90);
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    doinkerRight.doinkerUp();
    maxMoveSpeed = 600;
    untilTargetPos(36, 1000);
    driveMode = 1;
    setTargetPos(1*TILE+6, 5*TILE-3, -45); // intake ring 3-5
    maxMoveSpeed = 450;
    untilTargetPos(36, 4000);
    boomerAng = true;
    maxMoveSpeed = 400;
    untilTargetPos(5, 1500);
    setTargetPos(1*TILE+2, 5*TILE+14, 0); // intake ring 3-6
    maxMoveSpeed = 0;
    untilTargetH(15, 500);
    maxMoveSpeed = 200;
    untilTargetPos(3, 750);
    untilDelay(250, true);
    move(-3, movePID3, odomTPID, 750, 0, 0.5);
    setTargetPos(xPos+75, yPos+200);
    maxMoveSpeed = 0;
    untilTargetH(30, 500);
    doinkerRight.doinkerDown();

    // set goal 3 in corner
    driveMode = 2;
    boomerAng = false;
    setTargetPos(xPos+200, yPos);
    maxMoveSpeed = 200;
    untilTargetH(30, 1500);
    setTargetPos(0, 6*TILE-5);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    doinkerRight.doinkerUp();
    // botMove(16, 450);
    clamp.clampUp();
    botMove(-20, 300);
    // untilDelay(100, true);
    // driveDisabled = true;
    // drive.moveVelocityLeft(-600);
    // drive.moveVelocityRight(-600);
    // untilTargetPos(0, 1000, true, 10);
    // driveDisabled = false;
    intake.setTarget(-300, 600);
    boomerAng = true;
    driveMode = 1;
    setTargetPos(1*24, 5*24-6, 180);
    maxMoveSpeed = 300;
    untilTargetPos(3, 2000);
    // botMove(15, 450);
    intake.setTarget(200, 600);
    lift.target = 500;
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(xPos, yPos-200);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    untilDelay(125, false);
    setPos((6.5+drive.getDistanceR()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    untilDelay(125, false);
    setTargetPos(2*TILE+3, 4*TILE-3, 135);
    maxMoveSpeed = 0;
    untilTargetH(30, 1500);
    maxMoveSpeed = 300;
    untilINTHopper(1500, 0);
    intake.setTarget(0, 600);
    untilTargetPos(3, 750);
    lift.target = 2450;
    liftMode = 1;
    intake.antiStall = false;

    // driveMode = 2;
    // boomerAng = false;
    // setTargetPos(3*TILE, 5*TILE, 0); // score alliance stake
    // maxMoveSpeed = 0;
    // untilTargetH(15, 1000);
    // maxMoveSpeed = 450;
    // untilTargetPos(3, 1500);
    // untilKeyPress();
    driveMode = 1;
    boomerAng = true;
    setTargetPos(3*TILE-2, 6*TILE-12, 0); // Score Alliance stake
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    intake.setTarget(600);
    maxMoveSpeed = 450;
    untilTargetPos(3, 2000);
    turn(heading(3*24-2, 6*24-0.5), odomTPID, 1000, 0, 10);
    // Potentially put doinker down
    //doinkerRight.doinkerDown();
    move(18, odomMPID, noPID, 1000, 0, 3, true);
    maxMoveSpeed = 450;
    lift.target = 30000;
    intake.setTarget(0);
    move(-8, odomMPID, odomTPID, 1000, 0, 3);
    lift.target = 20000;
    move(-10, odomMPID, odomTPID, 1000, 0, 3);
    lift.target = 30000;
    // move(6, odomMPID, odomTPID, 1000, 0, 3);

    driveMode = 1; // push in goal 4
    // intake.intakeUp();
    boomerAng = false;
    // setTargetPos(4*TILE, 5*TILE+13);
    setTargetPos(5*TILE, 6*TILE);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    driveDisabled = true;
    drive.moveVelocityLeft(600);
    drive.moveVelocityRight(600);
    untilTargetPos(27, 3000, true, 5, 6*TILE, 6*TILE);
    // untilDelay(250, true);
    maxMoveSpeed = 300;
    if (positionError(6*TILE, 6*TILE) > 27) {
        move(-5, movePID3, odomTPID, 500, 0, 1);
        botMove(20, 600);
    }
    driveDisabled = false;
    intake.antiStall = true;
    intake.setTarget(-600);
    intake.intakeUp();

    driveMode = 2; // hang
    // intake.intakeDown();
    boomerAng = true;
    lift.target = 60000;
    setTargetPos(3*TILE, 3*TILE, -135);
    maxMoveSpeed = 600;
    untilTargetPos(24, 1000);
    doinkerLeft.doinkerDown();
    doinkerRight.doinkerDown();
    lift.target = 30000;
    intake.setTarget(0);
    maxMoveSpeed = 300;
    minMoveSpeed = 300;
    untilDriveTilt(10, 2000);
    lift.target = 6000;
    botMove(-3, 600);

    // lift.target = 0;
    botMove(8, 600);
    doinkerLeft.doinkerUp();
    doinkerRight.doinkerUp();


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
    selectedAlliance = 2;
}

#endif