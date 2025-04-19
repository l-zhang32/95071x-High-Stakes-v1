#ifndef PID_HPP
#define PID_HPP

#include "main.h"

class Pid {
public:
  // Variables

  double kP = 0;
  double kI = 0;
  double kD = 0;

  double tVal = 0;

  // Limits for the error
  double maxLim = 600;
  double minLim = 0;
  double iLim;
  double iInterval = 999999;

  double error = 0;
  double integral = 0;
  double derivative = 0;
  double lasterror = error;
  double out = 0;

  double tolerance = 0.01;

  // Constructors
  Pid() {}
  Pid(double targetValue) : tVal(targetValue) {}
  Pid(double targetValue, double pGain, double iGain, double dGain)
      : tVal(targetValue), kP(pGain), kI(iGain), kD(dGain) {
    iLim = maxLim; /// 2;
  }
  Pid(double targetValue, double pGain, double iGain, double dGain,
                double integralLimit, double iInterval, double maxLimit, double minLimit)
      : tVal(targetValue), kP(pGain), kI(iGain), kD(dGain), iLim(integralLimit),
        maxLim(maxLimit), minLim(minLimit), iInterval(iInterval) {}
  // Update pid error
  void update(double inVal) {
    error = tVal + inVal;
    if (getSign(error) != getSign(integral)) integral = 0;
    if (fabs(error) < iInterval) integral += (lasterror+error)/2;
    else integral = 0;
    derivative = error - lasterror;
    lasterror = error;
  }
  // Check if values are out of range and if they are, put them in range
  void limitCases() {
    if (fabs(out) > maxLim)
      out = getSign(out) * maxLim;
    if (fabs(out) < minLim)
      out = getSign(out) * minLim;
    if (fabs(integral) > iLim)
      integral = getSign(integral) * iLim;
  }
  // Calculate output, stop if near target
  double calculateOut() {
    out = kP * error + kI * integral + kD * derivative;
    limitCases();
    if (withinTarget()) {
      out = 0;
    }
    return out;
  }
  void updateTarget(double newTarget) {
    tVal = newTarget;
  }
  void resetID() {
    integral = 0;
    derivative = 0;
    lasterror = 0;
  }
  void setTo(Pid pid) {
    tVal = pid.tVal;
    kP = pid.kP;
    kI = pid.kI;
    kD = pid.kD;
    maxLim = pid.maxLim;
    minLim = pid.minLim;
    iInterval = pid.iInterval;
    iLim = pid.iLim;
    error = pid.error;
    integral = pid.integral;
    derivative = pid.derivative;
    lasterror = pid.lasterror;
    out = pid.out;
    tolerance = pid.tolerance;

    resetID();
  }
  bool withinTarget() {
    if (fabs(error) > tolerance) {
      // integral = 0;
      return false;
    }
    integral = 0;
    return true;
  }
  double getSign(double input) {
    if (input == 0)
      return 0;
    return fabs(input) / input;
  }
};

#endif