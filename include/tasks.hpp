#ifndef TASKS_HPP
#define TASKS_HPP

#include "main.h"
#include "setup.hpp"
#include <iomanip>
double sign(double input) {
	if (input == 0) return 1;
	return fabs(input) / input;
}

double modabs(double value, double mod) {
  return fmod(fmod(value, mod) + mod, mod);
}

// selects auton on the controller
std::vector<std::string> alliance{"Red", "Blue", "Skills"};
std::vector<std::string> autons{"None", "Pos Corner", "Neg Corner", "Pos Elim", "Neg Elim"};
void autonSelector() {
	while (true) {
		controller.print(0, 0, "%s                             ", alliance[selectedAlliance].c_str());

		if (controller.get_digital_new_press(DIGITAL_RIGHT)) {
			selectedAlliance = (selectedAlliance + 1) % alliance.size();
		} else if (controller.get_digital_new_press(DIGITAL_LEFT)) {
			selectedAlliance = (selectedAlliance - 1 + alliance.size()) % alliance.size();
		} else if (controller.get_digital(DIGITAL_A)) {
			pros::delay(500);
			if (!controller.get_digital_new_press(DIGITAL_A) && controller.get_digital(DIGITAL_A)) {
				break;
			}
		}

		pros::delay(100);
	}

	controller.rumble("-");
	pros::delay(500);
	controller.clear();
	pros::delay(500);

  if (selectedAlliance == 2) return;

	while (true) {
		controller.print(0, 0, "%s                             ", autons[selectedAuton].c_str());

		if (controller.get_digital_new_press(DIGITAL_RIGHT)) {
			selectedAuton = (selectedAuton + 1) % autons.size();
		} else if (controller.get_digital_new_press(DIGITAL_LEFT)) {
			selectedAuton = (selectedAuton - 1 + autons.size()) % autons.size();
		} else if (controller.get_digital(DIGITAL_A)) {
			pros::delay(500);
			if (!controller.get_digital_new_press(DIGITAL_A) && controller.get_digital(DIGITAL_A)) {
				break;
			}
		}

		pros::delay(100);
	}

	controller.rumble("-");
	pros::delay(500);
	controller.clear();
	pros::delay(500);
}

void getAverageTemperature() {
	controller.print(0, 0, "Dr%.0f In%.0f Li%.0f                            ", drive.getAvgTemp(), intake.getTemperature(), lift.getAvgTemp());
}

void getMaxTemperature() {
	std::vector<double> temps;
	std::vector<std::string> motor{"Dr", "In", "Li"};
	temps.push_back(drive.getMaxTemp());
	temps.push_back(intake.INTMotor.get_temperature());
	temps.push_back(lift.getMaxTemp());

	int max = 0;
	for (int i = 1; i < temps.size(); i++) {
		if ((temps[i] > temps[max] && temps[i] <= 200) || temps[max] > 200) {
			max = i;
		}
	}

	controller.print(1, 0, "Max: %s %.0f                            ", motor[max], temps[max]);
}

void getAuton() {
	controller.print(2, 0, "%s %s                           ", alliance[selectedAlliance].c_str(), autons[selectedAuton].c_str());
}

void getPosition() {
  controller.print(2, 0, "%.1f/%.1f/%.1f                 ", xPos, yPos, drive.getHeading());
}

void getLiftPosition() {
  controller.print(2, 0, "%d                           ", lift.getPosition());
}

void getIntakeColor() {
  controller.print(2, 0, "%2f                           ", intake.getColor());
}

void getMotorEncoders() {
  controller.print(2, 0, "%.1f                          ", (double)(drive.vOdom.get_position()/36000*2*M_PI));
}

// task for printing data to the controller and terminal
void printTask() {
	int printNum = 0;
	while (true) {
		if (printNum == 0) {
			getAverageTemperature();
		}
		if (printNum == 1) {
			getMaxTemperature();
		}
		if (printNum == 2) {
			// getLiftPosition();
      getPosition();
      // getIntakeColor();
      // getMotorEncoders();
		}
		
		pros::delay(100);
		printNum = (printNum + 1) % 3;
    // std::cout << "X: " << xPos << ", Y: " << yPos << ", H: " << drive.imu.get_heading() << std::endl;
	}
}

// task for controlling the lift. Makes lift go to the target position. Resets position. 
void liftTask() {
  lift.reset = false;
	while (true) {
    if (lift.target != 0 || lift.getPosition() > 2500) {
      lift.reset = false;
      liftPID.update(-(lift.target-lift.getPosition()));
      lift.moveVoltage(liftPID.calculateOut());
    } else if (lift.reset == true) {
      liftPID.update(-(lift.target-lift.getPosition()));
      lift.moveVoltage(liftPID.calculateOut());
    } else {
      lift.moveVoltage(8000);
      pros::delay(250);
      if (fabs(lift.getVelocity()) < 50) {
        lift.resetPosition(-1250);
        lift.reset = true;
      }
    }

		pros::delay(10);
	}
}

