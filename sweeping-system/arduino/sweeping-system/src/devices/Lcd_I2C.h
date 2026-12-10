#ifndef __LCD__
#define __LCD__

#include <LiquidCrystal_I2C.h> 

class Lcd_I2C: public LiquidCrystal_I2C {
public:
 Lcd_I2C();
 void setup();
};

#endif
