#ifndef __LCDTASK__
#define __LCDTASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "devices/Lcd_I2C.h"
#include <Arduino.h>

class LcdTask: public Task {

public:
  LcdTask(Lcd_I2C* lcd, Context* pContext); 
  void tick();

private:
 bool checkAndSetJustEntered();

 bool justEntered;
 bool prova = true;

 Lcd_I2C* lcd;
 Context* pContext;

};
#endif