#include "tasks/LcdTask.h"
#include <Arduino.h>
#include "config.h"

LcdTask::LcdTask(Lcd_I2C* lcd, Context* pContext): 
    lcd(lcd), pContext(pContext){}

void LcdTask::tick(){
    lcd->setup();
    /*if(prova){
        lcd->setCursor(1,1);
        lcd->print(pContext->getSector() + "ciao");
        Serial.println("lcd");
        Serial.println(pContext->getSector());
    }*/
    //prova = false;
    if (pContext->isIdle()){
        lcd->setCursor(1,1);
        lcd->print("IDLE");
    }
    if (pContext->isAlarm()){
        lcd->setCursor(1,1);
        lcd->print("ALARM");
    }
    if (pContext->isPreAlarm()){
        lcd->setCursor(1,1);
        lcd->print("PreAlarm");
    }
}

/*bool LcdTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
      justEntered = false;
    }
    return bak;
}**/
