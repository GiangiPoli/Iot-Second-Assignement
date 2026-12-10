#include "tasks/LcdTask.h"
#include <Arduino.h>
#include "config.h"

LcdTask::LcdTask(Lcd_I2C* lcd, Context* pContext): 
    lcd(lcd), pContext(pContext){}

void LcdTask::tick(){
    lcd->setup();
    if (pContext->isIdle()){
        lcd->setCursor(1,1);
        lcd->print("IDLE");
        lcd->setCursor(1,2);
        lcd->print("Sector: ");
    }
    if (pContext->isAlarm()){
        lcd->setCursor(1,1);
        lcd->print("ALARM");
        lcd->setCursor(1,2);
        lcd->print("Sector: ");
    }
    if (pContext->isPreAlarm()){
        lcd->setCursor(1,1);
        lcd->print("PreAlarm");
        lcd->setCursor(1,2);
        lcd->print("Sector: ");
    }
}

/*bool LcdTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
      justEntered = false;
    }
    return bak;
}**/
