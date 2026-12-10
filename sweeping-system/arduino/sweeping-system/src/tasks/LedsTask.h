#ifndef __LEDSTASK__
#define __LEDSTASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "devices/Led.h"
#include <Arduino.h>

class LedsTask: public Task {

public:
  LedsTask(Led* redLed, Led* greenLed, Context* pContext); 
  void tick();

private:  
  enum State { IDLE, WORKING, PRE_ALARM, ALARM };
  State state;

  void setState(State state);
  long elapsedTimeInState();
  void log(const String& msg);
  
  bool checkAndSetJustEntered();
  
  long stateTimestamp;
  bool justEntered;

  Led* redLed;
  Led* greenLed;
  Context* pContext;


};

#endif