void intakeTask() {
  while (true) {
    if ((intake.getVelocity() < 2 && intake.conveyorTarget > 0) && liftMode != 1 && intake.antiStall) {
      intake.moveVoltage(intake.conveyorTarget*20, intake.floatingTarget*20);
      pros::delay(100);
      if ((intake.getVelocity() == 0 && intake.conveyorTarget > 0) && liftMode != 1) {
        intake.moveVoltage(-intake.conveyorTarget*20, intake.floatingTarget*20);
        pros::delay(200);
        intake.moveVoltage(intake.conveyorTarget*20, intake.floatingTarget*20);
        pros::delay(100);
      }
    } else intake.moveVoltage(intake.conveyorTarget*20, intake.floatingTarget*20);
    
    if (intake.conveyorTarget > 0) {
      if (intake.intakeSort && (liftMode == 0 || liftMode == 2)) {
        if (selectedAlliance == 0) {
          if (intake.getColor() > 205 && intake.getColor() < 245 && intake.INTOpt.get_proximity() > 100) {
            intake.moveVoltage(6000, intake.floatingTarget*20);
            intake.hold();
            pros::delay(80);
            intake.moveVoltage(0, intake.floatingTarget*20);
            pros::delay(300);
            intake.coast();
            if ((intake.getColor() > 205 && intake.getColor() < 245 && intake.INTOpt.get_proximity() > 100) || (intDistance.get_distance() < 200)) {
              intake.moveVoltage(-10000, intake.floatingTarget*20);
              pros::delay(500);
            }
          }
        }
        if (selectedAlliance == 1) {
          if (intake.getColor() > 0 && intake.getColor() < 15 && intake.INTOpt.get_proximity() > 100) {
            intake.moveVoltage(6000, intake.floatingTarget*20);
            intake.hold();
            pros::delay(80);
            intake.moveVoltage(0, intake.floatingTarget*20);
            pros::delay(300);
            intake.coast();
            if ((intake.getColor() > 0 && intake.getColor() < 15 && intake.INTOpt.get_proximity() > 100) || (intDistance.get_distance() < 200)) {
              intake.moveVoltage(-10000, intake.floatingTarget*20);
              pros::delay(500);
            }
          }
        }
      }
    }

    pros::delay(10);
  }
}

// returns target - current
double headingError(double targetHeading) {
  if (modabs(targetHeading - drive.getHeading(), 360) < 180) return modabs(targetHeading - drive.getHeading(), 360);
  return modabs(targetHeading - drive.getHeading(), 360) - 360;
}

double heading(double x, double y) {
  if (x-xPos == 0 && y-yPos == 0) return drive.getHeading();
  if (x - xPos > 0) return 90 - atan((y - yPos) / (x - xPos)) / RADIANS_DEGREE;
  else if (x - xPos < 0) return 270 - atan((y - yPos) / (x - xPos)) / RADIANS_DEGREE;
  else if (y - yPos >= 0) return 0;
  return 180;
}

// returns difference in heading from a point in imu degrees
double headingError(double x, double y) {
  return headingError(heading(x, y));
}

// returns the absolute distance to a point
double positionError(double x, double y) {
  return pow(pow(x - xPos, 2) + pow(y - yPos, 2), 0.5);
}

