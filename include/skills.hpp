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
    driveMode = 1;
    setTargetPos(3*TILE, 0.5);
    maxMoveSpeed = 0;
    untilTargetH(0.5, 2000, 500);
    maxMoveSpeed = 300;
    // turn(heading(3*24, 0.5), odomTPID, 2000, 500, 0.5);
    lift.target = 0;
    move(7.5, odomMPID, odomTPID, 2000, 500, 0.05);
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
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    driveDisabled = true;
    lift.target = 21000;
    untilLFTPos(500, 750, 0, true, 5);
    untilDelay(100, true);
    driveDisabled = false;

    // clamp goal 1
    // driveMode = 2;
    // boomerAng = false;
    // setTargetPos(4*TILE+4, 1*TILE+3);
    // setTargetPos(4*TILE, 1*TILE);
    // maxMoveSpeed = 300;
    // untilTargetPos(8, 750);
    // maxMoveSpeed = 100;
    // untilTargetPos(4, 500);
    // maxTurnSpeed = 0;
    // clamp.clampDown();
    // maxMoveSpeed = 300;
    // untilDelay(250, false);
    // maxTurnSpeed = 600;


    // driveMode = 2;
    // move(-14, movePID, turnPID, 500, 0, 1);
    // lift.target = 0;

    driveMode = 2;
    boomerAng = false;
    setTargetPos(4*24, 1*24, 0);
    maxMoveSpeed = 300;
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
    intake.setTarget(600);
    intakeMode = 1;
    setTargetPos(4*TILE, 2*TILE); // intake ring 1-1
    maxMoveSpeed = 0;
    untilTargetH(15, 1500);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);
    setTargetPos(5*TILE, 4*TILE, 0); // intake ring 1-2
    maxMoveSpeed = 0;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // setPos(144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    boomerAng = true;
    setTargetPos(5*TILE+8, 5*TILE-1, 0); // intake ring w1-1
    maxMoveSpeed = 600;
    untilTargetPos(24, 1500);
    intake.setTarget(600, 600);
    untilTargetPos(0.5, 1500);
    lift.target = 2250;
    untilDelay(250, true);
    // setPos(144-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    intake.antiStallMode = 1;

    driveMode = 2; // wall stakes 1
    odomTPID.setTo(turnPID);
    boomerAng = false;
    setTargetPos(4*TILE+14, 3*TILE);
    maxMoveSpeed = 450;
    untilTargetPos(48, 1000);
	lift.target = 2250;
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
    // drive.moveVoltageLeft(12000);
    // drive.moveVoltageRight(12000);
    // untilTargetPos(0, 1000, true, 10);
    // untilTargetH(0, 1000, 0, true, 10);
    // drive.coast();
    // drive.moveVoltageLeft(-1000);
    // drive.moveVoltageRight(-1000);
    // pros::delay(250);
    drive.moveVoltageLeft(10000);
    drive.moveVoltageRight(10000);
    intake.setTarget(0, 600);
    lift.target = 19000;
    untilLFTPos(4000, 750, 0, true, 5);
    maxMoveSpeed = 600;
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    move(-14, odomMPID, noPID, 500, 0, 1);
    driveDisabled = true;
    untilDelay(500, false);

    lift.target = 2250;
    untilLFTPos(1000, 1000, 0);
    intake.setTarget(600, 600); // intake ring w1-2
    pros::delay(750);
    move(40, odomMPID, noPID, 2000, 0, 5, true);
    driveDisabled = true;
    intake.setTarget(0);
    drive.moveVoltageLeft(12000);
    drive.moveVoltageRight(12000);
    // pros::delay(250);
    lift.target = 19000;
    untilLFTPos(1000, 750, 0, true, 5);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    driveDisabled = false;
    drive.hold();
    move(-18, odomMPID, noPID, 1500, 0, 3);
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
    // setPos(144-(7+drive.getDistanceL()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    untilDelay(125, false);
    boomerAng = true;
    setTargetPos(5*TILE+1, 2*TILE, 180); // intake ring 1-3
    maxMoveSpeed = 600;
    untilTargetPos(5, 1500);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(5*TILE+1, 1*TILE, 180); // intake ring 1-4
    maxMoveSpeed = 400;
    untilTargetPos(5, 1000);
    setTargetPos(5*TILE+1, 12, 180); // intake ring 1-5
    maxMoveSpeed = 300;
    untilTargetPos(3, 1500);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(5*TILE+16, 1*TILE, 0); // intake ring 1-6
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000, true);
    untilDelay(250, true);
    // setPos(6*TILE-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    untilDelay(250, true);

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
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    maxMoveSpeed = 600;
    move(positionError(5*TILE, 24)+3, movePID, turnPID, 1000, 0, 5);
    
    // clamp goal 2
    // driveMode = 2;
    // boomerAng = true;
    // setTargetPos(2*TILE-2, 1*TILE, -90);
    // maxMoveSpeed = 600;
    // untilTargetPos(40, 1500);
    // // setPos(xPos, (7+drive.getDistanceR()*INCH_MM)*cos(headingError(90)*RADIANS_DEGREE));
    // maxMoveSpeed = 300;
    // untilTargetPos(18, 1000);
    // maxMoveSpeed = 100;
    // untilTargetPos(4, 1000);
    // maxTurnSpeed = 0;
    // clamp.clampDown();
    // maxMoveSpeed = 300;
    // untilDelay(250, false);
    // maxTurnSpeed = 600;
    // move(8, movePID3, odomTPID, 500, 0, 1);

    driveMode = 2;
    boomerAng = false;
    setTargetPos(2*24-2, 1*24-3, 0);
    maxMoveSpeed = 600;
    untilTargetPos(48, 1500);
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
    // odomMPID.setTo(movePID2);
    odomTPID.setTo(turnPID2);
    lift.reset = false;
    move(4, movePID3, odomTPID, 500, 0, 1);
    
    driveMode = 1;
    boomerAng = false;
    // intake.setTarget(600);
    intakeMode = 1;
    intake.setTarget(600);
    setTargetPos(2*TILE-2, 2*TILE, 0); // intake ring 2-1
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    maxMoveSpeed = 600;
    untilTargetPos(5, 1000);
    setTargetPos(1*TILE-1, 4*TILE); // intake ring 2-2
    maxMoveSpeed = 300;
    untilTargetH(15, 2000);
    maxMoveSpeed = 600;
    untilTargetPos(5, 2000);
    // setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    boomerAng = true;
    setTargetPos(12, 5*TILE-4, 0); // intake ring w2-1
    lift.target = 2250;
    intake.setTarget(600);
    maxMoveSpeed = 600;
    untilTargetPos(8, 1500);
    intake.setTarget(600, 600);
    untilTargetPos(3, 750);
    untilDelay(250, true);
    // setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    intake.antiStall = false;

    driveMode = 2; // wall stakes 2
    odomTPID.setTo(turnPID);
    boomerAng = false;
    setTargetPos(2*TILE-14, 3*TILE-2, 180);
    maxMoveSpeed = 450;
    untilTargetPos(24, 1000);
    intake.setTarget(600, -600);
    untilTargetPos(5, 1500);
    odomTPID.setTo(turnPID2);
    // boomerAng = false;
    driveMode = 1;
    setTargetPos(2, 3*TILE-5);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000, 125);
    intake.setTarget(600);
    botMove(40, 600);
    driveDisabled = true;
    // drive.moveVoltageLeft(12000);
    // drive.moveVoltageRight(12000);
    // untilTargetPos(0, 1000, true, 10);
    // untilTargetH(0, 1000, 0, true, 10);
    drive.coast();
    drive.moveVoltageLeft(-1000);
    drive.moveVoltageRight(-1000);
    pros::delay(250);
    drive.moveVoltageLeft(10000);
    drive.moveVoltageRight(10000);
    intake.setTarget(0, 600);
    lift.target = 60000;
    untilLFTPos(4000, 750, 0, true, 5);
    maxMoveSpeed = 600;
    drive.moveVoltageLeft(0);
    drive.moveVoltageRight(0);
    // move(-8, movePID3, noPID, 500, 0, 1);
    driveDisabled = true;
    lift.target = 11250;
    untilLFTPos(24000, 1000, 0, true, 10);
    // if (!(intake.getIntakeDist() < 100)) {
        intake.setTarget(600, 600); // intake ring w1-2
        pros::delay(750);
    // }
    intake.setTarget(0);
    drive.moveVoltageLeft(12000);
    drive.moveVoltageRight(12000);
    // pros::delay(250);
    lift.target = 60000;
    untilLFTPos(1000, 750, 0, true, 5);
    intake.setTarget(600);
    maxMoveSpeed = 600;
    driveDisabled = false;
    drive.hold();
    move(-18, movePID, noPID, 1500, 0, 3);
    intake.antiStall = true;

    driveMode = 1;
    boomerAng = false;
    setTargetPos(xPos, yPos-200, 180); // intake ring 2-3
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    // lift.target = 0;
    // intake.setTarget(-600, 0);
    // untilLFTPos(5000, 1000, 0);
    intake.setTarget(600);
    untilDelay(125, false);
    setPos((7+drive.getDistanceR()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    untilDelay(125, false);
    boomerAng = true;
    setTargetPos(1*TILE+1, 2*TILE, 180); // intake ring 2-3
    maxMoveSpeed = 600;
    untilTargetPos(5, 1500);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(1*TILE+1, 1*TILE, 180); // intake ring 2-4
    maxMoveSpeed = 400;
    untilTargetPos(5, 1000);
    setTargetPos(1*TILE+1, 12, 180); // intake ring 2-5
    maxMoveSpeed = 300;
    untilTargetPos(3, 1500);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(10, 1*TILE, 0); // intake ring 2-6
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    boomerAng = true;
    maxMoveSpeed = 450;
    untilTargetPos(3, 1000, true);
    untilDelay(250, true);
    setPos((7+drive.getDistanceL()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
    untilDelay(250, true);

    // set goal 2 in corner
    driveMode = 2;
    boomerAng = true;
    setTargetPos(xPos-100, yPos-200);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    clamp.clampUp();
    botMove(-12, 450);
    intake.setTarget(-300);
    lift.target = 0;
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);
    // maxMoveSpeed = 600;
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
    setPos(xPos, (7+drive.getDistanceR()*INCH_MM)*cos(headingError(90)*RADIANS_DEGREE));
    untilDelay(125, true);

    driveMode = 1;
    boomerAng = true;
    setTargetPos(4*TILE, 4*TILE, 45); // intake ring 3-1 and 3-2
    maxMoveSpeed = 600;
    untilTargetPos(72, 1500);
    intake.setTarget(0, 600);
    untilTargetPos(48, 1000);
    intake.setTarget(450, 600);
    untilINTHopper(1000, 0);
    intake.setTarget(0, 600);
    untilTargetPos(3, 1500);

    // driveMode = 2;
    // boomerAng = false;
    // lift.target = 0;
    // setTargetPos(3*TILE-10, 5*TILE+3); // clamp goal 3
    // maxMoveSpeed = 0;
    // untilTargetH(15, 1000);
    // maxMoveSpeed = 300;
    // untilTargetPos(8, 1000);
    // maxMoveSpeed = 100;
    // untilTargetPos(2, 750);
    // maxTurnSpeed = 0;
    // clamp.clampDown();
    // maxMoveSpeed = 300;
    // untilDelay(250, false);
    // maxTurnSpeed = 600;
    driveMode = 2;
    boomerAng = false;
    setTargetPos(3*24-6, 5*24, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000);
    maxMoveSpeed = 300;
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
    setTargetPos(5*TILE-6, 5*TILE, 45); // intake ring 3-3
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
    setPos(6*TILE-(7+drive.getDistanceR()*INCH_MM)*cos(headingError(0)*RADIANS_DEGREE), yPos);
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
    untilTargetPos(24, 1000);
    driveMode = 1;
    boomerAng = false;
    setTargetPos(1*TILE+6, 5*TILE, -45); // intake ring 3-5
    maxMoveSpeed = 450;
    untilTargetPos(24, 4000);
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
    intake.setTarget(450, 600);
    lift.target = 0;
    odomMPID.setTo(movePID);
    odomTPID.setTo(turnPID);

    driveMode = 1;
    boomerAng = false;
    setTargetPos(xPos, yPos-200);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500);
    untilDelay(125, false);
    setPos((7+drive.getDistanceR()*INCH_MM)*cos(headingError(180)*RADIANS_DEGREE), yPos);
    untilDelay(125, false);
    setTargetPos(2*TILE+3, 4*TILE-3, 135);
    maxMoveSpeed = 0;
    untilTargetH(30, 1500);
    maxMoveSpeed = 300;
    untilINTHopper(1500, 0);
    intake.setTarget(0, 600);
    untilTargetPos(3, 750);
    untilDelay(250, false);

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
    setTargetPos(3*TILE, 5*TILE-3, 90);
    maxMoveSpeed = 450;
    untilTargetPos(5, 2000);
    driveMode = 2;
    boomerAng = false;
    setTargetPos(3*TILE-2, 6*TILE-1, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 1500, 250);
    lift.target = 60000;
    maxMoveSpeed = 450;
    untilTargetPos(0, 1250, true, 10);
    // untilKeyPress();
    // botMove(-24, 300);
    // untilKeyPress();
    driveDisabled = true;
    intake.intakeSort = false;
    drive.coast();
    // drive.moveVoltageLeft(-2000);
    // drive.moveVoltageRight(-9000);
    // pros::delay(200);
    // drive.moveVoltageLeft(-9000);
    // drive.moveVoltageRight(-2000);
    // pros::delay(400);
    // drive.moveVoltageLeft(1000);
    // drive.moveVoltageRight(1000);
    // pros::delay(250);
    // drive.moveVoltageLeft(-12000);
    // drive.moveVoltageRight(-12000);
    // pros::delay(250);
    // untilTargetPos(0, 1000, true, 10);
    // untilTargetH(0, 1000, 0, true, 10);
    maxMoveSpeed = 600;
    minMoveSpeed = 400;
    // untilKeyPress();
    move(0.375, movePID3, turnPID, 750, 0, 0.05);
    minMoveSpeed = 0;
    driveDisabled = false;
    setTargetPos(3*TILE-1, 6*TILE-1, 0);
    maxMoveSpeed = 0;
    untilTargetH(5, 1000, true, 5);
    // untilKeyPress();
    driveDisabled = true;
    intake.setTarget(600);
    untilDelay(750, true);
    intake.setTarget(-300, 0);
    botMove(6, 450);
    intake.setTarget(0);
    driveDisabled = false;

    driveMode = 1; // push in goal 4
    lift.target = 60000;
    intake.antiStall = false;
    // intake.intakeUp();
    boomerAng = false;
    // setTargetPos(4*TILE, 5*TILE+13);
    setTargetPos(5*TILE, 6*TILE+4);
    maxMoveSpeed = 0;
    untilTargetH(5, 2000);
    driveDisabled = true;
    drive.moveVelocityLeft(600);
    drive.moveVelocityRight(600);
    untilTargetPos(27, 3000, true, 5, 6*TILE, 6*TILE);
    untilDelay(250, true);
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
    intake.setTarget(0);
    maxMoveSpeed = 350;
    minMoveSpeed = 350;
    untilDriveTilt(10, 2000);
    botMove(-3, 600);

    lift.target = 0;
    botMove(2, 600);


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
    selectedAlliance = 2;
}

#endif