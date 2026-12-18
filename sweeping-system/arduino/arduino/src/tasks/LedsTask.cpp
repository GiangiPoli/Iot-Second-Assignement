#include "tasks/LedsTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"

LedsTask::LedsTask(Led* redLed, Led* greenLed, Context* pContext): 
    redLed(redLed), greenLed(greenLed), pContext(pContext){
    setState(IDLE);
}
  
void LedsTask::tick(){
    switch (state){   
    case IDLE: {
        if (this->checkAndSetJustEntered()){
            redLed->switchOff();
            greenLed->switchOff();
        }else if (pContext->isWorking()){
            setState(WORKING);
        }
        break;
    }
    case WORKING: {
        if (this->checkAndSetJustEntered()){
            redLed->switchOff();
            greenLed->switchOn();
        }else if (pContext->isIdle()){
            setState(IDLE);
        }else if(pContext->isPreAlarm()){
            setState(PRE_ALARM);
        }else if (pContext->isAlarm()){
            setState(ALARM);
        }
        break;
    }
    case PRE_ALARM: {
        if (this->checkAndSetJustEntered()){
            redLed->switchOn();
        }else if (pContext->isIdle()){
            setState(IDLE);
        }else if (pContext->isWorking()){
            setState(WORKING);
        }else if (pContext->isAlarm()){
            setState(ALARM);
        }
        break;
    }
    case ALARM: {
        redLed->invert();
        if (pContext->isWorking()) {
            setState(WORKING);
        }
        break;
    }
    }
}


void LedsTask::setState(State s){
    state = s;
    stateTimestamp = millis();
    justEntered = true;
}

long LedsTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool LedsTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
      justEntered = false;
    }
    return bak;
}