// keeps track of the position of the robot in inches(imagines the field as a cartesian plane, with (0, 0) being a corner)
double deltaX = 0;
double deltaY = 0;
double deltaH = 0;
/*
void odometryTask() {
	drive.lastHeading = (90-(drive.imu.get_heading()+90)) * RADIANS_DEGREE; // all angles are in radians, with 0 degrees being the wall closest to the drive team
	while (true) {

		pros::delay(10);

		double heading = (90-(drive.imu.get_heading()+90)) * RADIANS_DEGREE; // new inputs
		double VChange = drive.getPositionV()/360 * 2*M_PI;
		double HChange = drive.getPositionH()/360 * 2*M_PI;

		double localXPos;
		double localYPos;
		if (fabs(heading-drive.lastHeading) <= 0.0000001) { // if the change in heading is small enough, assume the robot traveled in a straight line
			localXPos = HChange;
			localYPos = VChange;
		} else { // imagines the movement as an arc
			localXPos = (2*sin((heading-drive.lastHeading)/2))*((HChange/(heading-drive.lastHeading))-5.25); 
			localYPos = (2*sin((heading-drive.lastHeading)/2))*((VChange/(heading-drive.lastHeading))-1);
		}

		float localHeading;
		float localLength;

		if (localXPos == 0 && localYPos == 0){
			localHeading = 0;
			localLength = 0;
		} else {
			localHeading = atan2(localYPos, localXPos); 
			localLength = sqrt(pow(localXPos, 2) + pow(localYPos, 2)); 
		}

		float global_polar_angle = localHeading - (heading + drive.lastHeading)/2;

		// xPos+=localLength*cos(global_polar_angle); // adds the relative changes to the actual positions
		// yPos-=localLength*sin(global_polar_angle);
		xPos+=fmax(-1, fmin(1, localLength*cos(global_polar_angle))); // adds the relative changes to the actual positions
		yPos-=fmax(-1, fmin(1, localLength*sin(global_polar_angle)));
		deltaX=localLength*cos(global_polar_angle); // adds the relative changes to the actual positions
		deltaY=-localLength*sin(global_polar_angle);
    deltaH = heading - drive.lastHeading;

		drive.lastHeading = heading; // all angles are in radians, with 0 degrees being the wall closest to the drive team
	}
}
*/
void odometryTask() {
  int count = 0;
  drive.resetPosition();
  // drive.lastLPosition = drive.getPositionLeft(); // keeping track of the previous positions because resetting encoders is hard to coordinate with multiple threads
  // drive.lastRPosition = drive.getPositionRight();
	drive.lastHeading = (90-(drive.getHeading()+90)) * RADIANS_DEGREE; // all angles are in radians, with 0 degrees being the wall closest to the drive team
	while (true) {

		pros::delay(10);

		double heading = (90-(drive.getHeading()+90)) * RADIANS_DEGREE; // new inputs
		double VChange = drive.getPositionV()/360 * 2*M_PI;
		double HChange = drive.getPositionH()/360 * 2*M_PI;
    // if (fabs(HChange) < 1/360*2*M_PI) HChange = 0;
    // if (fabs(VChange) < 1/360*2*M_PI) VChange = 0;

		double localXPos;
		double localYPos;
		if (fabs(heading-drive.lastHeading) <= 0.0000001) { // if the change in heading is small enough, assume the robot traveled in a straight line
			localXPos = VChange;
			localYPos = HChange;
		} else { // imagines the movement as an arc
			localXPos = (2*sin((heading-drive.lastHeading)/2))*((VChange/(heading-drive.lastHeading))-0.22); 
			localYPos = (2*sin((heading-drive.lastHeading)/2))*((HChange/(heading-drive.lastHeading))-4.125);
		}

		float localHeading;
		float localLength;

		if (localXPos == 0 && localYPos == 0){
			localHeading = 0;
			localLength = 0;
		} else {
			localHeading = atan2(localYPos, localXPos); 
			localLength = sqrt(pow(localXPos, 2) + pow(localYPos, 2)); 
		}

		float global_polar_angle = localHeading - (heading + drive.lastHeading)/2;

		// xPos+=localLength*cos(global_polar_angle); // adds the relative changes to the actual positions
		// yPos-=localLength*sin(global_polar_angle);
		xPos+=fmax(-1, fmin(1, localLength*sin(global_polar_angle))); // adds the relative changes to the actual positions
		yPos+=fmax(-1, fmin(1, localLength*cos(global_polar_angle)));
		deltaX=localLength*sin(global_polar_angle); // adds the relative changes to the actual positions
		deltaY=localLength*cos(global_polar_angle);
    deltaH = heading - drive.lastHeading;


    // if (fabs(heading-lastHeading) > 10*RADIANS_DEGREE || sqrt(localLength*sin(global_polar_angle) + localLength*cos(global_polar_angle))) controller.rumble("----------");


    count++;
    if (count % 10 == 0) std::cout << xPos << "," << yPos << "," << drive.getHeading() << 
    "," << drive.FLMotor.get_position() << ","  << drive.MLMotor.get_position() << 
    ","  << drive.BLMotor.get_position() << "," << drive.FRMotor.get_position() << 
    ","  << drive.MRMotor.get_position() << ","  << drive.BRMotor.get_position() << 
    "," << HChange << std::endl;

    // drive.lastLPosition = drive.getPositionLeft(); // keeping track of the previous positions because resetting encoders is hard to coordinate with multiple threads
    // drive.lastRPosition = drive.getPositionRight();
		drive.lastHeading = heading;
	}
}
/*
void odometryTask() {
  std::cout << "hi" << std::endl;
  int count = 0;
  drive.lastLPosition = drive.getPositionLeft(); // keeping track of the previous positions because resetting encoders is hard to coordinate with multiple threads
  drive.lastRPosition = drive.getPositionRight();
  drive.lastHeading = (90-drive.imu.get_heading()) * RADIANS_DEGREE; // all angles are in radians, with 0 degrees being the wall closest to the drive team
  while (true) {
    count++;
    pros::delay(10);

    double heading = (90-drive.imu.get_heading()) * RADIANS_DEGREE; // new inputs
    double LChange = drive.getPositionLeft() - drive.lastLPosition;
    double RChange = drive.getPositionRight() - drive.lastRPosition;
    if ((RChange == 0 && LChange == 0) || (RChange / LChange > 0.995 && RChange / LChange < 1.005) || fabs(drive.lastHeading - heading) <= 0.005) { // if the change in left and right is close enough, assume the robot traveled in a straight line
      xPos -= (LChange + RChange) / 2 * cos((heading + drive.lastHeading) / 2) / TICKS_INCH;
      yPos -= (LChange + RChange) / 2 * sin((heading + drive.lastHeading) / 2) / TICKS_INCH;

      deltaX = -(LChange + RChange) / 2 * cos((heading + drive.lastHeading) / 2) / TICKS_INCH;
      deltaY = -(LChange + RChange) / 2 * sin((heading + drive.lastHeading) / 2) / TICKS_INCH;
      // if (count % 10 == 0) std::cout << std::fixed << std::setprecision(4) << count << " X" << xPos << " Y"  <<  " " << yPos << std::endl;
    } else { // imagines the movement as an arc
      double radius = ((LChange + RChange) / (LChange - RChange) * DRIVE_WIDTH / 2 * TICKS_INCH);
      //  + LChange / (drive.lastHeading - heading)
      //  + RChange / (drive.lastHeading - heading))/3;
      // double relativeX = radius * sin(drive.lastHeading - heading);
      // double relativeY = radius * (1 - cos(drive.lastHeading - heading)); // calculates the change in x if the last position was (0, 0) and the last heading was 0 degrees
      double relativeY = radius * sin(drive.lastHeading - heading);
      double relativeX = radius * (1 - cos(drive.lastHeading - heading)); // calculates the change in x if the last position was (0, 0) and the last heading was 0 degrees

      // xPos += (relativeX * cos(drive.lastHeading) + relativeY * cos(drive.lastHeading - M_PI / 2)) / TICKS_INCH; // adds the relative changes to the actual positions
      // yPos += (relativeX * sin(drive.lastHeading) + relativeY * sin(drive.lastHeading - M_PI / 2)) / TICKS_INCH;

      xPos += (relativeX * sin(drive.lastHeading) + relativeY * cos(drive.lastHeading)) / TICKS_INCH; // adds the relative changes to the actual positions
      yPos += (-relativeX * cos(drive.lastHeading) + relativeY * sin(drive.lastHeading)) / TICKS_INCH;

      deltaX = (relativeX * cos(drive.lastHeading) + relativeY * cos(drive.lastHeading - M_PI / 2)) / TICKS_INCH;
      deltaY = (relativeX * sin(drive.lastHeading) + relativeY * sin(drive.lastHeading - M_PI / 2)) / TICKS_INCH;
      // if (count % 10 == 0) std::cout << std::fixed << std::setprecision(4) << count << " X" << xPos << " Y" << yPos <<  " " << relativeX << " " << relativeY << " R" << radius/TICKS_INCH << std::endl;
      // if (count % 10 == 0) std::cout << std::fixed << std::setprecision(4) << drive.lastHeading << " " << heading << " " << drive.lastHeading - heading << " " << sin(drive.lastHeading - heading) << " " 
      // << radius/TICKS_INCH << " " << relativeX/TICKS_INCH << " " << relativeY/TICKS_INCH << std::endl;
    }
    deltaH = heading-drive.lastHeading;

    drive.lastLPosition += LChange; // keeping track of the previous positions because resetting encoders is hard to coordinate with multiple threads
    drive.lastRPosition += RChange;
    drive.lastHeading = heading; // all angles are in radians, with 0 degrees being the wall closest to the drive team
  }
}
*/

