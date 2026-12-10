#ifndef __SWEEPING_TASK__
#define __SWEEPING_TASK__

#include "kernel/Task.h"
#include "devices/ServoMotor.h"
#include "devices/Button.h"
#include "devices/Pot.h"
#include "model/Context.h"
#include <Arduino.h>

class SweepingTask: public Task {

public:
  SweepingTask(Potentiometer* pPot,ServoMotor* pMotor, Context* pContext); 
  void tick();

private:  
  enum State { IDLE, WORKING, PRE_ALARM, ALARM};  
  State state;

  void setState(State state);
  long elapsedTimeInState();
  void log(const String& msg);
  void resetSweep();
  void sweep();
  bool checkAndSetJustEntered();
  
  long stateTimestamp;
  bool justEntered;
  int dir;
  int increaseAngle;
  bool toBeStopped;
  Potentiometer* pPot;
  ServoMotor* pMotor;
  Context* pContext;
};

#endif