double maxMoveSpeed = 600;
double minMoveSpeed = 0;
double maxTurnSpeed = 600;
double maxMotorSpeed = 600;
bool driveDisabled = true;
bool boomerAng = false;
int driveMode = 0; // 0-both, 1-forwards, 2-backwards
Pid odomMPID(0, 30, 0.001, 15, 2000, 6, 0, 0);
Pid odomTPID(0, 20, 1, 200, 200, 5, 0, 0);
double targetX = 0;
double targetY = 0;
double targetH = 0;
double chainX = 0;
double chainY = 0;
void setTargetPos(double x, double y, double h = targetH) {
  targetX = x;
  targetY = y;
  targetH = M_PI/2-h*RADIANS_DEGREE;
  chainX = x;
  chainY = y;
  odomMPID.resetID();
  odomTPID.resetID();
  pros::delay(10);
}
void setChainPos(double x, double y) {
  chainX = x;
  chainY = y;
  odomTPID.resetID();
  pros::delay(10);
}

void driveAutoTask() {
  bool close = false;
  int count = 0;
  std::cout << "x,y,heading,fl,ml,bl,fr,mr,br,horizontal_odom" << std::endl;
  while (true) {
    double power, turn;
    odomMPID.maxLim = maxMoveSpeed;
    odomMPID.minLim = minMoveSpeed;
    odomTPID.maxLim = maxTurnSpeed;
    // halve speed when close to target
    if (positionError(targetX, targetY) < 7.5) close = true;
    else close = false;

    if (!boomerAng) {
      if ((fabs(headingError(chainX, chainY)) <= 90 && !(driveMode == 2)) || (driveMode == 1)) odomTPID.update(headingError(chainX, chainY));
      else odomTPID.update(headingError(heading(chainX, chainY) + 180));

      turn = odomTPID.calculateOut();
      // odomMPID.update(positionError(targetX, targetY));
      if (close) odomMPID.update(positionError(chainX, chainY) * cos(headingError(chainX, chainY) * RADIANS_DEGREE));
      else odomMPID.update(positionError(chainX, chainY) * sign(cos(headingError(chainX, chainY) * RADIANS_DEGREE)));
      // odomMPID.update(positionError(chainX, chainY) * cos(headingError(chainX, chainY) * RADIANS_DEGREE));
      power = odomMPID.calculateOut();
    } else { // boomerAng
      // calculate the carrot point
      chainX = targetX - cos(targetH) * 0.6 * fmax(positionError(targetX, targetY)-7.5, 0);
      chainY = targetY - sin(targetH) * 0.6 * fmax(positionError(targetX, targetY)-7.5, 0);
      if (close) { // settling behavior
        chainX = targetX;
        chainY = targetY;
      }

      // calculate error
      if (close) {
        if ((fabs(headingError(targetX, targetY)) <= 90 && !(driveMode == 2)) || (driveMode == 1)) odomTPID.update(headingError((M_PI/2-targetH)/RADIANS_DEGREE));
        else odomTPID.update(headingError((M_PI/2-targetH)/RADIANS_DEGREE + 180));
      } else {
        if ((fabs(headingError(chainX, chainY)) <= 90 && !(driveMode == 2)) || (driveMode == 1)) odomTPID.update(headingError(chainX, chainY));
        else odomTPID.update(headingError(heading(chainX, chainY) + 180));
      }
      turn = odomTPID.calculateOut();
      odomMPID.update(positionError(chainX, chainY));
      if (close) odomMPID.update(positionError(chainX, chainY) * cos(headingError(chainX, chainY) * RADIANS_DEGREE));
      else odomMPID.update(positionError(chainX, chainY) * sign(cos(headingError(chainX, chainY) * RADIANS_DEGREE)));
      power = odomMPID.calculateOut();
    }

    // make sure robot does not skid
    double radius = fabs(positionError(chainX, chainY)/2 / sin(headingError(chainX, chainY) * RADIANS_DEGREE));
    double maxSlipSpeed = sqrt(0.5 * radius*(9.81*39.3701))*60/(3.25*M_PI)*600/450;
    power = fmin(fmax(power, -maxSlipSpeed), maxSlipSpeed);

    // prioritize angular movement over lateral movement
    // double overturn = fabs(turn) + fabs(power) - maxMotorSpeed;
    // if (overturn > 0) power -= (power > 0 ? overturn : -overturn);

    double leftVelocity = power + turn;
    double rightVelocity = power - turn;
    double ratio = fmax(fabs(leftVelocity), fabs(rightVelocity)) / maxMotorSpeed;
    if (ratio > 1) {
      leftVelocity /= ratio;
      rightVelocity /= ratio;
    }
    if (!driveDisabled) {
      drive.moveVoltageLeft(leftVelocity*20);
      drive.moveVoltageRight(rightVelocity*20);
    }

    pros::delay(10);
    count++;

    // controller.print(0, 0, "%.1f %.1f %.1f", xPos, yPos, drive.imu.get_heading());
    // if (count % 20 == 0) std::cout << xPos << " " << yPos << std::endl;
    // if (count % 10 == 0) std::cout << xPos << "," << yPos << "," << drive.imu.get_heading() << 
    // "," << drive.FLMotor.get_position() << ","  << drive.MLMotor.get_position() << 
    // ","  << drive.BLMotor.get_position() << "," << drive.FRMotor.get_position() << 
    // ","  << drive.MRMotor.get_position() << ","  << drive.BRMotor.get_position() << 
    // "," << drive.hOdom.get_position() << std::endl;
  }
}

// pros::Task kicker_task(kickerTask);
pros::Task odom_task(odometryTask);
pros::Task lift_task(liftTask);
pros::Task intake_task(intakeTask);
pros::Task drive_auto_task(driveAutoTask);
pros::Task print_task(printTask);

void setPos(double x, double y, double heading = drive.getHeading()) {
  odom_task.suspend();
  pros::delay(20);
  xPos = x;
  yPos = y;
  drive.setHeading(heading);
  pros::delay(20);
  drive.lastLPosition = drive.getPositionLeft();
  drive.lastRPosition = drive.getPositionRight();
  drive.lastHeading = (90-(drive.getHeading()+90))*RADIANS_DEGREE;
  odom_task.resume();
}

void untilKeyPress() {
	// drive_auto_task.suspend();
	// drive.stop();
	// while (!controller.get_digital_new_press(DIGITAL_A)) {
	// 	pros::delay(10);
	// }
	// drive_auto_task.resume();
}

// moves forward using pid
bool move(double target, Pid mPID = odomMPID, Pid tPID = odomTPID, int timeout = 0, double extraTime = 0, double tolerance = 0.5) {
  driveDisabled = true;
  print_task.suspend();

  target += (double)(drive.vOdom.get_position()*2*M_PI/36000); // drive.getPositionLeft()+drive.getPositionRight())/2/TICKS_INCH;
  double initialT = drive.getHeading();

  mPID.resetID();
  tPID.resetID();
  mPID.maxLim = maxMoveSpeed;
  tPID.maxLim = maxTurnSpeed;
  if (timeout <= 0) timeout = 9999999;
  // while (fabs(target+(double)(drive.getPositionLeft()+drive.getPositionRight())/2/TICKS_INCH) > tolerance && timeout > 0) {
  //   mPID.update(target+(double)(drive.getPositionLeft()+drive.getPositionRight())/2/TICKS_INCH);
  while (fabs(target-(double)(drive.vOdom.get_position()*2*M_PI/36000)) > tolerance && timeout > 0) {
    mPID.update(target-(double)(drive.vOdom.get_position()*2*M_PI/36000));
    tPID.update(headingError(initialT));
    // drive.moveVelocityLeft(mPID.calculateOut() + tPID.calculateOut());
    // drive.moveVelocityRight(mPID.calculateOut() - tPID.calculateOut());
    drive.moveVoltageLeft((mPID.calculateOut() + tPID.calculateOut())*20);
    drive.moveVoltageRight((mPID.calculateOut() - tPID.calculateOut())*20);
    pros::delay(10);
    timeout -= 10;
    // controller.print(0, 0, "T%.1f C%.1f E%.1f                 ", target, (double)(drive.getPositionV()*2*M_PI/360), target+(double)((drive.getPositionLeft()+drive.getPositionRight())/2/TICKS_INCH));
  }
  while (extraTime > 0) {
    mPID.update(target-(double)(drive.vOdom.get_position()*2*M_PI/36000));
    tPID.update(headingError(initialT));
    // drive.moveVelocityLeft(mPID.calculateOut() + tPID.calculateOut());
    // drive.moveVelocityRight(mPID.calculateOut() - tPID.calculateOut());
    drive.moveVoltageLeft((mPID.calculateOut() + tPID.calculateOut())*20);
    drive.moveVoltageRight((mPID.calculateOut() - tPID.calculateOut())*20);
    pros::delay(10);
    extraTime -= 10;
    // controller.print(0, 0, "T%.1f C%.1f E%.1f                 ", target, (double)(drive.getPositionV()*2*M_PI/360), target+(double)(drive.getPositionLeft()+drive.getPositionRight())/2/TICKS_INCH);
  }
  drive.stop();
	untilKeyPress();
  driveDisabled = false;
  if (timeout > 0) return true;
  print_task.resume();
  return false;
}

// turns using pid
bool turn(double target, Pid tPID = odomTPID, int timeout = 0, double extraTime = 0, double tolerance = 1) {
  driveDisabled = true;

  tPID.resetID();
  tPID.maxLim = maxTurnSpeed;
  if (timeout <= 0) timeout = 9999999;
  while (fabs(headingError(target)) > tolerance && timeout > 0) {
    tPID.update(headingError(target));
    // drive.moveVelocityLeft(tPID.calculateOut());
    // drive.moveVelocityRight(-tPID.calculateOut());
    drive.moveVoltageLeft(tPID.calculateOut()*20);
    drive.moveVoltageRight(-tPID.calculateOut()*20);
    pros::delay(10);
    timeout -= 10;
  }
  while (extraTime > 0) {
    tPID.update(headingError(target));
    // drive.moveVelocityLeft(tPID.calculateOut());
    // drive.moveVelocityRight(-tPID.calculateOut());
    drive.moveVoltageLeft(tPID.calculateOut()*20);
    drive.moveVoltageRight(-tPID.calculateOut()*20);
    pros::delay(10);
    extraTime -= 10;
  }
  drive.stop();
	untilKeyPress();
  driveDisabled = false;
  if (timeout > 0) return true;
  return false;
}

// swerves towards a target point
bool swerve(double tX, double tY, Pid tPID = swervePID, int timeout = 0, double extraTime = 0, double tolerance = 1) {
  driveDisabled = true;

  tPID.resetID();
  tPID.maxLim = maxTurnSpeed;
  if (timeout <= 0) timeout = 9999999;
  while ((fabs(headingError(tX, tY)) > tolerance && fabs(headingError(heading(tX, tY) + 180)) > tolerance) && timeout > 0) {
    double mOut = 0;
    if ((fabs(headingError(tX, tY)) <= 90 && !(driveMode == 2)) || (driveMode == 1)) {
      tPID.update(headingError(tX, tY));
      mOut = fabs(tPID.calculateOut());
    } else {
      tPID.update(headingError(heading(tX, tY) + 180));
      mOut = -fabs(tPID.calculateOut());
    }
    drive.moveVoltageLeft((mOut + tPID.calculateOut())*20/2);
    drive.moveVoltageRight((mOut - tPID.calculateOut())*20/2);
    pros::delay(10);
    timeout -= 10;
  }
  while (extraTime > 0) {
    double mOut = 0;
    if ((fabs(headingError(tX, tY)) <= 90 && !(driveMode == 2)) || (driveMode == 1)) {
      tPID.update(headingError(tX, tY));
      mOut = fabs(tPID.calculateOut());
    } else {
      tPID.update(headingError(heading(tX, tY) + 180));
      mOut = -fabs(tPID.calculateOut());
    }
    drive.moveVoltageLeft((mOut + tPID.calculateOut())*20/2);
    drive.moveVoltageRight((mOut - tPID.calculateOut())*20/2);
    pros::delay(10);
    extraTime -= 10;
  }
  drive.stop();
	untilKeyPress();
  driveDisabled = false;
  if (timeout > 0) return true;
  return false;
}

// swerves towards a target heading
bool swerve(double target, Pid tPID = swervePID, int timeout = 0, double extraTime = 0, double tolerance = 1) {
  driveDisabled = true;

  tPID.resetID();
  tPID.maxLim = maxTurnSpeed;
  if (timeout <= 0) timeout = 9999999;
  while ((fabs(headingError(target)) > tolerance && fabs(headingError(target + 180)) > tolerance) && timeout > 0) {
    double mOut = 0;
    if ((fabs(headingError(target)) <= 90 && !(driveMode == 2)) || (driveMode == 1)) {
      tPID.update(headingError(target));
      mOut = fabs(tPID.calculateOut());
    } else {
      tPID.update(headingError(target));
      mOut = -fabs(tPID.calculateOut());
    }
    drive.moveVoltageLeft((mOut + tPID.calculateOut())*20/2);
    drive.moveVoltageRight((mOut - tPID.calculateOut())*20/2);
    pros::delay(10);
    timeout -= 10;
  }
  while (extraTime > 0) {
    double mOut = 0;
    if ((fabs(headingError(target)) <= 90 && !(driveMode == 2)) || (driveMode == 1)) {
      tPID.update(headingError(target));
      mOut = fabs(tPID.calculateOut());
    } else {
      tPID.update(headingError(target));
      mOut = -fabs(tPID.calculateOut());
    }
    drive.moveVoltageLeft((mOut + tPID.calculateOut())*20/2);
    drive.moveVoltageRight((mOut - tPID.calculateOut())*20/2);
    pros::delay(10);
    extraTime -= 10;
  }
  drive.stop();
	untilKeyPress();
  driveDisabled = false;
  if (timeout > 0) return true;
  return false;
}

// moves the bot forward using built in functions
void botMove(double dist, double vel, bool brake = true, bool block = true) {
  driveDisabled = true;
  pros::delay(20);
  drive.moveRelativeLeft(TICKS_INCH * dist, vel);
  drive.moveRelativeRight(TICKS_INCH * dist, vel);

  if (block) pros::delay(fabs(dist) * TICKS_INCH / vel / 300 * 60 * 1000 + 80);
  
  if (block && brake) drive.stop();
  driveDisabled = false;
}

// delays until the robot is close to the target position
bool untilTargetPos(double tolerance, int timeout = 0, bool antiStall = false, int stallStates = 10, double tX = targetX, double tY = targetY) {
  if (timeout <= 0) timeout = 9999999;
  int time = 0;
  int stalledStates = 0;
  while (positionError(tX, tY) > tolerance && time < timeout) {
    if ((sqrt(deltaX*deltaX+deltaY*deltaY) < 0.04) && time > 500) stalledStates++;
    else stalledStates = 0;
    if (stalledStates > stallStates && antiStall) return false;
    time += 10;
    pros::delay(10);
  }
	untilKeyPress();
  if (time < timeout) return true;
  // botMove((driveMode*2-3)*5, 300);
  return false;
}

// delays until the robot is close to the target heading
bool untilTargetH(double tolerance, int timeout = 0, double extraTime = 0, bool antiStall = false, int stallStates = 10, double tX = chainX, double tY = chainY) {
  if (timeout <= 0) timeout = 9999999;
  int time = 0;
  int stalledStates = 0;
  if (driveMode == 0) {
    while (fmin(fabs(headingError(tX, tY)), fabs(headingError(heading(tX, tY) + 180))) > tolerance && time < timeout) {
      if (fabs(deltaH) < 0.05 && time > 500) stalledStates++;
      else stalledStates = 0;
      if (stalledStates > stallStates && antiStall) return false;
      time += 10;
      pros::delay(10);
    }
  } else if (driveMode == 1) {
    while (fabs(headingError(tX, tY)) > tolerance && time < timeout) {
      if (fabs(deltaH) < 0.05 && time > 500) stalledStates++;
      else stalledStates = 0;
      if (stalledStates > stallStates && antiStall) return false;
      time += 10;
      pros::delay(10);
    }
  } else if (driveMode == 2) {
    while (fabs(headingError(heading(tX, tY) + 180)) > tolerance && time < timeout) {
      if (fabs(deltaH) < 0.05 && time > 500) stalledStates++;
      else stalledStates = 0;
      if (stalledStates > stallStates && antiStall) return false;
      time += 10;
      pros::delay(10);
    }
  }
  pros::delay(extraTime);
  untilKeyPress();
  if (timeout > 0) return true;
  return false;
}

// bool untilINTHopper(int timeout = 0, int color = selectedAlliance) {
//   if (timeout <= 0) timeout = 9999999;
//   int time = 0;
//   while (!(intake.INTOpt.get_proximity() > 100 && intake.INTOpt.get_proximity() != 0) && ((color == 0 && intake.getColor() > 0 && intake.getColor() < 30) || (color == 1 && intake.getColor() > 210 && intake.getColor() < 240)) && time < timeout) {
//     time += 10;
//     pros::delay(10);
//   }
// 	untilKeyPress();
//   if (time < timeout) return true;
//   // botMove((driveMode*2-3)*5, 300);
//   return false;
// }
// delays until the robot detects a ring on the intake(using the optical sensor)
bool untilINTHopper(int timeout = 0, int color = selectedAlliance) {
  if (timeout <= 0) timeout = 9999999;
  int time = 0;
  while (!(intake.INTOpt.get_proximity() > 100 && intake.INTOpt.get_proximity() != 0) && time < timeout) {
    time += 10;
    pros::delay(10);
  }
	untilKeyPress();
  if (time < timeout) return true;
  // botMove((driveMode*2-3)*5, 300);
  return false;
}

// delays until the lift is close to the target position
bool untilLFTPos(double tolerance, int timeout = 0, double extraTime = 0, bool antiStall = false, int stallStates = 10, double t = lift.target) {
  if (timeout <= 0) timeout = 9999999;
  int time = 0;
  int stalledStates = 0;
  while (fabs(lift.getPosition() - lift.target) > tolerance && time < timeout) {
    if ((lift.getVelocity() < 5) && time > 500) stalledStates++;
    else stalledStates = 0;
    if (stalledStates > stallStates && antiStall) return false;
    time += 10;
    pros::delay(10);
  }
	untilKeyPress();
  if (time < timeout) return true;
  // botMove((driveMode*2-3)*5, 300);
  return false;
}

// delays for the specified time
bool untilDelay(double delay, bool halt = true) {
  if (halt) {
    driveDisabled = true;
    drive.stop();
  }
  pros::delay(delay);
  driveDisabled = false;
  return false;
}

#endif